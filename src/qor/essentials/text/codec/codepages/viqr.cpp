// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/viqr.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include <vector>
#include "viqr.h"
#include "tables/viqr.h"

namespace
{
	const std::string aliases[] = {"csVIQR"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;

	// RFC 1456 Table 2 diacritic continuation bytes: shape (^ + () and tone
	// (` ' ? ~ .). The d-bar continuation (a repeated d/D) is handled separately.
	bool isDiacritic(uint8_t byte)
	{
		return byte == '^' || byte == '+' || byte == '(' ||
		       byte == '`' || byte == '\'' || byte == '?' ||
		       byte == '~' || byte == '.';
	}

	// The 14 VIQR base letters; any other byte cannot start a sequence.
	bool isBaseLetter(uint8_t byte)
	{
		return byte == 'a' || byte == 'e' || byte == 'i' || byte == 'o' ||
		       byte == 'u' || byte == 'y' || byte == 'd' ||
		       byte == 'A' || byte == 'E' || byte == 'I' || byte == 'O' ||
		       byte == 'U' || byte == 'Y' || byte == 'D';
	}

	// Pack up to four bytes little-endian into a uint32 for sequence lookup.
	uint32_t packSequence(const uint8_t* bytes, uint8_t count)
	{
		uint32_t packed = 0;
		for(uint8_t i = 0; i < count; ++i)
		{
			packed |= static_cast< uint32_t >(bytes[i]) << (8 * i);
		}
		return packed;
	}

	// code point -> VIQR sequence, built from the generated table.
	const std::map< uint32_t, std::vector< char8_t > > codePointToSequence = []{
		std::map< uint32_t, std::vector< char8_t > > map;
		for(const auto& entry : qor::tables::viqrSequences)
		{
			std::vector< char8_t > sequence;
			sequence.reserve(entry.length);
			for(uint8_t i = 0; i < entry.length; ++i)
			{
				sequence.push_back(static_cast< char8_t >(entry.sequence[i]));
			}
			map.emplace(entry.codePoint, sequence);
		}
		return map;
	}();

	// packed VIQR sequence -> code point, for the longest-match decode walk.
	const std::map< uint32_t, uint32_t > packedSequenceToCodePoint = []{
		std::map< uint32_t, uint32_t > map;
		for(const auto& entry : qor::tables::viqrSequences)
		{
			map.emplace(packSequence(entry.sequence, entry.length), entry.codePoint);
		}
		return map;
	}();
}

namespace qor
{
	VIQRCodePage::VIQRCodePage() : CodePage("VIQR", "VIQR", aliases, 1){ }

	VIQRCodePage::~VIQRCodePage() = default;

	bool VIQRCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		if(space == nullptr || available == 0)
		{
			return false;
		}

		const auto it = codePointToSequence.find(codePoint.Value());
		if(it == codePointToSequence.end())
		{
			return false;
		}

		const std::vector< char8_t >& sequence = it->second;
		if(available < sequence.size())
		{
			return false;
		}

		for(const char8_t byte : sequence)
		{
			*space++ = byte;
		}
		available -= static_cast< size_t >(sequence.size());
		return true;
	}

	CodePoint VIQRCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(ReplacementCodePoint);
		}

		const uint8_t base = static_cast< uint8_t >(*chars);

		// A byte that cannot start a Vietnamese sequence is consumed and reported
		// as the sentinel (resynchronisation).
		if(!isBaseLetter(base))
		{
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		// d-bar: "dd" -> U+0111, "DD" -> U+0110; otherwise the bare letter.
		if(base == 'd' || base == 'D')
		{
			if(available >= 2 && static_cast< uint8_t >(chars[1]) == base)
			{
				chars += 2;
				available -= 2;
				return CodePoint(base == 'd' ? 0x0111 : 0x0110);
			}
			chars++;
			--available;
			return CodePoint(base);
		}

		// Vowel bases: consume the base, then any diacritic continuation bytes,
		// taking the longest sequence that maps to a code point (CP-3: one code
		// point per sequence). Every valid longer sequence has a valid shorter
		// prefix, so recording the longest valid prefix is complete.
		uint32_t packed = base;
		uint32_t bestPacked = base;
		size_t bestLength = 1;

		for(size_t i = 1; i < 3 && i < available; ++i)
		{
			const uint8_t byte = static_cast< uint8_t >(chars[i]);
			if(!isDiacritic(byte))
			{
				break;
			}
			packed |= static_cast< uint32_t >(byte) << (8 * i);
			const auto it = packedSequenceToCodePoint.find(packed);
			if(it != packedSequenceToCodePoint.end())
			{
				bestPacked = packed;
				bestLength = i + 1;
			}
		}

		chars += bestLength;
		available -= bestLength;
		return CodePoint(packedSequenceToCodePoint.at(bestPacked));
	}
}//qor