// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/unicode11utf7.md

// UNICODE-1-1-UTF-7 (Mib 103) is the historical MIME name for the UTF-7
// transform (RFC 1642, the 1994 predecessor of RFC 2152). It reuses the
// proven in-tree RFC 2152 algorithm from utf7.cpp verbatim; see the contract
// doc for the RFC 1642 lineage and set-definition differences.
#include "src/configuration/configuration.h"
#include <stdint.h>
#include "unicode11utf7.h"

namespace
{
	std::string aliases[] = {"csUnicode11UTF7"};

	constexpr uint32_t ReplacementCodePoint = 0xFFFD;
	constexpr uint32_t ShiftChar = '+';
	constexpr uint32_t TerminusChar = '-';
	constexpr uint32_t SurrogateHighStart = 0xD800;
	constexpr uint32_t SurrogateHighEnd = 0xDBFF;
	constexpr uint32_t SurrogateLowStart = 0xDC00;
	constexpr uint32_t SurrogateLowEnd = 0xDFFF;
	constexpr uint32_t MaxBasicMultilingualPlane = 0xFFFF;
	constexpr uint32_t MaxLegalUnicode = 0x10FFFF;

	const char Base64Alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

	// RFC 2152 set B: the RFC 2045 base64 alphabet without the '=' pad.
	bool IsSetB(uint32_t c)
	{
		return (c >= 'A' && c <= 'Z')
			|| (c >= 'a' && c <= 'z')
			|| (c >= '0' && c <= '9')
			|| c == '+'
			|| c == '/';
	}

	// RFC 2152 sets D and O, plus the rule-3 characters (tab, LF, CR, space).
	// '+' (handled as "+-"), '\' and '~' are excluded and shift-encoded.
	bool IsDirectAscii(uint32_t cp)
	{
		if(cp == 9 || cp == 10 || cp == 13 || cp == 32)
		{
			return true;
		}
		if(cp >= 33 && cp <= 41)
		{
			return true;
		}
		if(cp >= 44 && cp <= 64)
		{
			return true;
		}
		if(cp >= 65 && cp <= 90)
		{
			return true;
		}
		if(cp == 91)
		{
			return true;
		}
		if(cp >= 93 && cp <= 96)
		{
			return true;
		}
		if(cp >= 97 && cp <= 122)
		{
			return true;
		}
		if(cp >= 123 && cp <= 125)
		{
			return true;
		}
		return false;
	}

	// Base64 decode values; 0xFFFFFFFF marks a character outside set B.
	uint32_t Base64Value(uint32_t c)
	{
		if(c >= 'A' && c <= 'Z')
		{
			return static_cast<uint32_t>(c - 'A');
		}
		if(c >= 'a' && c <= 'z')
		{
			return static_cast<uint32_t>(c - 'a') + 26;
		}
		if(c >= '0' && c <= '9')
		{
			return static_cast<uint32_t>(c - '0') + 52;
		}
		if(c == '+')
		{
			return 62;
		}
		if(c == '/')
		{
			return 63;
		}
		return 0xFFFFFFFF;
	}
}

namespace qor
{
	Unicode11UTF7CodePage::Unicode11UTF7CodePage() : CodePage("UNICODE-1-1-UTF-7", "UNICODE-1-1-UTF-7", aliases, 1){ }

	Unicode11UTF7CodePage::~Unicode11UTF7CodePage() = default;

	bool Unicode11UTF7CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		if(space == nullptr || available == 0)
		{
			return false;
		}

		const uint32_t cp = codePoint.Value();

		if(cp < 0x80)
		{
			if(IsDirectAscii(cp))
			{
				*space++ = static_cast<char8_t>(cp);
				--available;
				return true;
			}

			if(cp == ShiftChar)
			{
				if(available < 2)
				{
					return false;
				}
				*space++ = static_cast<char8_t>(ShiftChar);
				*space++ = static_cast<char8_t>(TerminusChar);
				available -= 2;
				return true;
			}
		}

		if(cp > MaxLegalUnicode || (cp >= SurrogateHighStart && cp <= SurrogateLowEnd))
		{
			return false;
		}

		// RFC 2152: serialise as UTF-16BE octets (most significant first);
		// surrogate pairs contribute each half as a separate 16-bit quantity.
		uint8_t octets[4];
		size_t octetCount;

		if(cp > MaxBasicMultilingualPlane)
		{
			const uint32_t twentybit = cp - 0x10000;
			const uint32_t high = SurrogateHighStart + (twentybit >> 10);
			const uint32_t low = SurrogateLowStart + (twentybit & 0x3FF);
			octets[0] = static_cast<uint8_t>(high >> 8);
			octets[1] = static_cast<uint8_t>(high & 0xFF);
			octets[2] = static_cast<uint8_t>(low >> 8);
			octets[3] = static_cast<uint8_t>(low & 0xFF);
			octetCount = 4;
		}
		else
		{
			octets[0] = static_cast<uint8_t>(cp >> 8);
			octets[1] = static_cast<uint8_t>(cp & 0xFF);
			octetCount = 2;
		}

