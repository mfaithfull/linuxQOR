// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/shiftjis.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "shiftjis.h"
#include "tables/shiftjis.h"

namespace
{
	const std::string aliases[] = {"MS_Kanji", "csShiftJIS"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;

	// Two-byte grid index -> lead/trail byte. The grid is dense over the
	// documented lead (0x81-0x9F, 0xE0-0xFC) and trail (0x40-0x7E, 0x80-0xFC)
	// ranges; a zero entry marks an unmapped position.
	constexpr uint32_t leadFromIndex(uint32_t index)
	{
		return index < qor::tables::shiftjisLeadLowCount
			? qor::tables::shiftjisLeadLowFirst + index
			: qor::tables::shiftjisLeadHighFirst + (index - qor::tables::shiftjisLeadLowCount);
	}

	constexpr uint32_t trailFromIndex(uint32_t index)
	{
		return index < qor::tables::shiftjisTrailLowCount
			? qor::tables::shiftjisTrailLowFirst + index
			: qor::tables::shiftjisTrailHighFirst + (index - qor::tables::shiftjisTrailLowCount);
	}

	// Shift_JIS code -> code point reverse map for Encode, built from the
	// generated tables. The source table is injective, so emplace never keeps
	// a second byte sequence for a code point; iteration visits single bytes
	// then two-byte codes in ascending order, so a duplicate (none exist in
	// the source) would resolve first-match.
	const std::map<uint32_t, uint16_t> codePointToShiftJis = []{
		std::map<uint32_t, uint16_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			const uint32_t cp = qor::tables::shiftjisByteToCodePoint[b];
			if(cp != 0)
			{
				map.emplace(cp, static_cast<uint16_t>(b));
			}
		}
		for(uint32_t leadIdx = 0; leadIdx < qor::tables::shiftjisLeadTotal; ++leadIdx)
		{
			for(uint32_t trailIdx = 0; trailIdx < qor::tables::shiftjisTrailTotal; ++trailIdx)
			{
				const uint32_t cp = qor::tables::shiftjisTwoByteToCodePoint[leadIdx * qor::tables::shiftjisTrailTotal + trailIdx];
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
	ShiftJISCodePage::ShiftJISCodePage() : CodePage("Shift_JIS", "Shift_JIS", aliases, 2){ }

	ShiftJISCodePage::~ShiftJISCodePage() = default;

	bool ShiftJISCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		if(space == nullptr || available == 0)
		{
			return false;
		}

		auto it = codePointToShiftJis.find(codePoint.Value());
		if(it == codePointToShiftJis.end())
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

	CodePoint ShiftJISCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(ReplacementCodePoint);
		}

		const uint8_t lead = static_cast<uint8_t>(*chars);

		// Single-byte range: 0x20-0x7E (ASCII, with the source's 0x5C ->
		// U+00A5 YEN SIGN and 0x7E -> U+203E OVERLINE) and 0xA1-0xDF
		// half-width katakana. Bytes with no entry (C0 controls, 0x7F) are
		// unmapped and return the sentinel.
		if(lead < 0x80 || (lead >= 0xA1 && lead <= 0xDF))
		{
			const uint32_t cp = qor::tables::shiftjisByteToCodePoint[lead];
			chars++;
			--available;
			if(cp == 0)
			{
				return CodePoint(ReplacementCodePoint);
			}
			return CodePoint(cp);
		}

		uint32_t leadIdx;
		if(lead >= qor::tables::shiftjisLeadLowFirst && lead < qor::tables::shiftjisLeadLowFirst + qor::tables::shiftjisLeadLowCount)
		{
			leadIdx = lead - qor::tables::shiftjisLeadLowFirst;
		}
		else if(lead >= qor::tables::shiftjisLeadHighFirst && lead < qor::tables::shiftjisLeadHighFirst + qor::tables::shiftjisLeadHighCount)
		{
			leadIdx = qor::tables::shiftjisLeadLowCount + (lead - qor::tables::shiftjisLeadHighFirst);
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
		if(trail >= qor::tables::shiftjisTrailLowFirst && trail < qor::tables::shiftjisTrailLowFirst + qor::tables::shiftjisTrailLowCount)
		{
			trailIdx = trail - qor::tables::shiftjisTrailLowFirst;
		}
		else if(trail >= qor::tables::shiftjisTrailHighFirst && trail < qor::tables::shiftjisTrailHighFirst + qor::tables::shiftjisTrailHighCount)
		{
			trailIdx = qor::tables::shiftjisTrailLowCount + (trail - qor::tables::shiftjisTrailHighFirst);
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

		const uint32_t cp = qor::tables::shiftjisTwoByteToCodePoint[leadIdx * qor::tables::shiftjisTrailTotal + trailIdx];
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