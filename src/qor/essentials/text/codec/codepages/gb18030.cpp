// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/gb18030.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include <algorithm>
#include <iterator>
#include "gb18030.h"
#include "tables/gb18030.h"

namespace
{
	const std::string aliases[] = {"csGB18030"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;

	// Four-byte algorithm constants for the index gb18030 ranges. The ranges
	// index represents the four-byte domain with 207 anchor ranges plus trivial
	// limit checks: a pointer in (39419, 189000) or above 1237575 is unmapped,
	// and pointer 7457 maps to U+E7C7 (a special case the anchor list does not
	// carry). The strides decompose a pointer into its four bytes - b1
	// 0x81-0xFE, b2 0x30-0x39, b3 0x81-0xFE, b4 0x30-0x39. These constants are
	// verified against the source data at generation time by
	// tools/codepage-tables/gen_gb18030_tables.py.
	constexpr uint32_t RangeNullLowBound = 39419;
	constexpr uint32_t RangeAstralPointer = 189000;
	constexpr uint32_t RangeMaxPointer = 1237575;
	constexpr uint32_t SpecialPointer = 7457;
	constexpr uint32_t SpecialCodePoint = 0xE7C7;
	constexpr uint32_t PointerStride1 = 12600;   // 10 * 126 * 10
	constexpr uint32_t PointerStride2 = 1260;    // 10 * 126
	constexpr uint32_t PointerStride3 = 10;

	// Two-byte grid index -> trail byte. The grid is dense over the documented
	// trail (0x40-0x7E, 0x80-0xFE) ranges; the lead range is single (0x81-0xFE),
	// so the lead byte is leadFirst + index directly.
	constexpr uint32_t trailFromIndex(uint32_t index)
	{
		return index < qor::tables::gb18030TrailLowCount
			? qor::tables::gb18030TrailLowFirst + index
			: qor::tables::gb18030TrailHighFirst + (index - qor::tables::gb18030TrailLowCount);
	}

	// The code point for a four-byte pointer (the index gb18030 ranges code
	// point). Returns 0 for an unmapped pointer (the null region and above the
	// maximum). U+0000 is never a mapped code point, so 0 is an unambiguous null
	// marker. The anchor list is sorted by pointer, so the last anchor at or
	// below the pointer is found by binary search.
	uint32_t rangesCodePoint(uint32_t pointer)
	{
		if(pointer > RangeNullLowBound && pointer < RangeAstralPointer)
		{
			return 0;
		}
		if(pointer > RangeMaxPointer)
		{
			return 0;
		}
		if(pointer == SpecialPointer)
		{
			return SpecialCodePoint;
		}
		const auto it = std::upper_bound(
			qor::tables::gb18030RangePointer.begin(),
			qor::tables::gb18030RangePointer.end(),
			pointer);
		const size_t index = static_cast< size_t >(std::distance(qor::tables::gb18030RangePointer.begin(), it)) - 1;
		return qor::tables::gb18030RangeCodePoint[index] + pointer - qor::tables::gb18030RangePointer[index];
	}

	// The pointer for a code point (the index gb18030 ranges pointer). Returns
	// false only when no anchor code point is at or below the code point - that
	// requires a code point below U+0080, which is ASCII and never reaches the
	// four-byte path. The anchor list is sorted by code point, so the last anchor
	// at or below the code point is found by binary search.
	bool rangesPointer(uint32_t codePoint, uint32_t& pointer)
	{
		if(codePoint == SpecialCodePoint)
		{
			pointer = SpecialPointer;
			return true;
		}
		const auto it = std::upper_bound(
			qor::tables::gb18030RangeCodePoint.begin(),
			qor::tables::gb18030RangeCodePoint.end(),
			codePoint);
		if(it == qor::tables::gb18030RangeCodePoint.begin())
		{
			return false;
		}
		const size_t index = static_cast< size_t >(std::distance(qor::tables::gb18030RangeCodePoint.begin(), it)) - 1;
		pointer = qor::tables::gb18030RangePointer[index] + codePoint - qor::tables::gb18030RangeCodePoint[index];
		return true;
	}

	// GB18030 code point -> two-byte code reverse map for Encode, built from the
	// generated two-byte grid. The grid is dense (23940 positions, no unmapped)
	// and holds 23939 distinct code points; exactly one is duplicated - U+3000
	// at both 0xA1 0xA1 and 0xA3 0xA0 - so emplace in ascending index order keeps
	// the first pointer for U+3000 (0xA1 0xA1) and the round-trip is byte-exact
	// everywhere except 0xA3 0xA0. Single bytes are plain logic (ASCII identity)
	// and are not in this map.
	const std::map<uint32_t, uint16_t> codePointToTwoByte = []{
		std::map<uint32_t, uint16_t> map;
		for(uint32_t leadIdx = 0; leadIdx < qor::tables::gb18030LeadCount; ++leadIdx)
		{
			for(uint32_t trailIdx = 0; trailIdx < qor::tables::gb18030TrailTotal; ++trailIdx)
			{
				const uint32_t cp = qor::tables::gb18030TwoByteToCodePoint[leadIdx * qor::tables::gb18030TrailTotal + trailIdx];
				if(cp == 0)
				{
					continue;
				}
				const uint32_t code = ((qor::tables::gb18030LeadFirst + leadIdx) << 8) | trailFromIndex(trailIdx);
				map.emplace(cp, static_cast< uint16_t >(code));
			}
		}
		return map;
	}();
}

namespace qor
{
	GB18030CodePage::GB18030CodePage() : CodePage("GB18030", "GB18030", aliases, 1){ }

