// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/eucjp.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "eucjp.h"
#include "tables/eucjp.h"

namespace
{
	const std::string aliases[] = {"csEUCPkdFmtJapanese"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;

	// EUC-JP framing (de facto, plan §3.3): ASCII 0x00-0x7F is one plain byte
	// (no JIS X 0201 roman substitution); JIS X 0208 is coordinate + 0x8080
	// (two bytes, lead/trail 0xA1-0xFE); half-width katakana is 0x8E (SS2) +
	// the raw JIS X 0201 byte 0xA1-0xDF (two bytes); JIS X 0212 is 0x8F (SS3)
	// + coordinate + 0x8080 for both bytes (three bytes). 0x8E/0x8F are local
	// single-shift prefixes, not persistent designations.
	constexpr uint32_t Ss2 = 0x8E;
	constexpr uint32_t Ss3 = 0x8F;
	constexpr uint32_t EucOffset = 0x8080;
	constexpr uint32_t TrailMin = 0xA1;
	constexpr uint32_t TrailMax = 0xFE;

	// The half-width katakana block (JIS X 0201) U+FF61-U+FF9F is contiguous
	// over bytes 0xA1-0xDF, so it is decoded/encoded arithmetically rather than
	// through a table: code point = byte + 0xFEC0.
	constexpr uint32_t KatakanaCpMin = 0xFF61;
	constexpr uint32_t KatakanaCpMax = 0xFF9F;
	constexpr uint32_t KatakanaByteMin = 0xA1;
	constexpr uint32_t KatakanaByteMax = 0xDF;
	constexpr uint32_t KatakanaCpOffset = KatakanaCpMin - KatakanaByteMin;

	// A mapped EUC sequence: up to three bytes plus its length.
	struct EucSequence
	{
		uint8_t length;
		uint8_t bytes[3];
	};

	// Code point -> EUC sequence reverse map for Encode, built from the
	// generated coordinate tables. The JIS X 0208 and JIS X 0212 code-point
	// sets are disjoint (verified at generation time) and each mapping is
	// injective, so emplace never keeps a second byte sequence for a code
	// point; there is no first-match asymmetry. Half-width katakana is handled
	// arithmetically in Encode, not through this map.
	const std::map<uint32_t, EucSequence> codePointToEuc = []{
		std::map<uint32_t, EucSequence> map;
		for(uint32_t i = 0; i < qor::tables::eucjpJis0208CoordinateCount; ++i)
		{
			const uint32_t cp = qor::tables::eucjpJis0208ToCodePoint[i];
			if(cp == 0)
			{
				continue;
			}
			const uint32_t euc = (qor::tables::eucjpJis0208CoordinateMin + i) + EucOffset;
			EucSequence seq;
			seq.length = 2;
			seq.bytes[0] = static_cast<uint8_t>(euc >> 8);
			seq.bytes[1] = static_cast<uint8_t>(euc & 0xFF);
			map.emplace(cp, seq);
		}
		for(uint32_t i = 0; i < qor::tables::eucjpJis0212CoordinateCount; ++i)
		{
			const uint32_t cp = qor::tables::eucjpJis0212ToCodePoint[i];
			if(cp == 0)
			{
				continue;
			}
			const uint32_t euc = (qor::tables::eucjpJis0212CoordinateMin + i) + EucOffset;
			EucSequence seq;
			seq.length = 3;
			seq.bytes[0] = static_cast<uint8_t>(Ss3);
			seq.bytes[1] = static_cast<uint8_t>(euc >> 8);
			seq.bytes[2] = static_cast<uint8_t>(euc & 0xFF);
			map.emplace(cp, seq);
		}
		return map;
	}();
}

namespace qor
{
	EUCJPCodePage::EUCJPCodePage() : CodePage("EUC-JP", "EUC-JP", aliases, 1){ }

	EUCJPCodePage::~EUCJPCodePage() = default;

	bool EUCJPCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		if(space == nullptr || available == 0)
		{
			return false;
		}

		const uint32_t cp = codePoint.Value();

		// ASCII (JIS X 0201 roman): plain 0x00-0x7F, one byte, no substitution.
		if(cp < 0x80)
		{
			*space++ = static_cast<char8_t>(cp);
			--available;
			return true;
		}

