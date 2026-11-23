// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_NS_FLOW_MAP_EXPLICIT_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_NS_FLOW_MAP_EXPLICIT_ENTRY

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/map_pair_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-flow-map-explicit-entry(n,c) ::= ns-flow-map-implicit-entry(n,c)
    //   | e-node e-node
    //Dispatcher: ',' or the mapping close ahead takes the e-node e-node
    //form (null key, null value); anything else takes the implicit entry.
    //The e-node pair creates its Pair through the entry chain's mapping.
    class qor_pp_module_interface(QOR_YAML) ns_flow_map_explicit_entry final : public ParserState, public MapPairFrameBase
    {
    public:
        ns_flow_map_explicit_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_flow_map_explicit_entry() noexcept;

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

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_NS_FLOW_MAP_EXPLICIT_ENTRY
