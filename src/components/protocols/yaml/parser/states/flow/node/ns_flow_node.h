// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_NS_FLOW_NODE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_NS_FLOW_NODE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/flow_content_start_probe_base.h"
#include "../../base/separate_start_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-flow-node(n,c) ::= c-ns-alias-node | ns-flow-content(n,c)
    //   | ( c-ns-properties(n,c)
    //       ( (s-separate(n,c) ns-flow-content(n,c)) | e-scalar ) )
    //Dispatcher: '*' takes the alias, '!'/'&' take the properties (then
    //separator plus content, or the empty scalar), anything else takes the
    //content dispatcher, whose own lookahead routes flow-starts to the
    //JSON content (D2).
    class qor_pp_module_interface(QOR_YAML) ns_flow_node final : public ParserState, public FlowContentStartProbeBase, public SeparateStartProbeBase
    {
    public:
        ns_flow_node(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_flow_node() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_NS_FLOW_NODE
