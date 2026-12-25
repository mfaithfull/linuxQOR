// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/gb2312.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "gb2312.h"
#include "tables/gb2312.h"

namespace
{
	const std::string aliases[] = {"csGB2312"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;

	// GB2312 (MIB 2025) is the registry twin of GB_2312-80 (MIB 57): both
	// share the committed tables/gb2312.h (the derived CP936 subset, lead
	// 0xA1-0xF7 / trail 0xA1-0xFE) and the same framing; only the registration
	// differs. The IANA registry ties them (MIB 2025's note "See GB 2312-80";
	// WHATWG labels GBK with gb2312/gb_2312-80). The table is injective
	// (7478 distinct code points, no duplicates, no U+FFFD), so emplace never
	// keeps a second byte sequence for a code point and the round-trip is
	// byte-exact.
	const std::map<uint32_t, uint16_t> codePointToGb2312 = []{
		std::map<uint32_t, uint16_t> map;
		for(uint32_t leadIdx = 0; leadIdx < qor::tables::gb2312LeadCount; ++leadIdx)
		{
			for(uint32_t trailIdx = 0; trailIdx < qor::tables::gb2312TrailCount; ++trailIdx)
			{
				const uint32_t cp = qor::tables::gb2312TwoByteToCodePoint[leadIdx * qor::tables::gb2312TrailCount + trailIdx];
				if(cp == 0)
				{
					continue;
				}
				const uint32_t code = ((qor::tables::gb2312LeadFirst + leadIdx) << 8) | (qor::tables::gb2312TrailFirst + trailIdx);
				map.emplace(cp, static_cast<uint16_t>(code));
			}
		}
		return map;
	}();
}

namespace qor
{
	GB2312CodePage::GB2312CodePage() : CodePage("GB2312", "GB2312", aliases, 1){ }

	GB2312CodePage::~GB2312CodePage() = default;

	bool GB2312CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		if(space == nullptr || available == 0)
		{
			return false;
		}

		const uint32_t cp = codePoint.Value();

		// Single-byte ASCII identity: 0x01-0x7F. Byte 0x00 (U+0000) is not
		// encoded (it collides with the zero unmapped marker); the GBK euro
		// sign U+20AC is not part of GB2312-80 and is not encoded.
		if(cp >= 0x01 && cp <= 0x7F)
		{
			*space++ = static_cast<char8_t>(cp);
			--available;
			return true;
		}

		auto it = codePointToGb2312.find(cp);
		if(it == codePointToGb2312.end())
		{
			return false;
		}

		if(available < 2)
		{
			return false;
		}

		const uint16_t code = it->second;
		*space++ = static_cast<char8_t>(code >> 8);
		*space++ = static_cast<char8_t>(code & 0xFF);
		available -= 2;
		return true;
	}

	CodePoint GB2312CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(ReplacementCodePoint);
		}

		const uint8_t lead = static_cast<uint8_t>(*chars);

		// Single-byte range: 0x01-0x7F, the structural ASCII identity (GB2312
		// is ASCII-compatible; the generator emits the identity). Byte 0x00
		// would map to U+0000, but U+0000 collides with the zero unmapped
		// marker, so it is excluded and returns the sentinel.
		if(lead < 0x80)
		{
			const uint32_t cp = qor::tables::gb2312ByteToCodePoint[lead];
			chars++;
			--available;
			if(cp == 0)
			{
				return CodePoint(ReplacementCodePoint);
			}
			return CodePoint(cp);
		}

		uint32_t leadIdx;
		if(lead >= qor::tables::gb2312LeadFirst && lead < qor::tables::gb2312LeadFirst + qor::tables::gb2312LeadCount)
		{
			leadIdx = lead - qor::tables::gb2312LeadFirst;
		}
		else
		{
			// 0x80-0xA0 and 0xF8-0xFF: invalid lead. Byte 0x80 is the GBK
			// euro-sign extension (U+20AC), absent from GB2312-80, so it is an
			// invalid lead here.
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
		if(trail >= qor::tables::gb2312TrailFirst && trail < qor::tables::gb2312TrailFirst + qor::tables::gb2312TrailCount)
		{
			trailIdx = trail - qor::tables::gb2312TrailFirst;
		}
		else
		{
			// Trail outside the GB2312 trail range (0x00-0x7E, 0x80-0xA0,
			// 0xFF): resynchronise at the trail byte.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		const uint32_t cp = qor::tables::gb2312TwoByteToCodePoint[leadIdx * qor::tables::gb2312TrailCount + trailIdx];
		if(cp == 0)
		{
			// Unmapped position inside the lead/trail grid (the 700 holes the
			// CP936 region leaves, e.g. the tail of row 0xA9 and the 5 unused
			// positions of row 0xD7): resynchronise at the trail byte.
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		chars += 2;
		available -= 2;
		return CodePoint(cp);
	}
}//qor