// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_2/atrule.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_STATES_ATRULE
#define QOR_PP_H_DATA_CSS_PARSER_STATES_ATRULE

#include <string>
#include <vector>

#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/sequence.h"
#include "../../tokenvalue.h"
#include "../../tokens.h"
#include "../tokenmatch.h"

namespace qor { namespace data { namespace parser { namespace css {

    //Consumes at-rule prelude tokens up to a top-level brace_open or semicolon,
    //leaving the terminator unconsumed. A top-level brace_close or EOF fails.
    class atPreludeRun final : public ParserState
    {
    public:

        atPreludeRun(Parser* parser);
        virtual ~atPreludeRun() noexcept = default;

        virtual void Reset() override;
        virtual void Emit() override;

        const std::u32string& PreludeText() const;

    private:

        static bool IsWhitespaceCodePoint(char32_t codePoint);
        static void TrimText(std::u32string& text);

        void FinalizePrelude(CssTokenContext* context);

        std::vector<cssTokenValue> m_tokens;
        std::u32string m_preludeText;
        size_t m_nesting{0};
    };

    //at-rule = at-keyword prelude [ '{' block '}' | ';' ]
    class atrule final : public Sequence
    {
    public:

        atrule(Parser* parser);
        virtual ~atrule() noexcept;

        virtual void Reset() override;
        virtual void Prepare() override;
        virtual void Emit() override;
        virtual void Fail() override;

    private:

        atrule(Parser* parser, ref_of<TokenIs>::type atKeyword, ref_of<atPreludeRun>::type prelude,
            ref_of<TokenIs>::type semicolon, ref_of<TokenIs>::type braceOpen,
            ref_of<ParserState>::type rulesLoop,
            ref_of<trailingCommentRun>::type trailingComment,
            ref_of<TokenIs>::type braceClose);

        Parser* m_parser;
        ref_of<TokenIs>::type m_atKeyword;
        ref_of<atPreludeRun>::type m_prelude;
        ref_of<TokenIs>::type m_semicolon;
        ref_of<TokenIs>::type m_braceOpen;
        ref_of<ParserState>::type m_rulesLoop;
        ref_of<trailingCommentRun>::type m_trailingComment;
        ref_of<TokenIs>::type m_braceClose;
        ref_of<Node>::type m_node;
    };

}}}}//qor::data::parser::css

namespace qor{
    qor_pp_declare_source_of(data::parser::css::atPreludeRun, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::atPreludeRun>::type, memory::FastSource)
    qor_pp_declare_source_of(data::parser::css::atrule, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::atrule>::type, memory::FastSource)
}

#endif//QOR_PP_H_DATA_CSS_PARSER_STATES_ATRULE
