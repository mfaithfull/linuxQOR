// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_2/declarationlist.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_STATES_DECLARATIONLIST
#define QOR_PP_H_DATA_CSS_PARSER_STATES_DECLARATIONLIST

#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/zeroormore.h"
#include "../../tokens.h"

namespace qor { namespace data { namespace parser { namespace css {

    //declaration-list = [ declaration Semicolon? ]* with D125 recovery
    class declarationlist final : public ZeroOrMore
    {
    public:

        declarationlist(Parser* parser);
        virtual ~declarationlist() noexcept;

        virtual void Reset() override;

    private:

        declarationlist(Parser* parser, ref_of<ParserState>::type head);

        ref_of<ParserState>::type m_head;
    };

}}}}//qor::data::parser::css

namespace qor{
    qor_pp_declare_source_of(data::parser::css::declarationlist, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::declarationlist>::type, memory::FastSource)
}

#endif//QOR_PP_H_DATA_CSS_PARSER_STATES_DECLARATIONLIST
