// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/uriescape.md

#include "src/configuration/configuration.h"

#include <cctype>

#include "uriescape.h"

namespace qor { namespace components { namespace protocols {

    namespace {

        constexpr std::string_view UnreservedChars = "-._~";
        constexpr std::string_view GenDelims = ":/?#[]@";
        constexpr std::string_view SubDelims = "!$&'()*+,;=";

        constexpr std::string_view UserInfoExtras = ":!$&'()*+,;=";
        constexpr std::string_view HostExtras = "!$&'()*+,;=";
        constexpr std::string_view PathExtras = ":@/!$&'()*+,;=";
        constexpr std::string_view QueryExtras = ":@/?!$&'()*+,;=";
        constexpr std::string_view FragmentExtras = ":@/?!$&'()*+,;=";

        bool IsUnreserved(unsigned char c)
        {
            return std::isalnum(c) != 0 || UnreservedChars.find(static_cast<char>(c)) != std::string_view::npos;
        }

        std::string_view ExtrasFor(URIComponentRole role)
        {
            switch(role)
            {
            case URIComponentRole::UserInfo:    return UserInfoExtras;
            case URIComponentRole::Host:        return HostExtras;
            case URIComponentRole::Path:        return PathExtras;
            case URIComponentRole::Query:       return QueryExtras;
            case URIComponentRole::Fragment:    return FragmentExtras;
            }
            return "";
        }

        bool IsAllowed(unsigned char c, std::string_view extras)
        {
            return IsUnreserved(c) || extras.find(static_cast<char>(c)) != std::string_view::npos;
        }

        int HexValue(char c)
        {
            if(c >= '0' && c <= '9') return c - '0';
            if(c >= 'a' && c <= 'f') return c - 'a' + 10;
            if(c >= 'A' && c <= 'F') return c - 'A' + 10;
            return -1;
        }

        std::string EscapeWithExtras(std::string_view text, URIFormat format, std::string_view extras)
        {
            if(format == URIFormat::Unescaped)
            {
                return std::string(text);
            }
            bool keepExisting = format == URIFormat::SafeUnescaped;
            std::string result;
            result.reserve(text.size());
            for(std::size_t index = 0; index < text.size(); ++index)
            {
                unsigned char c = static_cast<unsigned char>(text[index]);
                if(c == '%' && keepExisting && URIEscaper::IsHexEncoding(text, index))
                {
                    result += text.substr(index, 3);
                    index += 2;
                    continue;
                }
                if(IsAllowed(c, extras))
                {
                    result += static_cast<char>(c);
                }
                else
                {
                    result += URIEscaper::HexEscape(static_cast<char>(c));
                }
            }
            return result;
        }

    }//anonymous namespace

    std::string URIEscaper::Escape(std::string_view text, URIFormat format)
    {
        return EscapeWithExtras(text, format, "");
    }

    std::string URIEscaper::EscapeComponent(std::string_view text, URIFormat format, URIComponentRole role)
    {
        return EscapeWithExtras(text, format, ExtrasFor(role));
    }

    std::string URIEscaper::Unescape(std::string_view text)
    {
        std::string result;
        result.reserve(text.size());
        for(std::size_t index = 0; index < text.size(); ++index)
        {
            char unescaped = 0;
            if(HexUnescape(text, index, unescaped))
            {
                result += unescaped;
                index += 2;
            }
            else
            {
                result += text[index];
            }
        }
        return result;
    }

    bool URIEscaper::IsHexEncoding(std::string_view text, std::size_t index)
    {
        return index + 2 < text.size() && text[index] == '%' &&
               HexValue(text[index + 1]) >= 0 && HexValue(text[index + 2]) >= 0;
    }

    std::string URIEscaper::HexEscape(char c)
    {
        static constexpr char digits[] = "0123456789ABCDEF";
        unsigned char v = static_cast<unsigned char>(c);
        std::string result;
        result += '%';
        result += digits[v >> 4];
        result += digits[v & 0x0F];
        return result;
    }

    bool URIEscaper::HexUnescape(std::string_view text, std::size_t index, char& unescaped)
    {
        if(!IsHexEncoding(text, index))
        {
            return false;
        }
        unescaped = static_cast<char>((HexValue(text[index + 1]) << 4) | HexValue(text[index + 2]));
        return true;
    }

    bool URIEscaper::IsReserved(char c)
    {
        return GenDelims.find(c) != std::string_view::npos || SubDelims.find(c) != std::string_view::npos;
    }

}}}//qor::components::protocols