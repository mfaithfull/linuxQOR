// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/mapping/entry/c_ns_flow_map_separate_value.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_C_NS_FLOW_MAP_SEPARATE_VALUE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_C_NS_FLOW_MAP_SEPARATE_VALUE

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "flow_value_chain_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-ns-flow-map-separate-value(n,c) ::= c-mapping-value
    //   [ lookahead != ns-plain-safe(c) ]
    //   ( ( s-separate(n,c) ns-flow-node(n,c) ) | e-node )
    //Consumer: ':' - rejected outright when the next char is ns-plain-safe
    //for the context (that ':' belongs to a plain scalar, D7) - then the
     //mandatory separator plus value node, or the empty node. The value node
     //attaches through the entry's open mapping; this production owns no
     //open-container entry and pops none.
    class qor_pp_module_interface(QOR_YAML) c_ns_flow_map_separate_value final : public ParserState, public FlowValueChainBase
    {
    public:
        c_ns_flow_map_separate_value(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_ns_flow_map_separate_value() noexcept;

    private:
        void Run();
        bool ConsumeMappingValue(YamlEnv& e) override;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_C_NS_FLOW_MAP_SEPARATE_VALUE
