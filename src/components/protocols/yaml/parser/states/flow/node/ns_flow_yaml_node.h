// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_NS_FLOW_YAML_NODE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_NS_FLOW_YAML_NODE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/flow_content_start_probe_base.h"
#include "../../base/separate_start_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-flow-yaml-node(n,c) ::= c-ns-alias-node | ns-flow-yaml-content(n,c)
    //   | ( c-ns-properties(n,c)
    //       ( (s-separate(n,c) ns-flow-yaml-content(n,c)) | e-scalar ) )
    //Dispatcher: '*' takes the alias, '!'/'&' take the properties (then the
    //separator plus content when a separator starts, otherwise the empty
    //scalar, which applies the pending property through the env, D8);
    //anything else takes the YAML content.
    class qor_pp_module_interface(QOR_YAML) ns_flow_yaml_node final : public ParserState, public FlowContentStartProbeBase, public SeparateStartProbeBase
    {
    public:
        ns_flow_yaml_node(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_flow_yaml_node() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_NS_FLOW_YAML_NODE
