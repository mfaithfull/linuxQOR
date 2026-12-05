// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_1/declarationlist.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_STATES_DECLARATIONLISTSTART
#define QOR_PP_H_DATA_CSS_PARSER_STATES_DECLARATIONLISTSTART

#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "../../tokens.h"
#include "../_2/declarationlist.h"

namespace qor { namespace data { namespace parser { namespace css {

    //D137 entry state: runs the _2/declarationlist production at top level
    //(no braces, EOF-terminated) for parseDeclarationList. The DeclarationNodes
    //the production leaves on the parser's node stack are harvested by the
    //cssparse entry, so this state assembles nothing itself.
    class declarationlistStart final : public ParserState
    {
    public:

        declarationlistStart(Parser* parser);
        virtual ~declarationlistStart() noexcept;

        virtual void Reset() override;

    private:

        ref_of<declarationlist>::type m_head;
    };

}}}}//qor::data::parser::css

namespace qor{
    qor_pp_declare_source_of(data::parser::css::declarationlistStart, memory::FastSource)
    qor_pp_declare_source_of(typename ref_of<data::parser::css::declarationlistStart>::type, memory::FastSource)
}

#endif//QOR_PP_H_DATA_CSS_PARSER_STATES_DECLARATIONLISTSTART
