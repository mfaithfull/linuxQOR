// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SCALAR_NB_DOUBLE_TEXT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SCALAR_NB_DOUBLE_TEXT

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../../../base/text_accumulator_base.h"

namespace qor { namespace protocols { namespace yaml {

    //nb-double-text(n,FLOW-OUT|FLOW-IN)  ::= nb-double-multi-line(n)
    //nb-double-text(n,BLOCK-KEY|FLOW-KEY) ::= nb-double-one-line
    //(D1 collapse of the four parameterized instances.) Dispatcher: pushes
    //the context's body class; pops when it completes.
    class qor_pp_module_interface(QOR_YAML) nb_double_text final : public ParserState, public TextAccumulatorBase
    {
    public:
        nb_double_text(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text);
        virtual ~nb_double_text() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SCALAR_NB_DOUBLE_TEXT
