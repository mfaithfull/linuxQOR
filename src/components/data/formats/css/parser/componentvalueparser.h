// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/componentvalueparser.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_COMPONENTVALUEPARSER
#define QOR_PP_H_DATA_CSS_PARSER_COMPONENTVALUEPARSER

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "src/components/data/formats/css/model/componentvalue.h"
#include "src/components/data/formats/css/parser/tokens.h"
#include "src/components/data/formats/css/parser/tokenvalue.h"

namespace qor { namespace data { namespace parser { namespace css {

    //Recursive descent over the token vector + arena pair the tokenizer
    //produces, implementing CSS Syntax 5.3.10 consume a component value (D140)
    //as the hand-written SelectorParser precedent (D136), not a qor_parser
    //grammar state set. Syntax errors throw qor::Serious (caller error, not
    //D125 drop-rule recovery).
    class ComponentValueParser
    {
    public:

        ComponentValueParser(const std::vector<cssTokenValue>& tokens, const std::u32string& arena)
            : m_arena(arena)
        {
            m_tokens.reserve(tokens.size());
            for(const cssTokenValue& token : tokens)
            {
                if(token.m_kind != static_cast<uint32_t>(cssToken::comment))
                {
                    m_tokens.push_back(token);
                }
            }
        }

        std::vector<model::css::ComponentValue> Parse();

    private:

        using ComponentValue = model::css::ComponentValue;
        using ComponentValueKind = model::css::ComponentValueKind;
        using ComponentValueBlockKind = model::css::ComponentValueBlockKind;

        uint32_t Kind() const;
        std::u32string Text(size_t index) const;
        bool AtEnd() const;

        ComponentValue ParseComponentValue();
        std::vector<ComponentValue> ParseChildren(uint32_t closeKind);

        //CSS number grammar at pos; advances pos past the consumed number.
        static double ParseCssNumber(const std::u32string& text, size_t& pos);

        [[noreturn]] void Fail(const char* message) const;

        std::vector<cssTokenValue> m_tokens;
        const std::u32string& m_arena;
        size_t m_pos = 0;
    };

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_COMPONENTVALUEPARSER
