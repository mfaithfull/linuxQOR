// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_NS_FLOW_MAP_YAML_KEY_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_NS_FLOW_MAP_YAML_KEY_ENTRY

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../../../base/flow_key_entry_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-flow-map-yaml-key-entry(n,c) ::= ns-flow-yaml-node(n,c)
    //   ( ( s-separate(n,c)? c-ns-flow-map-separate-value(n,c) ) | e-node )
    //Pair owner: creates the Pair (appended to the mapping), captures the
    //key node through a throwaway MapPair slot (D8 key properties), then
    //pushes its own MapPair slot and runs the value alternative - the
    //separate-value chain when ':' follows (after the optional separator),
    //otherwise the empty node.
    class qor_pp_module_interface(QOR_YAML) ns_flow_map_yaml_key_entry final : public ParserState, public FlowKeyEntryFrameBase
    {
    public:
        ns_flow_map_yaml_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_flow_map_yaml_key_entry() noexcept;

    private:
        void Run();
        void BuildKeyChild(Parser* parser) override;
        void BuildValueChild(Parser* parser) override;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_NS_FLOW_MAP_YAML_KEY_ENTRY
