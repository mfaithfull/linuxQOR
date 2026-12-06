// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/selectorparser.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_SELECTORPARSER
#define QOR_PP_H_DATA_CSS_PARSER_SELECTORPARSER

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "src/components/data/pipeline/sinks/parsersink/parsersink.h"
#include "src/components/data/formats/css/model/selector.h"
#include "src/components/data/formats/css/parser/tokenizerfilter.h"
#include "src/components/data/formats/css/parser/tokenvalue.h"

namespace qor { namespace data { namespace parser { namespace css {

    //Collects the tokenizer's cssTokenValue stream into a vector: the D136
    //selector parser is a hand-written recursive descent over the finished
    //token vector (D124 precedent), not a qor_parser grammar state set.
    class TokenCollectorSink : public qor::pipeline::components::BaseParserSink
    {
    public:

        TokenCollectorSink(CssTokenizerFilter& filter) : BaseParserSink()
        {
            SetBuffer(filter);
            ref_of<CssTokenContext>::type context = new_ref<CssTokenContext>(&filter, &filter.Arena());
            m_sourceContext = context;
            m_context = context;
        }

        virtual ~TokenCollectorSink() = default;

        const std::vector<cssTokenValue>& Tokens() const
        {
            return m_tokens;
        }

        //Drain the tokens the EOS flush wrote after the last Push.
        void Drain()
        {
            while(Parse() > 0){ };
        }

    protected:

        virtual size_t Parse() override
        {
            qor_pp_ofcontext;
            size_t consumed = 0;
            cssTokenValue* item = nullptr;
            while(m_context->GetItem(item))
            {
                m_tokens.push_back(*item);
                m_context->ConsumeItem();
                ++consumed;
            }
            return consumed;
        }

    private:

        CssTokenContext* m_context;
        std::vector<cssTokenValue> m_tokens;
    };

    //Recursive descent over the token vector + arena pair the tokenizer
    //produces, covering the D136 subset completed per D144 (:where,
    //:matches, :has with relative selector lists, :nth-* of S, the named
    //pseudo-class acceptance set). Syntax errors throw qor::Serious
    //(caller error, not D125 drop-rule recovery).
    class SelectorParser
    {
    public:

        SelectorParser(const std::vector<cssTokenValue>& tokens, const std::u32string& arena)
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

        model::css::SelectorList Parse();

    private:

        using SelectorList = model::css::SelectorList;
        using ComplexSelector = model::css::ComplexSelector;
        using CompoundSelector = model::css::CompoundSelector;
        using SimpleSelector = model::css::SimpleSelector;
        using SimpleSelectorKind = model::css::SimpleSelectorKind;
        using AttributeMatch = model::css::AttributeMatch;
        using SelectorCombinator = model::css::SelectorCombinator;
        using Nth = model::css::Nth;

        const cssTokenValue* Peek(size_t ahead = 0) const;
        uint32_t Kind(size_t ahead = 0) const;
        bool IsDelim(char32_t ch, size_t ahead = 0) const;
        std::u32string Text(size_t index) const;
        size_t SkipWhitespace();
        bool AtEnd() const;

        SelectorList ParseSelectorList();
        SelectorList ParseRelativeSelectorList();
        ComplexSelector ParseComplexSelector();
        ComplexSelector ParseComplexSelector(bool allowLeading);
        CompoundSelector ParseCompound();
        SimpleSelector ParseSimpleSelector();
        SimpleSelector ParseAttribute();
        SimpleSelector ParsePseudo();
        Nth ParseNth();
        int32_t ParseNthB();

        static bool IsNamedPseudoClass(const std::u32string& lower);

        static std::u32string ToLower(const std::u32string& text);
        static int32_t ParseSignedInteger(const std::u32string& text);
        static int32_t ParseANumber(const std::u32string& dimensionText);

        [[noreturn]] void Fail(const char* message) const;

        std::vector<cssTokenValue> m_tokens;
        const std::u32string& m_arena;
        size_t m_pos = 0;
    };

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_SELECTORPARSER
