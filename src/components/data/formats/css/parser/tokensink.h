// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/tokensink.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_TOKENSINK
#define QOR_PP_H_DATA_CSS_PARSER_TOKENSINK

#include "src/components/data/pipeline/sinks/parsersink/parsersink.h"
#include "src/components/data/formats/css/parser/tokenizerfilter.h"
#include "src/components/data/formats/css/parser/tokenvalue.h"

namespace qor { namespace data { namespace parser { namespace css {

    //ParserSink over the cssTokenValue stream (D122): derives from the shared
    //BaseParserSink without touching it, and hands the grammar a
    //CssTokenContext that also carries the tokenizer's text arena.
    template<class TObjectState>
    class ParserTokenSink : public qor::pipeline::components::BaseParserSink
    {
    public:

        ParserTokenSink(CssTokenizerFilter& filter)
            : BaseParserSink(), m_objectState(new_ref<TObjectState>(&m_parser))
        {
            SetBuffer(filter);
            m_sourceContext = new_ref<CssTokenContext>(&filter, &filter.Arena());
            m_parser.SetContext(m_sourceContext);
            m_parser.SetInitialStep(m_objectState);
        }

        virtual ~ParserTokenSink() = default;

        void Reset()
        {
            qor_pp_ofcontext;
            m_parser.Reset();
            m_sourceContext->Reset();
            m_objectState = new_ref<TObjectState>(&m_parser);
            m_parser.SetInitialStep(m_objectState);
        }

    protected:

        ref_of<TObjectState>::type m_objectState;

        virtual size_t Parse()
        {
            qor_pp_ofcontext;
            size_t initialPosition = m_sourceContext->GetPosition();
            m_parser.Parse();
            return m_sourceContext->GetPosition() - initialPosition;
        }
    };

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_TOKENSINK
