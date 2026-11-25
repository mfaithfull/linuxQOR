// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/explicit/c_l_block_map_explicit_key.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_C_L_BLOCK_MAP_EXPLICIT_KEY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_C_L_BLOCK_MAP_EXPLICIT_KEY

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/block_node_chain_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-l-block-map-explicit-key(n) ::= c-mapping-key
    //   [lookahead != ns-char] s-l+block-indented(n,BLOCK-OUT)
    //Consumer: '?' at column n then the absorbed s-l+block-indented machine
    //in the BLOCK-OUT context (following collections at column >= n for
     //sequences, >= n+1 for mappings). The key node attaches through the
     //entry's open mapping; no open-container entry is owned or popped
     //here.
    class qor_pp_module_interface(QOR_YAML) c_l_block_map_explicit_key : public ParserState, public BlockNodeChainBase
    {
    public:
        c_l_block_map_explicit_key(Parser* parser, YamlEnv* env, size_t n);
        virtual ~c_l_block_map_explicit_key() noexcept;

    private:
        void Run();
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_C_L_BLOCK_MAP_EXPLICIT_KEY
