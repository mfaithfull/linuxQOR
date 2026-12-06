// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/componentvalueparser.md

#include "src/configuration/configuration.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "src/qor/flyers/error/error.h"
#include "tokens.h"
#include "componentvalueparser.h"

namespace qor { namespace data { namespace parser { namespace css {

    //namespace-scope aliases so the return types of the out-of-class member
    //definitions resolve (the class-scope using aliases are not visible there).
    using ComponentValue = model::css::ComponentValue;
    using ComponentValueKind = model::css::ComponentValueKind;
    using ComponentValueBlockKind = model::css::ComponentValueBlockKind;

    uint32_t ComponentValueParser::Kind() const
    {
        return m_pos < m_tokens.size() ? m_tokens[m_pos].m_kind : 0u;
    }

    std::u32string ComponentValueParser::Text(size_t index) const
    {
        const cssTokenValue& token = m_tokens[index];
        return m_arena.substr(token.m_textOffset, token.m_textLength);
    }

    bool ComponentValueParser::AtEnd() const
    {
        return m_pos >= m_tokens.size();
    }

    void ComponentValueParser::Fail(const char* message) const
    {
        throw qor::Serious(std::string("css component value: ") + message);
    }

    //CSS number grammar (section 4.3.10): [+-]? digits [. digits]? [eE [+-]? digits]?
    //The tokenizer only emits well-formed number text, so a missing digit run
    //here is a bug in the caller's split, not recoverable input.
    double ComponentValueParser::ParseCssNumber(const std::u32string& text, size_t& pos)
    {
        size_t start = pos;
        int sign = 1;
        if(pos < text.size() && (text[pos] == U'+' || text[pos] == U'-'))
        {
            sign = text[pos] == U'-' ? -1 : 1;
            ++pos;
        }

        double value = 0.0;
        size_t digitsStart = pos;
        while(pos < text.size() && text[pos] >= U'0' && text[pos] <= U'9')
        {
            value = value * 10.0 + static_cast<double>(text[pos] - U'0');
            ++pos;
        }
        if(pos == digitsStart)
        {
            pos = start;
            throw qor::Serious("css component value: expected a number");
        }

        if(pos + 1 < text.size() && text[pos] == U'.'
            && text[pos + 1] >= U'0' && text[pos + 1] <= U'9')
        {
            ++pos;
            double scale = 0.1;
            while(pos < text.size() && text[pos] >= U'0' && text[pos] <= U'9')
            {
                value += static_cast<double>(text[pos] - U'0') * scale;
                scale *= 0.1;
                ++pos;
            }
        }

        if(pos < text.size() && (text[pos] == U'e' || text[pos] == U'E'))
        {
            size_t exponentStart = pos;
            ++pos;
            int exponentSign = 1;
            if(pos < text.size() && (text[pos] == U'+' || text[pos] == U'-'))
            {
                exponentSign = text[pos] == U'-' ? -1 : 1;
                ++pos;
            }
            size_t exponentDigits = pos;
            int exponent = 0;
            while(pos < text.size() && text[pos] >= U'0' && text[pos] <= U'9')
            {
                //Saturate after a few digits: beyond ~1e9 the accumulated int
                //would overflow (UB) and the double result is clamped anyway.
                if(exponent < 100000)
                {
                    exponent = exponent * 10 + static_cast<int>(text[pos] - U'0');
                }
                ++pos;
            }
            if(pos == exponentDigits)
            {
                //not an exponent after all: the e/E is not part of the number.
                pos = exponentStart;
            }
            else
            {
                value = exponentSign > 0 ? value * std::pow(10.0, exponent) : value / std::pow(10.0, exponent);
            }
        }

        return sign * value;
    }

    std::vector<ComponentValue> ComponentValueParser::Parse()
    {
        std::vector<ComponentValue> values;
        while(!AtEnd())
        {
            values.push_back(ParseComponentValue());
        }
        return values;
    }

    std::vector<ComponentValue> ComponentValueParser::ParseChildren(uint32_t closeKind)
    {
        std::vector<ComponentValue> children;
        for(;;)
        {
            if(AtEnd())
            {
                Fail("unclosed component value");
            }
            uint32_t kind = Kind();
            if(kind == closeKind)
            {
                break;
            }
            if(kind == static_cast<uint32_t>(cssToken::paren_close)
                || kind == static_cast<uint32_t>(cssToken::bracket_close)
                || kind == static_cast<uint32_t>(cssToken::brace_close))
            {
                Fail("mismatched closing token");
            }
            children.push_back(ParseComponentValue());
        }
        return children;
    }

