// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/tokenizerfilter.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_TOKENIZERFILTER
#define QOR_PP_H_DATA_CSS_PARSER_TOKENIZERFILTER

#include <string>

#include "src/framework/data/pipeline/inlineprocessor.h"
#include "src/components/data/formats/css/parser/tokens.h"
#include "src/components/data/formats/css/parser/tokenvalue.h"

namespace qor { namespace data { namespace parser { namespace css {

    //CSS Syntax L3 section 4 tokenizer as a pipeline filter (D122/D124):
    //code points in, POD cssTokenValue items out, decoded text in the arena.
    class qor_pp_module_interface(QOR_CSS) CssTokenizerFilter : public pipeline::InlineProcessor<cssTokenValue, uint32_t>
    {
    public:

        CssTokenizerFilter();
        virtual ~CssTokenizerFilter();

        virtual void Process(size_t& itemCount) override;
        virtual void Reset(size_t inItemCount, size_t outItemCount = 1) override;
        virtual void SetEOS(bool EoS) override;

        std::u32string& Arena() { return m_arena; }
        const std::u32string& Arena() const { return m_arena; }

    private:

        static constexpr uint32_t kNoCodePoint = 0xFFFFFFFFu;

        //arena helpers (D123)
        inline uint32_t ArenaMark() const { return static_cast<uint32_t>(m_arena.size()); }
        inline void ArenaAppend(uint32_t codePoint) { m_arena.push_back(static_cast<char32_t>(codePoint)); }

        //code point window helpers
        inline uint32_t PeekCodePoint(size_t ahead = 0) const
        {
            size_t index = m_inputIndex + ahead;
            return (index < m_inputSize) ? m_data[index] : kNoCodePoint;
        }
        uint32_t ConsumeCodePoint();
        void Reconsume();

        void EmitToken(cssToken kind, uint32_t flags = 0);
        void TrimTrailingWhitespace();

        //character classes (section 4)
        static bool IsWhitespace(uint32_t codePoint);
        static bool IsNewline(uint32_t codePoint);
        static bool IsDigit(uint32_t codePoint);
        static bool IsHexDigit(uint32_t codePoint);
        static bool IsIdentStart(uint32_t codePoint);
        static bool IsIdentCodePoint(uint32_t codePoint);
        static bool IsNonPrintable(uint32_t codePoint);
        //1 = starts an ident sequence, 0 = does not, -1 = need more input
        int IdentStartState(size_t ahead = 0) const;
        //1 = starts a number, 0 = does not, -1 = need more input
        int NumberStartState(size_t ahead = 0) const;
        bool IsUrlName() const;

        //handler-table machine (UnicodeTextFilter shape, D124)
        void SetupState();
        void ProcessInput(size_t& itemCount, size_t& readTarget, size_t& totalCount);
        void FinalizeAtEOS();

        bool StartToken();
        bool IdentHandler();
        bool EscapeHandler();
        bool HashHandler();
        bool HashNameHandler();
        bool AtKeywordHandler();
        bool AtKeywordNameHandler();
        bool StringHandler();
        bool NumberHandler();
        bool DimensionNameHandler();
        bool UrlHandler();
        bool FunctionHandler();
        bool WhitespaceHandler();
        bool CommentHandler();
        bool CDOHandler();
        bool DashHandler();

        bool (CssTokenizerFilter::*m_nextHandler)();
        bool (CssTokenizerFilter::*m_resumeHandler)();

        std::u32string m_arena;

        uint32_t* m_data;
        cssTokenValue* m_space;
        size_t m_inputIndex;
        size_t m_inputSize;
        size_t m_writeCount;
        size_t m_writeSize;
        uint32_t m_tokenStart;
        uint32_t m_stringQuote;
        int m_numberState;
        int m_urlState;
        bool m_commentStar;
        bool m_atEOS;
    };

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_TOKENIZERFILTER
