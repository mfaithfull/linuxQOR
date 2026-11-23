// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_EMPTY_E_NODE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_EMPTY_E_NODE

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //e-node ::= e-scalar
    //Consumer: pushes the empty scalar; pops when it completes.
    class qor_pp_module_interface(QOR_YAML) e_node final : public ParserState
    {
    public:
        e_node(Parser* parser, YamlEnv* env);
        virtual ~e_node() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_EMPTY_E_NODE
