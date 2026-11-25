// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/pair/c_ns_flow_pair_json_key_entry.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PAIR_C_NS_FLOW_PAIR_JSON_KEY_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PAIR_C_NS_FLOW_PAIR_JSON_KEY_ENTRY

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/flow_key_entry_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-ns-flow-pair-json-key-entry(n,c) ::= c-s-implicit-json-key(FLOW-KEY)
    //   c-ns-flow-map-adjacent-value(n,c)
    //Pair owner: same plumbing as the YAML key entry; the JSON key node
    //resolves through c-flow-json-node and the reused adjacent-value chain
    //takes the ':' with no plain-safe lookahead.
    class qor_pp_module_interface(QOR_YAML) c_ns_flow_pair_json_key_entry final : public ParserState, public FlowKeyEntryFrameBase
    {
    public:
        c_ns_flow_pair_json_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map, bool explicitKey = false);
        virtual ~c_ns_flow_pair_json_key_entry() noexcept;

    private:
        void Run();
        //c-s-implicit-json-key(FLOW-KEY).
        void BuildKeyChild(Parser* parser) override;
        //c-ns-flow-map-adjacent-value(n,c): the JSON key form takes the
        //':' with no plain-safe lookahead.
        void BuildValueChild(Parser* parser) override;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PAIR_C_NS_FLOW_PAIR_JSON_KEY_ENTRY
