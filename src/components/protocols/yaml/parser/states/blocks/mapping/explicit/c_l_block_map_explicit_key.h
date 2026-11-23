// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_C_L_BLOCK_MAP_EXPLICIT_KEY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_C_L_BLOCK_MAP_EXPLICIT_KEY

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/block_indented_node_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-l-block-map-explicit-key(n) ::= c-mapping-key
    //   [lookahead != ns-char] s-l+block-indented(n,BLOCK-OUT)
    //Consumer: '?' at column n then the absorbed s-l+block-indented machine
    //in the BLOCK-OUT context (following collections at column >= n for
    //sequences, >= n+1 for mappings). The key node attaches through the
    //capture slot the entry pushed; no slot is owned or popped here.
    class qor_pp_module_interface(QOR_YAML) c_l_block_map_explicit_key : public ParserState, public BlockIndentedNodeBase
    {
    public:
        c_l_block_map_explicit_key(Parser* parser, YamlEnv* env, size_t n);
        virtual ~c_l_block_map_explicit_key() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_C_L_BLOCK_MAP_EXPLICIT_KEY
