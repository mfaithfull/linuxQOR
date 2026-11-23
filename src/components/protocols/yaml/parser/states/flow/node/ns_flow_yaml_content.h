// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_NS_FLOW_YAML_CONTENT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_NS_FLOW_YAML_CONTENT

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-flow-yaml-content(n,c) ::= ns-plain(n,c)
    //Consumer: pushes the plain scalar, which resolves and attaches its own
    //value (D8); pops when it completes.
    class qor_pp_module_interface(QOR_YAML) ns_flow_yaml_content final : public ParserState
    {
    public:
        ns_flow_yaml_content(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_flow_yaml_content() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_NS_FLOW_YAML_CONTENT
