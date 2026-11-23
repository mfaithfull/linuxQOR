// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_FRAME_NS_L_BLOCK_MAP_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_FRAME_NS_L_BLOCK_MAP_ENTRY

#include "../../../../tokens.h"
#include "../../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-l-block-map-entry(n) ::= c-l-block-map-explicit-entry(n)
    //   | ns-l-block-map-implicit-entry(n)
    //Dispatcher: '?' followed by white/EOL selects the explicit entry,
    //everything else the implicit entry (D2). Pops when its child
    //completes. The mapping the entry's pair appends to is the frame
    //ref the compact-mapping loop passes in.
    class qor_pp_module_interface(QOR_YAML) ns_l_block_map_entry final : public ParserState
    {
    public:
        ns_l_block_map_entry(Parser* parser, YamlEnv* env, size_t n,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_l_block_map_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        ref_of<model::yaml::Mapping>::type m_map;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_FRAME_NS_L_BLOCK_MAP_ENTRY
