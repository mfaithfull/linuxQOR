// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_3/declaration.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_STATES_DECLARATION
#define QOR_PP_H_DATA_CSS_PARSER_STATES_DECLARATION

#include <string>
#include <vector>

#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/sequence.h"
#include "../../tokenvalue.h"
#include "../../tokens.h"
#include "../tokenmatch.h"

namespace qor { namespace data { namespace parser { namespace css {

    //Matches a declaration ident only when a colon follows it, capturing any
    //comment text that immediately precedes the ident.
    class declarationIdent final : public ParserState
    {
    public:

        declarationIdent(Parser* parser);
        virtual ~declarationIdent() noexcept = default;

        virtual void Reset() override;
        virtual void Emit() override;

        const std::u32string& CommentText() const;
        const cssTokenValue& LastToken() const;

    private:

        std::u32string m_commentText;
        cssTokenValue m_lastToken{};
    };

    //Consumes declaration value tokens up to a top-level semicolon, brace_close,
    //or EOF, leaving the terminator unconsumed for the enclosing grammar.
    class valueRun final : public ParserState
    {
    public:

        valueRun(Parser* parser);
        virtual ~valueRun() noexcept = default;

        virtual void Reset() override;
        virtual void Emit() override;

        const std::u32string& ValueText() const;
        bool Important() const;

    private:

        static bool IsWhitespaceCodePoint(char32_t codePoint);
        static bool IsImportantText(const std::u32string& text);
        static void TrimText(std::u32string& text);

        bool DetectImportant(CssTokenContext* context, size_t& cut);
        void FinalizeValue(CssTokenContext* context);

        std::vector<cssTokenValue> m_tokens;
        std::u32string m_valueText;
        bool m_important{false};
        size_t m_nesting{0};
    };

    //declaration = ident colon value
    class declaration final : public Sequence
    {
    public:

        declaration(Parser* parser);
        virtual ~declaration() noexcept;

        virtual void Reset() override;
        virtual void Prepare() override;
        virtual void Emit() override;
        virtual void Fail() override;

    private:

        declaration(Parser* parser, ref_of<declarationIdent>::type ident, ref_of<TokenIs>::type colon, ref_of<valueRun>::type value);

        Parser* m_parser;
        ref_of<declarationIdent>::type m_ident;
        ref_of<TokenIs>::type m_colon;
        ref_of<valueRun>::type m_valueRun;
        ref_of<Node>::type m_node;
    };

}}}}//qor::data::parser::css

namespace qor{
    qor_pp_declare_source_of(data::parser::css::declarationIdent, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::declarationIdent>::type, memory::FastSource)
    qor_pp_declare_source_of(data::parser::css::valueRun, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::valueRun>::type, memory::FastSource)
    qor_pp_declare_source_of(data::parser::css::declaration, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::declaration>::type, memory::FastSource)
}

#endif//QOR_PP_H_DATA_CSS_PARSER_STATES_DECLARATION