	GB18030CodePage::~GB18030CodePage() = default;

	bool GB18030CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		if(space == nullptr || available == 0)
		{
			return false;
		}

		const uint32_t cp = codePoint.Value();

		// U+0000 is excluded (it collides with the zero unmapped marker).
		if(cp == 0)
		{
			return false;
		}

		// Single-byte range: 0x01-0x7F is the ASCII identity. (0x00 was excluded
		// above; available is at least 1 here, so one unit always fits.)
		if(cp < 0x80)
		{
			*space++ = static_cast< char8_t >(cp);
			--available;
			return true;
		}

		// Two-byte grid (the first pointer wins for the duplicated U+3000).
		const auto it = codePointToTwoByte.find(cp);
		if(it != codePointToTwoByte.end())
		{
			const uint16_t code = it->second;
			if(available < 2)
			{
				return false;
			}
			*space++ = static_cast< char8_t >(code >> 8);
			*space++ = static_cast< char8_t >(code & 0xFF);
			available -= 2;
			return true;
		}

		// Four-byte range. Compute the pointer, then validate the round-trip: the
		// computed pointer must decode back to the same code point. This rejects
		// code points that are not in the mapping and would not round-trip - the
		// surrogate halves, the nineteen private-use code points the WHATWG encoder
		// maps through its asymmetric side table (not implemented here, because
		// they would not round-trip), and code points beyond U+10FFFF.
		uint32_t pointer;
		if(!rangesPointer(cp, pointer))
		{
			return false;
		}
		if(rangesCodePoint(pointer) != cp)
		{
			return false;
		}
		if(available < 4)
		{
			return false;
		}

		*space++ = static_cast< char8_t >(0x81 + pointer / PointerStride1);
		*space++ = static_cast< char8_t >(0x30 + (pointer / PointerStride2) % 10);
		*space++ = static_cast< char8_t >(0x81 + (pointer / PointerStride3) % 126);
		*space++ = static_cast< char8_t >(0x30 + pointer % 10);
		available -= 4;
		return true;
	}

