// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/gbk.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "gbk.h"
#include "tables/gbk.h"

namespace
{
	const std::string aliases[] = {"CP936", "MS936", "windows-936", "csGBK"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;

	// Two-byte grid index -> trail byte. The grid is dense over the
	// documented trail (0x40-0x7E, 0x80-0xFE) ranges; a zero entry marks an
	// unmapped position. The lead range is single (0x81-0xFE), so the lead
	// byte is leadFirst + index directly.
	constexpr uint32_t trailFromIndex(uint32_t index)
	{
		return index < qor::tables::gbkTrailLowCount
			? qor::tables::gbkTrailLowFirst + index
			: qor::tables::gbkTrailHighFirst + (index - qor::tables::gbkTrailLowCount);
	}

	// GBK code -> code point reverse map for Encode, built from the
	// generated tables. GBK is the FULL CP936 table - the superset of the
	// GB2312 subset shared by GB_2312-80 (MIB 57) and GB2312 (MIB 2025). The
	// source is injective (21791 distinct two-byte code points, no duplicates,
	// no U+FFFD) and no single-byte code point (0x01-0x7F identity, 0x80 euro)
	// overlaps a two-byte code point, so emplace keeps exactly one byte
	// sequence per code point and the round-trip is byte-exact. Single bytes
	// are visited first, then two-byte codes in ascending lead/trail order.
	const std::map<uint32_t, uint16_t> codePointToGbk = []{
		std::map<uint32_t, uint16_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			const uint32_t cp = qor::tables::gbkByteToCodePoint[b];
			if(cp != 0)
			{
				map.emplace(cp, static_cast<uint16_t>(b));
			}
		}
		for(uint32_t leadIdx = 0; leadIdx < qor::tables::gbkLeadCount; ++leadIdx)
		{
			for(uint32_t trailIdx = 0; trailIdx < qor::tables::gbkTrailTotal; ++trailIdx)
			{
				const uint32_t cp = qor::tables::gbkTwoByteToCodePoint[leadIdx * qor::tables::gbkTrailTotal + trailIdx];
				if(cp == 0)
				{
					continue;
				}
				const uint32_t code = ((qor::tables::gbkLeadFirst + leadIdx) << 8) | trailFromIndex(trailIdx);
				map.emplace(cp, static_cast<uint16_t>(code));
			}
		}
		return map;
	}();
}

namespace qor
{
	GBKCodePage::GBKCodePage() : CodePage("GBK", "GBK", aliases, 4){ }

	GBKCodePage::~GBKCodePage() = default;

	bool GBKCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		if(space == nullptr || available == 0)
		{
			return false;
		}

		auto it = codePointToGbk.find(codePoint.Value());
		if(it == codePointToGbk.end())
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

	CodePoint GBKCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(ReplacementCodePoint);
		}

		const uint8_t lead = static_cast<uint8_t>(*chars);

		// Single-byte range: 0x00-0x80. 0x00 is excluded (U+0000 collides with
		// the zero unmapped marker) and returns the sentinel. 0x01-0x7F is the
		// ASCII identity. 0x80 is the euro sign (U+20AC), a GBK single-byte
		// extension absent from GB2312-80.
		if(lead < 0x81)
		{
			const uint32_t cp = qor::tables::gbkByteToCodePoint[lead];
			chars++;
			--available;
			if(cp == 0)
			{
				return CodePoint(ReplacementCodePoint);
			}
			return CodePoint(cp);
		}

		uint32_t leadIdx;
		if(lead >= qor::tables::gbkLeadFirst && lead < qor::tables::gbkLeadFirst + qor::tables::gbkLeadCount)
		{
			leadIdx = lead - qor::tables::gbkLeadFirst;
		}
		else
		{
			// 0xFF: invalid lead (above the 0x81-0xFE lead range).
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
		if(trail >= qor::tables::gbkTrailLowFirst && trail < qor::tables::gbkTrailLowFirst + qor::tables::gbkTrailLowCount)
		{
			trailIdx = trail - qor::tables::gbkTrailLowFirst;
		}
		else if(trail >= qor::tables::gbkTrailHighFirst && trail < qor::tables::gbkTrailHighFirst + qor::tables::gbkTrailHighCount)
		{
			trailIdx = qor::tables::gbkTrailLowCount + (trail - qor::tables::gbkTrailHighFirst);
		}
		else
		{
			// Trail outside the codec's trail ranges (0x00-0x3F and 0x7F): the
			// gap 0x7F is never a trail. Resynchronise at the trail byte. The
			// invalid trails are never valid leads (leads are 0x81-0xFE), so
			// resynchronising is lossless.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		const uint32_t cp = qor::tables::gbkTwoByteToCodePoint[leadIdx * qor::tables::gbkTrailTotal + trailIdx];
		if(cp == 0)
		{
			// Unmapped position inside the lead/trail grid (the 2149 holes the
			// full CP936 table leaves): resynchronise at the trail byte.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		chars += 2;
		available -= 2;
		return CodePoint(cp);
	}
}//qor