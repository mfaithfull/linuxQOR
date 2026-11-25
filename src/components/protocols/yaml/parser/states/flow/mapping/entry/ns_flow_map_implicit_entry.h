// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/mapping/entry/ns_flow_map_implicit_entry.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_NS_FLOW_MAP_IMPLICIT_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_NS_FLOW_MAP_IMPLICIT_ENTRY

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../../../base/flow_property_ahead_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-flow-map-implicit-entry(n,c) ::= ns-flow-map-yaml-key-entry(n,c)
    //   | c-ns-flow-map-empty-key-entry(n,c) | c-ns-flow-map-json-key-entry(n,c)
    //Dispatcher: ':' ahead takes the empty-key entry; a flow-start takes
    //the JSON key entry; properties are scanned (bounded, no consumption)
    //past their tokens to see whether the content they prefix is a JSON
    //node or a YAML one (D2); anything else takes the YAML key entry.
    class qor_pp_module_interface(QOR_YAML) ns_flow_map_implicit_entry final : public ParserState, public FlowPropertyAheadProbeBase
    {
    public:
        ns_flow_map_implicit_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map, bool explicitKey = false);
        virtual ~ns_flow_map_implicit_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        bool m_explicitKey{false};
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_NS_FLOW_MAP_IMPLICIT_ENTRY
