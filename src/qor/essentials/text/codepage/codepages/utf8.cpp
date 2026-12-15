// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codepage/codepages/utf8.md

#include "src/configuration/configuration.h"

#include "utf8.h"
#include "utf8table.h"

namespace
{
	std::string aliases[] = {"csUTF8"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;
	constexpr uint32_t MaxLegalUnicode = 0x10FFFF;
	constexpr uint32_t SurrogateHighStart = 0xD800;
	constexpr uint32_t SurrogateLowEnd = 0xDFFF;
	constexpr uint8_t ReplacementCharacterStringLength = 3;
	constexpr uint32_t MaxBasicLatin = 0x007F;
	constexpr uint32_t MaxBasicMultilingualPlane = 0xFFFF;

	static const unsigned char SequenceMask[7] =
	{
		0x00, 0x7F, 0x1F, 0x0F,
		0x07, 0x03, 0x01
	};

	static const char32_t SequenceMinimum[7] =
	{
		0x0000, 0x0000, 0x0080, 0x0800,
		0x10000, MaxLegalUnicode, MaxLegalUnicode
	};

}//

namespace qor
{
	UTF8CodePage::UTF8CodePage() : CodePage("UTF-8", "UTF-8", aliases, 1){ }

	UTF8CodePage::~UTF8CodePage() = default;

	uint8_t GetEncodedLength(CodePoint& cp)
	{
		uint8_t encoded_length;

		// Determine encoded length of code point

		if (cp.Value() <= MaxBasicLatin)
		{
			encoded_length = 1;
		}
		else if(cp.Value() <= 0x7FF)
		{
			encoded_length = 2;
		}
		else if (cp.Value() >= SurrogateHighStart && cp.Value() <= SurrogateLowEnd)
		{
			encoded_length = ReplacementCharacterStringLength;
			cp = ReplacementCodePoint;
		}
		else if (cp.Value() <= MaxBasicMultilingualPlane)
		{
			encoded_length = 3;
		}
		else if (cp.Value() > MaxLegalUnicode)
		{
			encoded_length = ReplacementCharacterStringLength;
			cp = ReplacementCodePoint;
		}
		else
		{
			encoded_length = 4;
		}

		return encoded_length;
	}

	bool UTF8CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		CodePoint rcodePoint(codePoint.Value());

		uint8_t encoded_length = GetEncodedLength(rcodePoint);

		if(available == 0 || space == nullptr || available < encoded_length)
		{
			return false;
		}

		switch (encoded_length)
		{
		case 0:
			*space++ = static_cast<char8_t>(rcodePoint.UChar());
			--available;
			break;
		case 1:
			*space++ = static_cast<char8_t>(rcodePoint.UChar());
			--available;
			break;

		case 2:
			*space++ = (char8_t)(rcodePoint.UChar() >>   6)         | 0xC0;
			*space++ = (char8_t)(rcodePoint.UChar()         & 0x3F) | 0x80;
			available -= 2;
			break;

		case 3:
			*space++ = (char8_t)(rcodePoint.UChar()  >> 12)         | 0xE0;
			*space++ = (char8_t)((rcodePoint.UChar() >>  6) & 0x3F) | 0x80;
			*space++ = (char8_t)(rcodePoint.UChar()         & 0x3F) | 0x80;
			available -= 3;
			break;

		case 4:
			*space++ = (char8_t)(rcodePoint.UChar()  >> 18)         | 0xF0;
			*space++ = (char8_t)((rcodePoint.UChar() >> 12) & 0x3F) | 0x80;
			*space++ = (char8_t)((rcodePoint.UChar() >>  6) & 0x3F) | 0x80;
			*space++ = (char8_t)(rcodePoint.UChar()         & 0x3F) | 0x80;
			available -= 4;
			break;

		default:
			break;

		}

		return true;
	}

