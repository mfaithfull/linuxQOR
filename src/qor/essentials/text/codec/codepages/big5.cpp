// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/big5.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "big5.h"
#include "tables/big5.h"

namespace
{
	const std::string aliases[] = {"csBig5"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;

	// Two-byte grid index -> trail byte. The grid is dense over the
	// documented trail (0x40-0x7E, 0xA1-0xFE) ranges; a zero entry marks an
	// unmapped position. The lead range is single (0xA1-0xF9), so the lead
	// byte is leadFirst + index directly.
	constexpr uint32_t trailFromIndex(uint32_t index)
	{
		return index < qor::tables::big5TrailLowCount
			? qor::tables::big5TrailLowFirst + index
			: qor::tables::big5TrailHighFirst + (index - qor::tables::big5TrailLowCount);
	}

	// Big5 code -> code point reverse map for Encode, built from the
	// generated tables. The source table is NOT injective: 7 two-byte codes
	// (0xA15A, 0xA1C3, 0xA1C5, 0xA1FE, 0xA240, 0xA2CC, 0xA2CE) map to U+FFFD
	// REPLACEMENT CHARACTER (the source maps the conflicting codes there), so
	// emplace keeps the FIRST byte sequence for a code point: single bytes are
	// visited first, then two-byte codes in ascending lead/trail order. Encode
	// of U+FFFD therefore emits 0xA15A; the other 6 codes decode to U+FFFD but
	// are never re-emitted (first-match asymmetry, documented in the contract
	// doc). Every other code point appears at most once, so the round-trip is
	// byte-exact.
	const std::map<uint32_t, uint16_t> codePointToBig5 = []{
		std::map<uint32_t, uint16_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			const uint32_t cp = qor::tables::big5ByteToCodePoint[b];
			if(cp != 0)
			{
				map.emplace(cp, static_cast<uint16_t>(b));
			}
		}
		for(uint32_t leadIdx = 0; leadIdx < qor::tables::big5LeadCount; ++leadIdx)
		{
			for(uint32_t trailIdx = 0; trailIdx < qor::tables::big5TrailTotal; ++trailIdx)
			{
				const uint32_t cp = qor::tables::big5TwoByteToCodePoint[leadIdx * qor::tables::big5TrailTotal + trailIdx];
				if(cp == 0)
				{
					continue;
				}
				const uint32_t code = ((qor::tables::big5LeadFirst + leadIdx) << 8) | trailFromIndex(trailIdx);
				map.emplace(cp, static_cast<uint16_t>(code));
			}
		}
		return map;
	}();
}

namespace qor
{
	Big5CodePage::Big5CodePage() : CodePage("Big5", "Big5", aliases, 1){ }

	Big5CodePage::~Big5CodePage() = default;

	bool Big5CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		if(space == nullptr || available == 0)
		{
			return false;
		}

		auto it = codePointToBig5.find(codePoint.Value());
		if(it == codePointToBig5.end())
		{
			return false;
		}

		const uint16_t code = it->second;
		const size_t units = (code < 0x100) ? 1 : 2;

		if(available < units)
		{
			return false;
		}

		if(units == 2)
		{
			*space++ = static_cast<char8_t>(code >> 8);
			*space++ = static_cast<char8_t>(code & 0xFF);
		}
		else
		{
			*space++ = static_cast<char8_t>(code);
		}
		available -= units;
		return true;
	}

	CodePoint Big5CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(ReplacementCodePoint);
		}

		const uint8_t lead = static_cast<uint8_t>(*chars);

		// Single-byte range: 0x01-0x7F, the structural ASCII identity (Big5
		// is ASCII-compatible; the source table lists no single-byte entries
		// and the generator emits the identity). Byte 0x00 would map to
		// U+0000, but U+0000 collides with the zero unmapped marker, so it is
		// excluded and returns the sentinel.
		if(lead < 0x80)
		{
			const uint32_t cp = qor::tables::big5ByteToCodePoint[lead];
			chars++;
			--available;
			if(cp == 0)
			{
				return CodePoint(ReplacementCodePoint);
			}
			return CodePoint(cp);
		}

		uint32_t leadIdx;
		if(lead >= qor::tables::big5LeadFirst && lead < qor::tables::big5LeadFirst + qor::tables::big5LeadCount)
		{
			leadIdx = lead - qor::tables::big5LeadFirst;
		}
		else
		{
			// 0x80-0xA0 and 0xFA-0xFF: invalid lead.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		if(available < 2)
		{
			// Truncated two-byte sequence.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		const uint8_t trail = static_cast<uint8_t>(chars[1]);

		uint32_t trailIdx;
		if(trail >= qor::tables::big5TrailLowFirst && trail < qor::tables::big5TrailLowFirst + qor::tables::big5TrailLowCount)
		{
			trailIdx = trail - qor::tables::big5TrailLowFirst;
		}
		else if(trail >= qor::tables::big5TrailHighFirst && trail < qor::tables::big5TrailHighFirst + qor::tables::big5TrailHighCount)
		{
			trailIdx = qor::tables::big5TrailLowCount + (trail - qor::tables::big5TrailHighFirst);
		}
		else
		{
			// Trail outside the codec's trail ranges (0x00-0x3F, 0x7F,
			// 0x80-0xA0, 0xFF): resynchronise at the trail byte. The invalid
			// trails are never valid leads (leads are 0xA1-0xF9), so
			// resynchronising is lossless.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		const uint32_t cp = qor::tables::big5TwoByteToCodePoint[leadIdx * qor::tables::big5TrailTotal + trailIdx];
		if(cp == 0)
		{
			// Unmapped position inside the lead/trail grid (including the
			// empty 0xC8 lead, which the source leaves unorganised):
			// resynchronise at the trail byte.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		chars += 2;
		available -= 2;
		return CodePoint(cp);
	}
}//qor