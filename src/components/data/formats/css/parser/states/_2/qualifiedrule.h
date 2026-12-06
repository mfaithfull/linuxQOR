// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_2/qualifiedrule.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_STATES_QUALIFIEDRULE
#define QOR_PP_H_DATA_CSS_PARSER_STATES_QUALIFIEDRULE

#include <string>
#include <vector>

#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/sequence.h"
#include "../../tokenvalue.h"
#include "../../tokens.h"
#include "../tokenmatch.h"

namespace qor { namespace data { namespace parser { namespace css {

    //Consumes qualified-rule prelude tokens up to a top-level brace_open,
    //leaving the brace_open unconsumed. A top-level semicolon or brace_close
    //before the brace_open fails the rule.
    class preludeRun final : public ParserState
    {
    public:

        preludeRun(Parser* parser);
        virtual ~preludeRun() noexcept = default;

        virtual void Reset() override;
        virtual void Emit() override;

        const std::u32string& SelectorText() const;

    private:

        static bool IsWhitespaceCodePoint(char32_t codePoint);
        static void TrimText(std::u32string& text);

        void FinalizePrelude(CssTokenContext* context);

        std::vector<cssTokenValue> m_tokens;
        std::u32string m_selectorText;
        size_t m_nesting{0};
    };

    //qualified-rule = prelude '{' mixed declarations + nested rules '}' (D142)
    class qualifiedrule final : public Sequence
    {
    public:

        qualifiedrule(Parser* parser);
        virtual ~qualifiedrule() noexcept;

        virtual void Reset() override;
        virtual void Prepare() override;
        virtual void Emit() override;
        virtual void Fail() override;

    private:

        qualifiedrule(Parser* parser, ref_of<preludeRun>::type prelude, ref_of<TokenIs>::type braceOpen,
            ref_of<ParserState>::type rulesLoop, ref_of<trailingCommentRun>::type trailingComment,
            ref_of<TokenIs>::type braceClose);

        Parser* m_parser;
        ref_of<preludeRun>::type m_prelude;
        ref_of<TokenIs>::type m_braceOpen;
        ref_of<ParserState>::type m_rulesLoop;
        ref_of<trailingCommentRun>::type m_trailingComment;
        ref_of<TokenIs>::type m_braceClose;
        ref_of<Node>::type m_node;
    };

}}}}//qor::data::parser::css

namespace qor{
    qor_pp_declare_source_of(data::parser::css::preludeRun, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::preludeRun>::type, memory::FastSource)
    qor_pp_declare_source_of(data::parser::css::qualifiedrule, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::qualifiedrule>::type, memory::FastSource)
}

#endif//QOR_PP_H_DATA_CSS_PARSER_STATES_QUALIFIEDRULE