	CodePoint UTF8CodePage::MultiByteDecode(char8_t leadByte, const char8_t*& chars, size_t& available) const
	{
		uint32_t cp = ReplacementCodePoint;// Replacement character for invalid input

		if (chars != nullptr && available != 0)
		{
			char8_t c = leadByte;

			// Multi-byte sequence
			uint8_t src_index = 1;

			// Length of sequence is determined by first byte
			uint8_t decoded_length = codepoint_decoded_length[c];
			size_t src_size = 6;
			if (decoded_length < 1 || decoded_length > 6 || available < decoded_length)
			{
				// Not a multi-byte sequence starter
				--available;//Consume the invalid lead byte
				return CodePoint(cp);
			}
			else if (decoded_length > 4)
			{
				--available;//Consume the lead byte
				// Always an overlong sequence
				// All bytes in the sequence must be processed

				for (src_index = 1; src_index < decoded_length; ++src_index)
				{
					c = *chars++;
					--available;

					// Check if next byte is valid
					if (src_size == 0 ||               /* Not enough data */
						(c < 0x80 || c > 0xBF))  /* Not a continuation byte */
					{
						return CodePoint(cp);
					}
					--src_size;
				}
			}
			else
			{
				--available;//Consume the lead byte
				// Use mask to strip value from first byte
				cp = (char32_t)(c & SequenceMask[decoded_length]);

				// All bytes in the sequence must be processed
				for (src_index = 1; src_index < decoded_length; ++src_index)
				{
					c = *chars++;
					--available;

					// Check if next byte is valid

					if (src_size == 0 ||         // Not enough data
						(c < 0x80 || c > 0xBF))  // Not a continuation byte
					{
						cp = ReplacementCodePoint;
						return CodePoint(cp);
					}

					// Add value of continuation byte to codepoint
					cp = (cp << 6) | (c & 0x3F);
					--src_size;
				}
			}

			// Check for overlong sequences and surrogate pairs

			if (cp < SequenceMinimum[decoded_length] || cp > MaxLegalUnicode || (cp >= SurrogateHighStart && cp <= SurrogateLowEnd))
			{
				cp = ReplacementCodePoint;
			}
		}
		return CodePoint(cp);
	}

	CodePoint UTF8CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		uint32_t cp = ReplacementCodePoint;// Replacement character for invalid input

		if (chars != nullptr && available != 0)
		{
			char8_t c = *chars++;

			if (c <= 0x7F)
			{
				// Basic Latin
				--available;
				cp = static_cast<uint32_t>(c);
				return CodePoint(cp);
			}
			else
			{
				return MultiByteDecode(c, chars, available);
			}
		}
		return CodePoint(cp);
	}

	std::string ToUtf8(const std::u32string& text)
	{
		static const UTF8CodePage codePage;

		std::string utf8;
		utf8.reserve(text.size());

		for(char32_t ch : text)
		{
			CodePoint codePoint(static_cast<uint32_t>(ch));
			char8_t space[4];
			char8_t* out = space;
			size_t available(sizeof(space));

			if(codePage.Encode(codePoint, out, available))
			{
				const size_t consumed(sizeof(space) - available);
				utf8.append(reinterpret_cast<const char*>(space), consumed);
			}
		}

		return utf8;
	}

	std::u32string FromUtf8(const std::string& bytes)
	{
		static const UTF8CodePage codePage;

		std::u32string result;
		result.reserve(bytes.size());

		const char8_t* chars(reinterpret_cast<const char8_t*>(bytes.data()));
		const char8_t* end(chars + bytes.size());

		while(chars < end)
		{
			const char8_t* start(chars);
			size_t available(static_cast<size_t>(end - chars));

			const uint8_t decodedLength(codepoint_decoded_length[static_cast<uint8_t>(*chars)]);
			if(decodedLength > 0 && decodedLength < 7 && decodedLength > available)
			{
				result.push_back(static_cast<char32_t>(ReplacementCodePoint));
				++chars;
				continue;
			}

			CodePoint cp = codePage.Decode(chars, available);
			result.push_back(cp.UChar());

			if(chars <= start)
			{
				++chars;
			}
		}

		return result;
	}

}//qor
