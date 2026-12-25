// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/eucfixwidjapanese.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "eucfixwidjapanese.h"
#include "tables/eucfixwidjapanese.h"

namespace
{
	const std::string aliases[] = {"csEUCFixWidJapanese"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;

	// Extended_UNIX_Code_Fixed_Width_for_Japanese (MIB 19) framing, per the
	// IANA registry byte definition (character-sets-1.csv rows 111-123): every
	// character is exactly two octets. Lead 0x00 carries ASCII (trail
	// 0x20-0x7E) and half-width katakana (trail 0xA1-0xDF); lead 0xA0-0xFF
	// carries JIS X 0208 (trail 0xA0-0xFF, coordinate + 0x8080) and JIS X 0212
	// (trail 0x21-0x7E, coord_lo used raw). The two leads are disjoint, and per
	// lead the trails are disjoint, so the decoder is stateless and
	// self-synchronising at a boundary.
	constexpr uint32_t AsciiLead = 0x00;
	constexpr uint32_t AsciiTrailMin = 0x20;
	constexpr uint32_t AsciiTrailMax = 0x7E;
	constexpr uint32_t JisLeadMin = 0xA0;
	constexpr uint32_t JisLeadMax = 0xFF;
	constexpr uint32_t JisTrailMin = 0xA0;
	constexpr uint32_t JisTrailMax = 0xFF;
	constexpr uint32_t X0212TrailMin = 0x21;
	constexpr uint32_t X0212TrailMax = 0x7E;
	constexpr uint32_t FixedWidthOffset = 0x8080;
	constexpr uint32_t X0212FirstByteOffset = 0x80;

	// The half-width katakana block (JIS X 0201) U+FF61-U+FF9F is contiguous
	// over bytes 0xA1-0xDF, so it is decoded/encoded arithmetically rather than
	// through a table: code point = byte + 0xFEC0. The registry's coarse trail
	// range is A0-FF, but the mapping source defines only 0xA1-0xDF, so bytes
	// 0xA0 and 0xE0-0xFF are outside the mapped block and decode to the sentinel.
	constexpr uint32_t KatakanaCpMin = 0xFF61;
	constexpr uint32_t KatakanaCpMax = 0xFF9F;
	constexpr uint32_t KatakanaByteMin = 0xA1;
	constexpr uint32_t KatakanaByteMax = 0xDF;
	constexpr uint32_t KatakanaCpOffset = KatakanaCpMin - KatakanaByteMin;

	// Code point -> fixed-width two-byte sequence reverse map for Encode, built
	// from the generated coordinate tables. The JIS X 0208 and JIS X 0212
	// code-point sets are disjoint (verified at generation time) and each
	// mapping is injective, so emplace never keeps a second byte sequence for a
	// code point. Half-width katakana and ASCII are handled arithmetically in
	// Encode, not through this map.
	const std::map<uint32_t, uint16_t> codePointToFixedWidth = []{
		std::map<uint32_t, uint16_t> map;
		for(uint32_t i = 0; i < qor::tables::eucfixwidJis0208CoordinateCount; ++i)
		{
			const uint32_t cp = qor::tables::eucfixwidJis0208ToCodePoint[i];
			if(cp == 0)
			{
				continue;
			}
			const uint32_t sequence = (qor::tables::eucfixwidJis0208CoordinateMin + i) + FixedWidthOffset;
			map.emplace(cp, static_cast<uint16_t>(sequence));
		}
		for(uint32_t i = 0; i < qor::tables::eucfixwidJis0212CoordinateCount; ++i)
		{
			const uint32_t cp = qor::tables::eucfixwidJis0212ToCodePoint[i];
			if(cp == 0)
			{
				continue;
			}
			const uint32_t coordinate = qor::tables::eucfixwidJis0212CoordinateMin + i;
			const uint32_t sequence = (((coordinate >> 8) + X0212FirstByteOffset) << 8) | (coordinate & 0xFF);
			map.emplace(cp, static_cast<uint16_t>(sequence));
		}
		return map;
	}();
}

namespace qor
{
	EUCFixWidJapaneseCodePage::EUCFixWidJapaneseCodePage() : CodePage("Extended_UNIX_Code_Fixed_Width_for_Japanese", "Extended_UNIX_Code_Fixed_Width_for_Japanese", aliases, 1){ }

	EUCFixWidJapaneseCodePage::~EUCFixWidJapaneseCodePage() = default;

	bool EUCFixWidJapaneseCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		if(space == nullptr || available == 0)
		{
			return false;
		}

		const uint32_t cp = codePoint.Value();

		// ASCII (US-ASCII): 0x00 + the plain byte 0x20-0x7E. There is no JIS
		// X 0201 roman substitution (0x5C stays U+005C, 0x7E stays U+007E).
		// Code points below 0x20 are outside the ASCII trail range and are not
		// encodable.
		if(cp >= AsciiTrailMin && cp <= AsciiTrailMax)
		{
			if(available < 2)
			{
				return false;
			}
			*space++ = static_cast<char8_t>(AsciiLead);
			*space++ = static_cast<char8_t>(cp);
			available -= 2;
			return true;
		}

