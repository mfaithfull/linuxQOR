// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_TEST_TEXT_CODEC_CODEPAGE_HARNESS
#define QOR_PP_H_TEST_TEXT_CODEC_CODEPAGE_HARNESS

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <string>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepageregistry.h"

namespace qor
{
    namespace test
    {
        namespace codepage_harness
        {
            // Scratch buffer sized for the widest exemplar output (UTF-7 shifted
            // sequence: '+' + 6 base64 units + '-').
            constexpr size_t ScratchUnits = 16;

            template< typename C, Mib M >
            bool EncodeCodePoint(const CodePage< C, M >& page, uint32_t codePoint, std::vector< C >& units)
            {
                C buffer[ScratchUnits] = {};
                C* space = buffer;
                size_t available = ScratchUnits;
                const bool ok = page.Encode(CodePoint(codePoint), space, available);
                units.assign(buffer, buffer + (ScratchUnits - available));
                return ok;
            }

            template< typename C, Mib M >
            CodePoint DecodeUnits(const CodePage< C, M >& page, const std::vector< C >& units, size_t& consumed)
            {
                const C* chars = units.data();
                size_t available = units.size();
                const CodePoint cp = page.Decode(chars, available);
                consumed = units.size() - available;
                return cp;
            }

            // Every lookup of a registered page must resolve to the same instance:
            // by Mib, by name, by MIME name, and by every alias.
            template< typename C >
            bool RegistryResolves(Mib mib, const std::string& name, const std::string& mime, const std::vector< std::string >& aliases)
            {
                CodePageRegistry* registry = TheCodePageRegistry();

                AbstractCharacterCodec< C >* byMib = registry->GetCodePage(mib);
                if(byMib == nullptr)
                {
                    return false;
                }

                AbstractCharacterCodec< C >* byName = registry->GetCodePageByName(name);
                if(byName != byMib)
                {
                    return false;
                }

                AbstractCharacterCodec< C >* byMime = registry->GetCodePageByMIME(mime);
                if(byMime != byMib)
                {
                    return false;
                }

                for(const std::string& alias : aliases)
                {
                    AbstractCharacterCodec< C >* byAlias = registry->GetCodePageByAlias(alias);
                    if(byAlias != byMib)
                    {
                        return false;
                    }
                }

                return true;
            }
        }
    }
}//qor

#endif//QOR_PP_H_TEST_TEXT_CODEC_CODEPAGE_HARNESS