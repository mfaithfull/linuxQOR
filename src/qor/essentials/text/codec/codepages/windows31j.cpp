// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/windows31j.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "windows31j.h"
#include "tables/windows31j.h"

namespace
{
	const std::string aliases[] = {"csWindows31J"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;

	// Two-byte grid index -> lead/trail byte. The grid is dense over the
	// documented lead (0x81-0x9F, 0xE0-0xFC) and trail (0x40-0x7E, 0x80-0xFC)
	// ranges; a zero entry marks an unmapped position.
	constexpr uint32_t leadFromIndex(uint32_t index)
	{
		return index < qor::tables::windows31jLeadLowCount
			? qor::tables::windows31jLeadLowFirst + index
			: qor::tables::windows31jLeadHighFirst + (index - qor::tables::windows31jLeadLowCount);
	}

	constexpr uint32_t trailFromIndex(uint32_t index)
	{
		return index < qor::tables::windows31jTrailLowCount
			? qor::tables::windows31jTrailLowFirst + index
			: qor::tables::windows31jTrailHighFirst + (index - qor::tables::windows31jTrailLowCount);
	}

	// Windows-31J code -> code point reverse map for Encode, built from the
	// generated tables. The source table is NOT injective (396 code points are
	// duplicated between the base area and the NEC/IBM extension leads
	// 0xED-0xEE vs 0xFA-0xFC), so emplace keeps the FIRST byte sequence for a
	// code point: single bytes are visited first, then two-byte codes in
	// ascending lead/trail order. Decode of that first-match sequence returns
	// the code point; a later duplicate sequence decodes to the same code point
	// but is never re-emitted by Encode (first-match asymmetry).
	const std::map<uint32_t, uint16_t> codePointToWindows31J = []{
		std::map<uint32_t, uint16_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			const uint32_t cp = qor::tables::windows31jByteToCodePoint[b];
			if(cp != 0)
			{
				map.emplace(cp, static_cast<uint16_t>(b));
			}
		}
		for(uint32_t leadIdx = 0; leadIdx < qor::tables::windows31jLeadTotal; ++leadIdx)
		{
			for(uint32_t trailIdx = 0; trailIdx < qor::tables::windows31jTrailTotal; ++trailIdx)
			{
				const uint32_t cp = qor::tables::windows31jTwoByteToCodePoint[leadIdx * qor::tables::windows31jTrailTotal + trailIdx];
				if(cp == 0)
				{
					continue;
				}
				map.emplace(cp, static_cast<uint16_t>((leadFromIndex(leadIdx) << 8) | trailFromIndex(trailIdx)));
			}
		}
		return map;
	}();
}

namespace qor
{
	Windows31JCodePage::Windows31JCodePage() : CodePage("Windows-31J", "Windows-31J", aliases, 1){ }

	Windows31JCodePage::~Windows31JCodePage() = default;

	bool Windows31JCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		if(space == nullptr || available == 0)
		{
			return false;
		}

		auto it = codePointToWindows31J.find(codePoint.Value());
		if(it == codePointToWindows31J.end())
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

	CodePoint Windows31JCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(ReplacementCodePoint);
		}

		const uint8_t lead = static_cast<uint8_t>(*chars);

		// Single-byte range: 0x01-0x7F (ASCII and C0 controls; the source maps
		// 0x5C -> U+005C REVERSE SOLIDUS and 0x7E -> U+007E TILDE as plain
		// ASCII) and 0xA1-0xDF half-width katakana. Byte 0x00 maps to U+0000 in
		// the source, but U+0000 collides with the zero unmapped marker, so it
		// is excluded and returns the sentinel. Bytes with no entry (0x80,
		// 0x81-0x9F and 0xE0-0xFC leads, 0xA0, 0xFD-0xFF) are unmapped and
		// return the sentinel.
		if(lead < 0x80 || (lead >= 0xA1 && lead <= 0xDF))
		{
			const uint32_t cp = qor::tables::windows31jByteToCodePoint[lead];
			chars++;
			--available;
			if(cp == 0)
			{
				return CodePoint(ReplacementCodePoint);
			}
			return CodePoint(cp);
		}

		uint32_t leadIdx;
		if(lead >= qor::tables::windows31jLeadLowFirst && lead < qor::tables::windows31jLeadLowFirst + qor::tables::windows31jLeadLowCount)
		{
			leadIdx = lead - qor::tables::windows31jLeadLowFirst;
		}
		else if(lead >= qor::tables::windows31jLeadHighFirst && lead < qor::tables::windows31jLeadHighFirst + qor::tables::windows31jLeadHighCount)
		{
			leadIdx = qor::tables::windows31jLeadLowCount + (lead - qor::tables::windows31jLeadHighFirst);
		}
		else
		{
			// 0x80, 0xA0, 0xFD-0xFF: invalid lead.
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
		if(trail >= qor::tables::windows31jTrailLowFirst && trail < qor::tables::windows31jTrailLowFirst + qor::tables::windows31jTrailLowCount)
		{
			trailIdx = trail - qor::tables::windows31jTrailLowFirst;
		}
		else if(trail >= qor::tables::windows31jTrailHighFirst && trail < qor::tables::windows31jTrailHighFirst + qor::tables::windows31jTrailHighCount)
		{
			trailIdx = qor::tables::windows31jTrailLowCount + (trail - qor::tables::windows31jTrailHighFirst);
		}
		else
		{
			// Trail outside the codec's trail ranges (0x00-0x3F, 0x7F):
			// resynchronise at the trail byte. Trail bytes below 0x80 include
			// 0x5C and 0x7E, which are valid trails (the lead disambiguates);
			// the invalid trails are never valid leads, so resynchronising is
			// lossless.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		const uint32_t cp = qor::tables::windows31jTwoByteToCodePoint[leadIdx * qor::tables::windows31jTrailTotal + trailIdx];
		if(cp == 0)
		{
			// Unmapped position inside the lead/trail grid: resynchronise at
			// the trail byte.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		chars += 2;
		available -= 2;
		return CodePoint(cp);
	}
}//qor