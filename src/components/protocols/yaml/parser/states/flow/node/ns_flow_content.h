// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_NS_FLOW_CONTENT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_NS_FLOW_CONTENT

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/flow_content_start_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-flow-content(n,c) ::= ns-flow-yaml-content(n,c) | c-flow-json-content(n,c)
    //Dispatcher: a flow-start lookahead (sequence/mapping open, quote)
    //takes the JSON content; everything else takes the YAML (plain)
    //content, whose first-character predicate latches when that is the
    //wrong production (D7). EOS matches neither and latches.
    class qor_pp_module_interface(QOR_YAML) ns_flow_content final : public ParserState, public FlowContentStartProbeBase
    {
    public:
        ns_flow_content(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_flow_content() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_NS_FLOW_CONTENT
