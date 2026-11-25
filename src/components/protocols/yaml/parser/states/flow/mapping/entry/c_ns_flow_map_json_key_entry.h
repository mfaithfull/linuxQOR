// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/mapping/entry/c_ns_flow_map_json_key_entry.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_C_NS_FLOW_MAP_JSON_KEY_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_C_NS_FLOW_MAP_JSON_KEY_ENTRY

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../../../base/flow_key_entry_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-ns-flow-map-json-key-entry(n,c) ::= c-flow-json-node(n,c)
    //   ( ( s-separate(n,c)? c-ns-flow-map-adjacent-value(n,c) ) | e-node )
    //Pair owner: same plumbing as the YAML key entry; the JSON key node
    //resolves through the JSON content dispatcher, and ':' follows the
    //optional separator for the adjacent-value chain (JSON-style ':v' with
    //no separator is valid here, unlike the separate-value chain).
    class qor_pp_module_interface(QOR_YAML) c_ns_flow_map_json_key_entry final : public ParserState, public FlowKeyEntryFrameBase
    {
    public:
        c_ns_flow_map_json_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map, bool explicitKey = false);
        virtual ~c_ns_flow_map_json_key_entry() noexcept;

    private:
        void Run();
        void BuildKeyChild(Parser* parser) override;
        void BuildValueChild(Parser* parser) override;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_C_NS_FLOW_MAP_JSON_KEY_ENTRY