    ComponentValue ComponentValueParser::ParseComponentValue()
    {
        uint32_t kind = Kind();

        if(kind == static_cast<uint32_t>(cssToken::ident))
        {
            std::u32string text = Text(m_pos);
            ++m_pos;
            return ComponentValue(ComponentValueKind::Ident, std::move(text));
        }
        if(kind == static_cast<uint32_t>(cssToken::string))
        {
            std::u32string text = Text(m_pos);
            ++m_pos;
            return ComponentValue(ComponentValueKind::String, std::move(text));
        }
        if(kind == static_cast<uint32_t>(cssToken::number))
        {
            std::u32string text = Text(m_pos);
            ++m_pos;
            size_t pos = 0;
            double value = ParseCssNumber(text, pos);
            return ComponentValue(ComponentValueKind::Number, value, std::u32string());
        }
        if(kind == static_cast<uint32_t>(cssToken::percentage))
        {
            std::u32string text = Text(m_pos);
            ++m_pos;
            size_t pos = 0;
            double value = ParseCssNumber(text, pos);
            return ComponentValue(ComponentValueKind::Percentage, value, U"%");
        }
        if(kind == static_cast<uint32_t>(cssToken::dimension))
        {
            std::u32string text = Text(m_pos);
            ++m_pos;
            size_t pos = 0;
            double value = ParseCssNumber(text, pos);
            std::u32string unit = text.substr(pos);
            return ComponentValue(ComponentValueKind::Dimension, value, std::move(unit));
        }
        if(kind == static_cast<uint32_t>(cssToken::hash))
        {
            //the hash token span includes the leading '#' (D132).
            std::u32string text = Text(m_pos);
            ++m_pos;
            return ComponentValue(ComponentValueKind::Hash, std::move(text));
        }
        if(kind == static_cast<uint32_t>(cssToken::url))
        {
            //the url token span is the whole url(...) (D132).
            std::u32string text = Text(m_pos);
            ++m_pos;
            return ComponentValue(ComponentValueKind::Url, std::move(text));
        }
        if(kind == static_cast<uint32_t>(cssToken::whitespace))
        {
            std::u32string text = Text(m_pos);
            ++m_pos;
            return ComponentValue(ComponentValueKind::Whitespace, std::move(text));
        }
        if(kind == static_cast<uint32_t>(cssToken::delim)
            || kind == static_cast<uint32_t>(cssToken::comma)
            || kind == static_cast<uint32_t>(cssToken::colon))
        {
            std::u32string text = Text(m_pos);
            ++m_pos;
            return ComponentValue(ComponentValueKind::Delim, std::move(text));
        }
        if(kind == static_cast<uint32_t>(cssToken::function))
        {
            std::u32string name = Text(m_pos);
            name.pop_back(); //the function token span includes the '(' (D132)
            ++m_pos;
            std::vector<ComponentValue> children = ParseChildren(static_cast<uint32_t>(cssToken::paren_close));
            ++m_pos; //the matching ')'
            return ComponentValue(ComponentValueKind::Function, std::move(name), std::move(children));
        }
        if(kind == static_cast<uint32_t>(cssToken::paren_open))
        {
            ++m_pos;
            std::vector<ComponentValue> children = ParseChildren(static_cast<uint32_t>(cssToken::paren_close));
            ++m_pos;
            return ComponentValue(ComponentValueKind::SimpleBlock, ComponentValueBlockKind::Parenthesis, std::move(children));
        }
        if(kind == static_cast<uint32_t>(cssToken::bracket_open))
        {
            ++m_pos;
            std::vector<ComponentValue> children = ParseChildren(static_cast<uint32_t>(cssToken::bracket_close));
            ++m_pos;
            return ComponentValue(ComponentValueKind::SimpleBlock, ComponentValueBlockKind::SquareBracket, std::move(children));
        }
        if(kind == static_cast<uint32_t>(cssToken::brace_open))
        {
            ++m_pos;
            std::vector<ComponentValue> children = ParseChildren(static_cast<uint32_t>(cssToken::brace_close));
            ++m_pos;
            return ComponentValue(ComponentValueKind::SimpleBlock, ComponentValueBlockKind::CurlyBrace, std::move(children));
        }

        Fail("not a component value");
    }

}}}}//qor::data::parser::css
