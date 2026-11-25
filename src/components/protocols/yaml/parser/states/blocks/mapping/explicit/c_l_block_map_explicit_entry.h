// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/explicit/c_l_block_map_explicit_entry.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_C_L_BLOCK_MAP_EXPLICIT_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_C_L_BLOCK_MAP_EXPLICIT_ENTRY

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/block_mapping_entry_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-l-block-map-explicit-entry(n) ::= c-l-block-map-explicit-key(n)
    //   (l-block-map-explicit-value(n) | e-node)
     //Pair owner: the Pair is created and appended to the frame's open
     //mapping at entry; the open mapping routes the key node (D8 key
     //properties) and the value into it. Then the explicit value
     //production when a ':' at column n starts the following line,
     //otherwise the empty node. Ends at the start of the next content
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
