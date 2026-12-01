// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/text/utf8.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_TEXT_UTF8
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_TEXT_UTF8

#include "src/configuration/configuration.h"

#include <cstdint>
#include <string>

namespace qor { namespace data { namespace sgml {

    inline std::u32string DecodeUtf8(const std::string& bytes)
    {
        std::u32string out;
        out.reserve(bytes.size());
        std::size_t i = 0;
        while(i < bytes.size())
        {
            const unsigned char b0 = static_cast<unsigned char>(bytes[i]);
            std::uint32_t code = 0;
            std::size_t extra = 0;
            if(b0 < 0x80u) { code = b0; }
            else if((b0 & 0xE0u) == 0xC0u) { code = b0 & 0x1Fu; extra = 1; }
            else if((b0 & 0xF0u) == 0xE0u) { code = b0 & 0x0Fu; extra = 2; }
            else if((b0 & 0xF8u) == 0xF0u) { code = b0 & 0x07u; extra = 3; }
            else { ++i; continue; }
            if(extra > 0 && i + extra >= bytes.size()) break;
            bool ok = true;
            for(std::size_t k = 1; k <= extra; ++k)
            {
                const unsigned char bk = static_cast<unsigned char>(bytes[i + k]);
                if((bk & 0xC0u) != 0x80u) { ok = false; break; }
                code = (code << 6) | (bk & 0x3Fu);
            }
            if(!ok) { ++i; continue; }
            out.push_back(static_cast<char32_t>(code));
            i += extra + 1;
        }
        return out;
    }

    inline void AppendUtf8(std::string& out, char32_t ch)
    {
        std::uint32_t code = static_cast<std::uint32_t>(ch);
        if(code >= 0xD800 && code <= 0xDFFF) code = 0xFFFD;
        if(code < 0x80)
        {
            out.push_back(static_cast<char>(code));
        }
        else if(code < 0x800)
        {
            out.push_back(static_cast<char>(0xC0u | ((code >> 6) & 0x1Fu)));
            out.push_back(static_cast<char>(0x80u | (code & 0x3Fu)));
        }
        else if(code < 0x10000)
        {
            out.push_back(static_cast<char>(0xE0u | ((code >> 12) & 0x0Fu)));
            out.push_back(static_cast<char>(0x80u | ((code >> 6) & 0x3Fu)));
            out.push_back(static_cast<char>(0x80u | (code & 0x3Fu)));
        }
        else
        {
            out.push_back(static_cast<char>(0xF0u | ((code >> 18) & 0x07u)));
            out.push_back(static_cast<char>(0x80u | ((code >> 12) & 0x3Fu)));
            out.push_back(static_cast<char>(0x80u | ((code >> 6) & 0x3Fu)));
            out.push_back(static_cast<char>(0x80u | (code & 0x3Fu)));
        }
    }

    inline std::string Utf8FromU32(const std::u32string& text)
    {
        std::string out;
        for(const char32_t ch : text) AppendUtf8(out, ch);
        return out;
    }

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_TEXT_UTF8