	CodePoint GB18030CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(ReplacementCodePoint);
		}

		const uint8_t lead = static_cast< uint8_t >(*chars);

		// Single-byte range: 0x00-0x7F. 0x00 is excluded (U+0000 collides with
		// the zero unmapped marker) and returns the sentinel. 0x01-0x7F is the
		// ASCII identity.
		if(lead < 0x80)
		{
			chars++;
			--available;
			if(lead == 0x00)
			{
				return CodePoint(ReplacementCodePoint);
			}
			return CodePoint(lead);
		}

		// 0x80 is an invalid lead here - a deviation from the WHATWG decoder
		// (which maps 0x80 to U+20AC) and from the GBK codec. The GB18030 standard
		// defines no single-byte euro sign; U+20AC is two-byte (0xA2 0xE3).
		if(lead == 0x80)
		{
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		// 0xFF: invalid lead (above the 0x81-0xFE lead range).
		if(lead > 0xFE)
		{
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		// Lead 0x81-0xFE.
		if(available < 2)
		{
			// Truncated two-byte sequence: resynchronise at the trail byte.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		const uint8_t trail = static_cast< uint8_t >(chars[1]);

		// Trail 0x30-0x39: four-byte sequence.
		if(trail >= 0x30 && trail <= 0x39)
		{
			if(available < 4)
			{
				// Truncated four-byte sequence: resynchronise at the second byte
				// (consume the lead only). This is the GB18030 four-byte truncation
				// risk (plan section 10).
				chars++;
				--available;
				return CodePoint(ReplacementCodePoint);
			}

			const uint8_t third = static_cast< uint8_t >(chars[2]);
			const uint8_t fourth = static_cast< uint8_t >(chars[3]);

			// The third byte must be 0x81-0xFE and the fourth 0x30-0x39. A
			// malformed third or fourth byte resynchronises at the second byte
			// (consume the lead only), matching the WHATWG restore semantics.
			if(third < 0x81 || third > 0xFE || fourth < 0x30 || fourth > 0x39)
			{
				chars++;
				--available;
				return CodePoint(ReplacementCodePoint);
			}

			const uint32_t pointer =
				(static_cast< uint32_t >(lead) - 0x81) * PointerStride1 +
				(static_cast< uint32_t >(trail) - 0x30) * PointerStride2 +
				(static_cast< uint32_t >(third) - 0x81) * PointerStride3 +
				(static_cast< uint32_t >(fourth) - 0x30);

			const uint32_t cp = rangesCodePoint(pointer);
			chars += 4;
			available -= 4;
			if(cp == 0)
			{
				// Null region (pointer in (39419, 189000)) or above the maximum:
				// unmapped, consume all four units.
				return CodePoint(ReplacementCodePoint);
			}
			return CodePoint(cp);
		}

		// Trail 0x40-0x7E or 0x80-0xFE: two-byte sequence. The grid is dense, so
		// every valid trail maps.
		uint32_t trailIdx;
		if(trail >= qor::tables::gb18030TrailLowFirst && trail < qor::tables::gb18030TrailLowFirst + qor::tables::gb18030TrailLowCount)
		{
			trailIdx = trail - qor::tables::gb18030TrailLowFirst;
		}
		else if(trail >= qor::tables::gb18030TrailHighFirst && trail < qor::tables::gb18030TrailHighFirst + qor::tables::gb18030TrailHighCount)
		{
			trailIdx = qor::tables::gb18030TrailLowCount + (trail - qor::tables::gb18030TrailHighFirst);
		}
		else
		{
			// Trail outside the codec's trail ranges (0x00-0x2F, 0x3A-0x3F and
			// 0x7F): the gap 0x7F is never a trail. Resynchronise at the trail byte.
			// The invalid trails are never valid leads (leads are 0x81-0xFE), so
			// resynchronising is lossless.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		const uint32_t leadIdx = lead - qor::tables::gb18030LeadFirst;
		const uint32_t cp = qor::tables::gb18030TwoByteToCodePoint[leadIdx * qor::tables::gb18030TrailTotal + trailIdx];

		// The grid is dense (no unmapped positions), so cp is never 0. Defensively:
		// were it 0, resynchronise at the trail byte.
		if(cp == 0)
		{
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		chars += 2;
		available -= 2;
		return CodePoint(cp);
	}
}//qor