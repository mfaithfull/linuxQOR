// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_2/preluderun.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_STATES_PRELUDERUN
#define QOR_PP_H_DATA_CSS_PARSER_STATES_PRELUDERUN

#include <cstddef>
#include <string>
#include <vector>

#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "../../tokenvalue.h"
#include "../../helpers.h"

namespace qor { namespace data { namespace parser { namespace css {

    //Shared base for the at-rule and qualified-rule prelude runs (B1): both
    //accumulate prelude tokens, then finalise them into trimmed text. The
    //subclasses differ only in their token consumption (terminator sets) and
    //the named text accessor they expose to the owning rule state.
    class preludeRunBase : public ParserState
    {
    public:

        preludeRunBase(Parser* parser) : ParserState(parser) {}
        virtual ~preludeRunBase() noexcept = default;

        virtual void Reset() override;

        //The default ParserState::Emit pushes a leaf token node; the prelude
        //runs contribute no node of their own.
        virtual void Emit() override {}

        const std::u32string& Text() const
        {
            return m_text;
        }

    protected:

        void FinalizePrelude(CssTokenContext* context);

        std::vector<cssTokenValue> m_tokens;
        std::u32string m_text;
        size_t m_nesting{0};
    };

    inline void preludeRunBase::Reset()
    {
        ParserState::Reset();
        m_tokens.clear();
        m_text.clear();
        m_nesting = 0;
    }

    inline void preludeRunBase::FinalizePrelude(CssTokenContext* context)
    {
        std::u32string text;
        for(size_t index = 0; index < m_tokens.size(); ++index)
        {
            text += context->Text(m_tokens[index]);
        }

        TrimText(text);
        m_text = std::move(text);
    }

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_STATES_PRELUDERUN