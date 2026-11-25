// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/implicit/ns_l_block_map_implicit_entry.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_IMPLICIT_NS_L_BLOCK_MAP_IMPLICIT_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_IMPLICIT_NS_L_BLOCK_MAP_IMPLICIT_ENTRY

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/block_mapping_entry_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-l-block-map-implicit-entry(n) ::=
    //   (ns-s-block-map-implicit-key | e-node) c-l-block-map-implicit-value(n)
     //Pair owner: same open-mapping plumbing as the explicit entry: the
     //pair is appended to the mapping at entry and the open mapping routes
     //the key and value into it; the leading ':' + white/EOL selects the
     //e-node key form, everything else pushes the implicit-key dispatcher.
    class qor_pp_module_interface(QOR_YAML) ns_l_block_map_implicit_entry : public ParserState, public BlockMappingEntryBase
    {
    public:
        ns_l_block_map_implicit_entry(Parser* parser, YamlEnv* env, size_t n,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_l_block_map_implicit_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_IMPLICIT_NS_L_BLOCK_MAP_IMPLICIT_ENTRY
