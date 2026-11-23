// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_C_FLOW_JSON_NODE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_C_FLOW_JSON_NODE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/flow_content_start_probe_base.h"
#include "../../base/separate_start_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-flow-json-node(n,c) ::= ( c-ns-properties(n,c) s-separate(n,c) )?
    //                        c-flow-json-content(n,c)
    //Dispatcher: '!'/'&' take the properties then the mandatory separator
    //(latching when none starts, D7); a flow-start takes the content
    //directly; anything else latches.
    class qor_pp_module_interface(QOR_YAML) c_flow_json_node final : public ParserState, public FlowContentStartProbeBase, public SeparateStartProbeBase
    {
    public:
        c_flow_json_node(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_flow_json_node() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_C_FLOW_JSON_NODE
