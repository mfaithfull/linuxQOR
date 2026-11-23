// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PAIR_NS_FLOW_PAIR_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PAIR_NS_FLOW_PAIR_ENTRY

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/flow_property_ahead_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-flow-pair-entry(n,c) ::= ns-flow-pair-yaml-key-entry(n,c)
    //   | c-ns-flow-map-empty-key-entry(n,c) | c-ns-flow-pair-json-key-entry(n,c)
    //Dispatcher: the same bounded property-skipping lookahead as the flow
    //mapping implicit entry: ':' at the front takes the reused empty-key
    //production (D1), a JSON content start the JSON key entry, everything
    //else the YAML key entry. Pops when its child completes.
    class qor_pp_module_interface(QOR_YAML) ns_flow_pair_entry final : public ParserState, public FlowPropertyAheadProbeBase
    {
    public:
        ns_flow_pair_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_flow_pair_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PAIR_NS_FLOW_PAIR_ENTRY