		// Half-width katakana / punctuation (JIS X 0201): 0x00 + the raw JIS
		// X 0201 byte 0xA1-0xDF. The block is contiguous, so the byte is
		// cp - 0xFEC0.
		if(cp >= KatakanaCpMin && cp <= KatakanaCpMax)
		{
			if(available < 2)
			{
				return false;
			}
			*space++ = static_cast<char8_t>(AsciiLead);
			*space++ = static_cast<char8_t>(cp - KatakanaCpOffset);
			available -= 2;
			return true;
		}

		// JIS X 0208 or JIS X 0212 (both two bytes) via the reverse map.
		auto it = codePointToFixedWidth.find(cp);
		if(it == codePointToFixedWidth.end())
		{
			return false;
		}

		if(available < 2)
		{
			return false;
		}

		const uint16_t sequence = it->second;
		*space++ = static_cast<char8_t>(sequence >> 8);
		*space++ = static_cast<char8_t>(sequence & 0xFF);
		available -= 2;
		return true;
	}

	CodePoint EUCFixWidJapaneseCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(ReplacementCodePoint);
		}

		const uint8_t lead = static_cast<uint8_t>(*chars);

		// Lead 0x00: two bytes. Trail 0x20-0x7E -> ASCII (code point = trail);
		// trail 0xA1-0xDF -> half-width katakana (code point = trail + 0xFEC0).
		// Trail 0xA0 and 0xE0-0xFF are outside the mapping-source katakana block.
		if(lead == AsciiLead)
		{
			if(available < 2)
			{
				chars++;
				--available;
				return CodePoint(ReplacementCodePoint);
			}
			const uint8_t trail = static_cast<uint8_t>(chars[1]);
			if(trail >= AsciiTrailMin && trail <= AsciiTrailMax)
			{
				const CodePoint cp(trail);
				chars += 2;
				available -= 2;
				return cp;
			}
			if(trail >= KatakanaByteMin && trail <= KatakanaByteMax)
			{
				const uint32_t cp = static_cast<uint32_t>(trail) + KatakanaCpOffset;
				chars += 2;
				available -= 2;
				return CodePoint(cp);
			}
			// Trail outside both ranges: resynchronise at the trail byte.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		// Lead 0xA0-0xFF: two bytes. Trail 0x21-0x7E -> JIS X 0212 (coordinate
		// = (lead-0x80)<<8 | trail, trail used raw); trail 0xA0-0xFF -> JIS
		// X 0208 (coordinate = (lead-0x80)<<8 | (trail-0x80), i.e. coordinate +
		// 0x8080).
		if(lead >= JisLeadMin && lead <= JisLeadMax)
		{
			if(available < 2)
			{
				chars++;
				--available;
				return CodePoint(ReplacementCodePoint);
			}
			const uint8_t trail = static_cast<uint8_t>(chars[1]);

			// JIS X 0212: trail 0x21-0x7E used raw.
			if(trail >= X0212TrailMin && trail <= X0212TrailMax)
			{
				const uint32_t coordinate = (((static_cast<uint32_t>(lead) - 0x80) << 8) | static_cast<uint32_t>(trail));
				if(coordinate >= qor::tables::eucfixwidJis0212CoordinateMin && coordinate < qor::tables::eucfixwidJis0212CoordinateMin + qor::tables::eucfixwidJis0212CoordinateCount)
				{
					const uint32_t cp = qor::tables::eucfixwidJis0212ToCodePoint[coordinate - qor::tables::eucfixwidJis0212CoordinateMin];
					if(cp != 0)
					{
						chars += 2;
						available -= 2;
						return CodePoint(cp);
					}
				}
				// Unmapped or ill-formed: resynchronise at the trail byte.
				chars++;
				--available;
				return CodePoint(ReplacementCodePoint);
			}

			// JIS X 0208: trail 0xA0-0xFF, coordinate + 0x8080.
			if(trail >= JisTrailMin && trail <= JisTrailMax)
			{
				const uint32_t coordinate = (((static_cast<uint32_t>(lead) - 0x80) << 8) | (static_cast<uint32_t>(trail) - 0x80));
				if(coordinate >= qor::tables::eucfixwidJis0208CoordinateMin && coordinate < qor::tables::eucfixwidJis0208CoordinateMin + qor::tables::eucfixwidJis0208CoordinateCount)
				{
					const uint32_t cp = qor::tables::eucfixwidJis0208ToCodePoint[coordinate - qor::tables::eucfixwidJis0208CoordinateMin];
					if(cp != 0)
					{
						chars += 2;
						available -= 2;
						return CodePoint(cp);
					}
				}
				// Unmapped or ill-formed: resynchronise at the trail byte.
				chars++;
				--available;
				return CodePoint(ReplacementCodePoint);
			}

			// Trail outside both ranges (0x01-0x20, 0x7F): resynchronise at the trail byte.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		// Invalid lead (0x01-0x1F, 0x80-0x9F): resynchronise at the lead byte.
		chars++;
		--available;
		return CodePoint(ReplacementCodePoint);
	}
}//qor