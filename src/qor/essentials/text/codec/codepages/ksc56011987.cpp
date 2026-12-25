// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/ksc56011987.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "ksc56011987.h"
#include "tables/euckr.h"

namespace
{
	const std::string aliases[] = {"iso-ir-149", "KS_C_5601-1989", "KSC_5601", "korean", "csKSC56011987"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;

	// KS_C_5601-1987 (MIB 36) is the registry twin of EUC-KR (MIB 38): the
	// committed tables/euckr.h table and the coordinate + 0x8080 framing are
	// reused unchanged; only the registration differs. The table is injective,
	// so emplace never keeps a second byte sequence for a code point.
	const std::map<uint32_t, uint16_t> codePointToEuc = []{
		std::map<uint32_t, uint16_t> map;
		for(uint32_t i = 0; i < qor::tables::euckrKsCoordinateCount; ++i)
		{
			const uint32_t cp = qor::tables::euckrKsToCodePoint[i];
			if(cp == 0)
			{
				continue;
			}
			map.emplace(cp, static_cast<uint16_t>((qor::tables::euckrKsCoordinateMin + i) + 0x8080));
		}
		return map;
	}();
}

namespace qor
{
	KSC56011987CodePage::KSC56011987CodePage() : CodePage("KS_C_5601-1987", "KS_C_5601-1987", aliases, 5){ }

	KSC56011987CodePage::~KSC56011987CodePage() = default;

	bool KSC56011987CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		if(space == nullptr || available == 0)
		{
			return false;
		}

		const uint32_t cp = codePoint.Value();

		if(cp < 0x80)
		{
			*space++ = static_cast<char8_t>(cp);
			--available;
			return true;
		}

		auto it = codePointToEuc.find(cp);
		if(it == codePointToEuc.end())
		{
			return false;
		}

		if(available < 2)
		{
			return false;
		}

		const uint16_t euc = it->second;
		*space++ = static_cast<char8_t>(euc >> 8);
		*space++ = static_cast<char8_t>(euc & 0xFF);
		available -= 2;
		return true;
	}

	CodePoint KSC56011987CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(ReplacementCodePoint);
		}

		const uint8_t lead = static_cast<uint8_t>(*chars);

		if(lead < 0x80)
		{
			const CodePoint cp(lead);
			chars++;
			--available;
			return cp;
		}

		if(lead > 0xFE || available < 2)
		{
			chars++;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		const uint8_t trail = static_cast<uint8_t>(chars[1]);

		if(trail >= 0x80)
		{
			const uint32_t ks = (((static_cast<uint32_t>(lead) - 0x80) << 8) | (static_cast<uint32_t>(trail) - 0x80));

			if(ks >= qor::tables::euckrKsCoordinateMin && ks < qor::tables::euckrKsCoordinateMin + qor::tables::euckrKsCoordinateCount)
			{
				const uint32_t cp = qor::tables::euckrKsToCodePoint[ks - qor::tables::euckrKsCoordinateMin];
				if(cp != 0)
				{
					chars += 2;
					available -= 2;
					return CodePoint(cp);
				}
			}
		}

		// Unmapped or ill-formed sequence: resynchronise at the trail byte.
		chars++;
		--available;
		return CodePoint(ReplacementCodePoint);
	}
}//qor