		const size_t base64Count = (octetCount * 8 + 5) / 6;
		const size_t needed = 1 + base64Count + 1;

		if(available < needed)
		{
			return false;
		}

		*space++ = static_cast<char8_t>(ShiftChar);

		size_t bitIndex = 0;
		for(size_t i = 0; i < base64Count; ++i)
		{
			uint32_t six = 0;
			for(int bit = 0; bit < 6; ++bit)
			{
				six <<= 1;
				const size_t octetIndex = bitIndex / 8;
				if(octetIndex < octetCount)
				{
					six |= (octets[octetIndex] >> (7 - static_cast<int>(bitIndex % 8))) & 1;
				}
				++bitIndex;
			}
			*space++ = static_cast<char8_t>(Base64Alphabet[six]);
		}

		*space++ = static_cast<char8_t>(TerminusChar);
		available -= needed;
		return true;
	}

	CodePoint Unicode11UTF7CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(ReplacementCodePoint);
		}

		const uint32_t c = static_cast<uint8_t>(*chars);

		if(c != ShiftChar)
		{
			if(c >= 0x80)
			{
				chars++;
				--available;
				return CodePoint(ReplacementCodePoint);
			}

			const CodePoint cp(c);
			chars++;
			--available;
			return cp;
		}

		if(available == 1)
		{
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		const uint32_t next = static_cast<uint8_t>(chars[1]);

		if(next == TerminusChar)
		{
			// "+-" encodes '+'.
			chars += 2;
			available -= 2;
			return CodePoint(ShiftChar);
		}

		if(!IsSetB(next))
		{
			// '+' followed by a character outside set B and not '-': ill-formed.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		size_t runLength = 1;
		while(runLength < available && IsSetB(static_cast<uint8_t>(chars[runLength])))
		{
			++runLength;
		}

		const bool terminated = runLength < available && static_cast<uint8_t>(chars[runLength]) == TerminusChar;
		const size_t base64Count = runLength - 1;
		const size_t consumedCount = terminated ? runLength + 1 : runLength;

		const size_t bitCount = base64Count * 6;
		const size_t unitCount = bitCount / 16;
		const size_t leftoverBits = bitCount - unitCount * 16;

		// Accumulate the first 32 bits (two code units) and the trailing 16
		// bits (the leftover check needs at most 14).
		uint64_t head = 0;
		size_t headBits = 0;
		uint32_t tail = 0;
		size_t tailBits = 0;
		bool illFormed = unitCount == 0;

		for(size_t i = 1; i < runLength; ++i)
		{
			const uint32_t value = Base64Value(static_cast<uint8_t>(chars[i]));

			if(headBits < 32)
			{
				head = (head << 6) | value;
				headBits += 6;
			}

			tail = (tail << 6) | value;
			tailBits += 6;
			if(tailBits > 16)
			{
				tail &= 0xFFFF;
				tailBits = 16;
			}
		}

		if(illFormed)
		{
			chars += consumedCount;
			available -= consumedCount;
			return CodePoint(ReplacementCodePoint);
		}

		// Leftover bits that do not form a complete 16-bit unit must be zero.
		for(size_t bit = 0; bit < leftoverBits; ++bit)
		{
			if((tail >> bit) & 1)
			{
				illFormed = true;
				break;
			}
		}

		const uint32_t unit0 = static_cast<uint32_t>((head >> (headBits - 16)) & 0xFFFF);

		uint32_t cp = unit0;

		if(unit0 >= SurrogateHighStart && unit0 <= SurrogateHighEnd)
		{
			// CP-3: one code point per shifted sequence. A high surrogate is
			// only valid paired with the next unit in the same sequence.
			if(unitCount >= 2)
			{
				const uint32_t unit1 = static_cast<uint32_t>((head >> (headBits - 32)) & 0xFFFF);
				if(unit1 >= SurrogateLowStart && unit1 <= SurrogateLowEnd)
				{
					cp = 0x10000 + ((unit0 - SurrogateHighStart) << 10) + (unit1 - SurrogateLowStart);
				}
				else
				{
					illFormed = true;
				}
			}
			else
			{
				illFormed = true;
			}
		}
		else if(unit0 >= SurrogateLowStart && unit0 <= SurrogateLowEnd)
		{
			illFormed = true;
		}

		chars += consumedCount;
		available -= consumedCount;

		if(illFormed)
		{
			return CodePoint(ReplacementCodePoint);
		}

		return CodePoint(cp);
	}
}//qor