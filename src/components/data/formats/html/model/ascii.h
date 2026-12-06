// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/ascii.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_ASCII
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_ASCII

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>
#include <vector>

namespace qor { namespace data { namespace html {

    //Shared ASCII helpers for the DOM string comparisons and token scans.
    namespace detail {

        inline bool isAsciiSpace(char32_t c)
        {
            return c == U' ' || c == U'\t' || c == U'\n' || c == U'\r' || c == U'\f';
        }

        inline char32_t asciiLower(char32_t c)
        {
            return (c >= U'A' && c <= U'Z') ? c + (U'a' - U'A') : c;
        }

        inline std::u32string lowerAscii(const std::u32string& text)
        {
            std::u32string result = text;
            for(char32_t& c : result)
            {
                c = asciiLower(c);
            }
            return result;
        }

        inline bool asciiEquals(const std::u32string& left, const std::u32string& right)
        {
            if(left.size() != right.size()) return false;
            for(std::size_t i = 0; i < left.size(); ++i)
            {
                if(asciiLower(left[i]) != asciiLower(right[i])) return false;
            }
            return true;
        }

        inline std::vector<std::u32string> splitAsciiTokens(const std::u32string& text)
        {
            std::vector<std::u32string> tokens;
            std::size_t pos = 0;
            while(pos < text.size())
            {
                while(pos < text.size() && isAsciiSpace(text[pos])) ++pos;
                const std::size_t start = pos;
                while(pos < text.size() && !isAsciiSpace(text[pos])) ++pos;
                if(pos > start) tokens.push_back(text.substr(start, pos - start));
            }
            return tokens;
        }

        inline bool containsAsciiToken(const std::u32string& text, const std::u32string& token)
        {
            std::size_t pos = 0;
            while(pos < text.size())
            {
                while(pos < text.size() && isAsciiSpace(text[pos])) ++pos;
                const std::size_t start = pos;
                while(pos < text.size() && !isAsciiSpace(text[pos])) ++pos;
                if(pos > start && text.compare(start, pos - start, token) == 0) return true;
            }
            return false;
        }

    }

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_ASCII