// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/pair/ns_flow_pair_yaml_key_entry.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PAIR_NS_FLOW_PAIR_YAML_KEY_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PAIR_NS_FLOW_PAIR_YAML_KEY_ENTRY

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/flow_key_entry_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-flow-pair-yaml-key-entry(n,c) ::= ns-s-implicit-yaml-key(FLOW-KEY)
    //   c-ns-flow-map-separate-value(n,c)
     //Pair owner: the Pair is created and appended to the pair
     //production's open mapping at entry; the open mapping routes the key
     //node (applying its pending anchor/tag, D8) and the value into it,
     //then the reused separate-value chain supplies the value; the pair
     //production wraps the mapping.
    class qor_pp_module_interface(QOR_YAML) ns_flow_pair_yaml_key_entry final : public ParserState, public FlowKeyEntryFrameBase
    {
    public:
        ns_flow_pair_yaml_key_entry(Parser* parser, YamlEnv* env, size_t n,
            EContext ctx, const ref_of<model::yaml::Mapping>::type& map, bool explicitKey = false);
        virtual ~ns_flow_pair_yaml_key_entry() noexcept;

    private:
        void Run();
        //ns-s-implicit-yaml-key(FLOW-KEY).
        void BuildKeyChild(Parser* parser) override;
        //c-ns-flow-map-separate-value(n,c): the pair dispatch already
        //established that a ':' follows the key, so the chain is pushed
        //directly (it latches when the shape turns out wrong, D7).
        void BuildValueChild(Parser* parser) override;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PAIR_NS_FLOW_PAIR_YAML_KEY_ENTRY
