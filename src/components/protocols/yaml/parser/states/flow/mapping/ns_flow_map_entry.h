// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_NS_FLOW_MAP_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_NS_FLOW_MAP_ENTRY

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/separate_start_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-flow-map-entry(n,c) ::= ( c-mapping-key s-separate(n,c)
    //   ns-flow-map-explicit-entry(n,c) ) | ns-flow-map-implicit-entry(n,c)
    //Dispatcher: '?' counts as a mapping key only when no non-white char
    //follows it; then the separator is mandatory and the explicit entry
    //follows. Otherwise the implicit entry handles it (a '?' glued to
    //content starts a plain scalar, whose own predicate latches when that
    //is the wrong production, D7).
    class qor_pp_module_interface(QOR_YAML) ns_flow_map_entry final : public ParserState, public SeparateStartProbeBase
    {
    public:
        ns_flow_map_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_flow_map_entry() noexcept;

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

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_NS_FLOW_MAP_ENTRY
