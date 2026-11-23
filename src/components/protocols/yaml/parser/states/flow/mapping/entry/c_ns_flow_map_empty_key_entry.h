// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_C_NS_FLOW_MAP_EMPTY_KEY_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_C_NS_FLOW_MAP_EMPTY_KEY_ENTRY

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../../../base/flow_key_entry_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-ns-flow-map-empty-key-entry(n,c) ::= e-node
    //   c-ns-flow-map-separate-value(n,c)
    //Pair owner: null key captured through the throwaway MapPair slot, then
    //the mandatory separate-value chain supplies the value.
    class qor_pp_module_interface(QOR_YAML) c_ns_flow_map_empty_key_entry final : public ParserState, public FlowKeyEntryFrameBase
    {
    public:
        c_ns_flow_map_empty_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~c_ns_flow_map_empty_key_entry() noexcept;

    private:
        void Run();
        void BuildKeyChild(Parser* parser) override;
        void BuildValueChild(Parser* parser) override;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_C_NS_FLOW_MAP_EMPTY_KEY_ENTRY
