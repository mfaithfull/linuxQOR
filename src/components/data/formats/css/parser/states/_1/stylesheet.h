// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_1/stylesheet.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_STATES_STYLESHEET
#define QOR_PP_H_DATA_CSS_PARSER_STATES_STYLESHEET

#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/zeroormore.h"
#include "../../tokens.h"

namespace qor { namespace data { namespace parser { namespace css {

    //stylesheet = top-level rule list with CDO/CDC/whitespace skipping and D125 recovery
    class qor_pp_module_interface(QOR_CSS) stylesheet final : public ZeroOrMore
    {
    public:

        stylesheet(Parser* parser);
        virtual ~stylesheet() noexcept;

        virtual void Reset() override;
        virtual void Prepare() override;
        virtual void Emit() override;
        virtual void Fail() override;

    private:

        stylesheet(Parser* parser, ref_of<ParserState>::type head);

        Parser* m_parser;
        ref_of<ParserState>::type m_head;
        ref_of<Node>::type m_node;
    };

}}}}//qor::data::parser::css

namespace qor{
    qor_pp_declare_source_of(data::parser::css::stylesheet, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::stylesheet>::type, memory::FastSource)
}

#endif//QOR_PP_H_DATA_CSS_PARSER_STATES_STYLESHEET
