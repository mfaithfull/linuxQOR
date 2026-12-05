// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/collections/domtokenlist.md

#include "src/configuration/configuration.h"

#include <vector>

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/html/collections/domtokenlist.h"
#include "src/components/data/formats/html/model/element.h"

namespace qor { namespace data { namespace html {

    namespace {

        bool isAsciiSpace(char32_t c)
        {
            return c == U' ' || c == U'\t' || c == U'\n' || c == U'\r' || c == U'\f';
        }

        std::vector<std::u32string> splitTokens(const std::u32string& text)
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

        void validateToken(const std::u32string& token)
        {
            if(token.empty()) throw Serious("html DOM: DOMTokenList token must not be empty");
            for(char32_t c : token)
            {
                if(isAsciiSpace(c)) throw Serious("html DOM: DOMTokenList token must not contain ASCII whitespace");
            }
        }

        std::u32string joinTokens(const std::vector<std::u32string>& tokens)
        {
            std::u32string result;
            for(std::size_t i = 0; i < tokens.size(); ++i)
            {
                if(i != 0) result.push_back(U' ');
                result += tokens[i];
            }
            return result;
        }

    }

    DOMTokenList::DOMTokenList()
        : d_element(nullptr)
    {
    }

    DOMTokenList::DOMTokenList(Element* element)
        : d_element(element)
    {
    }

    std::size_t DOMTokenList::length() const
    {
        if(d_element == nullptr) return 0;
        const auto value = d_element->getAttribute(U"class");
        if(!value.has_value()) return 0;
        return splitTokens(*value).size();
    }

    std::u32string DOMTokenList::item(std::size_t index) const
    {
        if(d_element == nullptr) return std::u32string{};
        const auto value = d_element->getAttribute(U"class");
        if(!value.has_value()) return std::u32string{};
        const std::vector<std::u32string> tokens = splitTokens(*value);
        if(index >= tokens.size()) return std::u32string{};
        return tokens[index];
    }

    bool DOMTokenList::contains(const std::u32string& token) const
    {
        validateToken(token);
        if(d_element == nullptr) return false;
        const auto value = d_element->getAttribute(U"class");
        if(!value.has_value()) return false;
        for(const std::u32string& candidate : splitTokens(*value))
        {
            if(candidate == token) return true;
        }
        return false;
    }

    void DOMTokenList::add(const std::u32string& token)
    {
        validateToken(token);
        if(d_element == nullptr) throw Serious("html DOM: DOMTokenList has no element");
        std::vector<std::u32string> tokens = splitTokens(d_element->getAttribute(U"class").value_or(std::u32string{}));
        for(const std::u32string& candidate : tokens)
        {
            if(candidate == token) return;
        }
        tokens.push_back(token);
        d_element->setAttribute(U"class", joinTokens(tokens));
    }

    void DOMTokenList::remove(const std::u32string& token)
    {
        validateToken(token);
        if(d_element == nullptr) throw Serious("html DOM: DOMTokenList has no element");
        std::vector<std::u32string> tokens = splitTokens(d_element->getAttribute(U"class").value_or(std::u32string{}));
        std::vector<std::u32string> kept;
        kept.reserve(tokens.size());
        for(const std::u32string& candidate : tokens)
        {
            if(candidate != token) kept.push_back(candidate);
        }
        d_element->setAttribute(U"class", joinTokens(kept));
    }

    bool DOMTokenList::toggle(const std::u32string& token)
    {
        validateToken(token);
        if(d_element == nullptr) throw Serious("html DOM: DOMTokenList has no element");
        const bool present = contains(token);
        if(present) remove(token);
        else add(token);
        return !present;
    }

    bool DOMTokenList::toggle(const std::u32string& token, bool force)
    {
        validateToken(token);
        if(d_element == nullptr) throw Serious("html DOM: DOMTokenList has no element");
        const bool present = contains(token);
        if(force)
        {
            if(!present) add(token);
            return true;
        }
        if(present) remove(token);
        return false;
    }

    bool DOMTokenList::replace(const std::u32string& oldToken, const std::u32string& newToken)
    {
        validateToken(oldToken);
        validateToken(newToken);
        if(d_element == nullptr) throw Serious("html DOM: DOMTokenList has no element");
        std::vector<std::u32string> tokens = splitTokens(d_element->getAttribute(U"class").value_or(std::u32string{}));
        bool replaced = false;
        for(std::size_t i = 0; i < tokens.size(); ++i)
        {
            if(tokens[i] == oldToken)
            {
                if(!replaced)
                {
                    tokens[i] = newToken;
                    replaced = true;
                }
                else
                {
                    tokens.erase(tokens.begin() + static_cast<std::ptrdiff_t>(i));
                    --i;
                }
            }
        }
        if(!replaced) return false;
        d_element->setAttribute(U"class", joinTokens(tokens));
        return true;
    }

}}} //qor::data::html
