// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_C_L_BLOCK_MAP_EXPLICIT_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_C_L_BLOCK_MAP_EXPLICIT_ENTRY

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/block_mapping_entry_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-l-block-map-explicit-entry(n) ::= c-l-block-map-explicit-key(n)
    //   (l-block-map-explicit-value(n) | e-node)
    //Pair owner: the flow-mapping entry plumbing on the frame's mapping:
    //create the Pair, capture the key node through a throwaway MapPair
    //slot (D8 key properties), push the entry's own MapPair slot, then the
    //explicit value production when a ':' at column n starts the following
    //line, otherwise the empty node. Ends at the start of the next content
    //line or EOS.
    class qor_pp_module_interface(QOR_YAML) c_l_block_map_explicit_entry : public ParserState, public BlockMappingEntryBase
    {
    public:
        c_l_block_map_explicit_entry(Parser* parser, YamlEnv* env, size_t n,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~c_l_block_map_explicit_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_C_L_BLOCK_MAP_EXPLICIT_ENTRY