		// Half-width katakana / punctuation (JIS X 0201): 0x8E (SS2) + the raw
		// JIS X 0201 byte. The block is contiguous, so the byte is cp - 0xFEC0.
		if(cp >= KatakanaCpMin && cp <= KatakanaCpMax)
		{
			if(available < 2)
			{
				return false;
			}
			*space++ = static_cast<char8_t>(Ss2);
			*space++ = static_cast<char8_t>(cp - KatakanaCpOffset);
			available -= 2;
			return true;
		}

		// JIS X 0208 (two bytes) or JIS X 0212 (three bytes) via the reverse map.
		auto it = codePointToEuc.find(cp);
		if(it == codePointToEuc.end())
		{
			return false;
		}

		const EucSequence seq = it->second;
		if(available < seq.length)
		{
			return false;
		}

		for(uint8_t i = 0; i < seq.length; ++i)
		{
			*space++ = static_cast<char8_t>(seq.bytes[i]);
		}
		available -= seq.length;
		return true;
	}

	CodePoint EUCJPCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(ReplacementCodePoint);
		}

		const uint8_t lead = static_cast<uint8_t>(*chars);

		// ASCII: 0x00-0x7F -> one byte; the code point is the byte value.
		if(lead < 0x80)
		{
			const CodePoint cp(lead);
			chars++;
			--available;
			return cp;
		}

		// SS2: 0x8E -> two bytes, half-width katakana (JIS X 0201).
		if(lead == Ss2)
		{
			if(available < 2)
			{
				chars++;
				--available;
				return CodePoint(ReplacementCodePoint);
			}
			const uint8_t trail = static_cast<uint8_t>(chars[1]);
			if(trail >= KatakanaByteMin && trail <= KatakanaByteMax)
			{
				const uint32_t cp = static_cast<uint32_t>(trail) + KatakanaCpOffset;
				chars += 2;
				available -= 2;
				return CodePoint(cp);
			}
			// Trail outside the katakana range: resynchronise at the trail byte.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		// SS3: 0x8F -> three bytes, JIS X 0212.
		if(lead == Ss3)
		{
			if(available < 3)
			{
				chars++;
				--available;
				return CodePoint(ReplacementCodePoint);
			}
			const uint8_t b1 = static_cast<uint8_t>(chars[1]);
			const uint8_t b2 = static_cast<uint8_t>(chars[2]);
			if(b1 >= TrailMin && b1 <= TrailMax && b2 >= TrailMin && b2 <= TrailMax)
			{
				const uint32_t coordinate = (((static_cast<uint32_t>(b1) - 0x80) << 8) | (static_cast<uint32_t>(b2) - 0x80));
				if(coordinate >= qor::tables::eucjpJis0212CoordinateMin && coordinate < qor::tables::eucjpJis0212CoordinateMin + qor::tables::eucjpJis0212CoordinateCount)
				{
					const uint32_t cp = qor::tables::eucjpJis0212ToCodePoint[coordinate - qor::tables::eucjpJis0212CoordinateMin];
					if(cp != 0)
					{
						chars += 3;
						available -= 3;
						return CodePoint(cp);
					}
				}
			}
			// Unmapped or ill-formed: resynchronise at the first coordinate byte.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		// JIS X 0208: 0xA1-0xFE -> two bytes, coordinate + 0x8080.
		if(lead >= TrailMin && lead <= TrailMax)
		{
			if(available < 2)
			{
				chars++;
				--available;
				return CodePoint(ReplacementCodePoint);
			}
			const uint8_t trail = static_cast<uint8_t>(chars[1]);
			if(trail >= TrailMin && trail <= TrailMax)
			{
				const uint32_t coordinate = (((static_cast<uint32_t>(lead) - 0x80) << 8) | (static_cast<uint32_t>(trail) - 0x80));
				if(coordinate >= qor::tables::eucjpJis0208CoordinateMin && coordinate < qor::tables::eucjpJis0208CoordinateMin + qor::tables::eucjpJis0208CoordinateCount)
				{
					const uint32_t cp = qor::tables::eucjpJis0208ToCodePoint[coordinate - qor::tables::eucjpJis0208CoordinateMin];
					if(cp != 0)
					{
						chars += 2;
						available -= 2;
						return CodePoint(cp);
					}
				}
			}
			// Unmapped or ill-formed: resynchronise at the trail byte.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		// Invalid lead (0x80-0x8D, 0x90-0xA0): resynchronise at the lead byte.
		chars++;
		--available;
		return CodePoint(ReplacementCodePoint);
	}
}//qor