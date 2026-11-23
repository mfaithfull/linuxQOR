// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_IMPLICIT_C_L_BLOCK_MAP_IMPLICIT_VALUE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_IMPLICIT_C_L_BLOCK_MAP_IMPLICIT_VALUE

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/block_indented_node_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-l-block-map-implicit-value(n) ::= c-mapping-value
    //   [lookahead != ns-char] (s-l+block-node(n,BLOCK-OUT)
    //                           | (e-node s-l-comments))
    //Consumer: ':' at column n following the implicit key, then the
    //absorbed s-l+block-node machine (no same-line compact branch: the
    //grammar's compact forms belong to the sequence entry's
    //s-l+block-indented): same-line block scalar or flow/properties node,
    //following block scalar, following block collection at column >= n for
    //sequences (seq-space(n,BLOCK-OUT) - the legal same-column block
    //sequence) and >= n+1 for mappings, or the empty node. The value
    //attaches through the entry's MapPair slot.
    class qor_pp_module_interface(QOR_YAML) c_l_block_map_implicit_value : public ParserState, public BlockIndentedNodeBase
    {
    public:
        c_l_block_map_implicit_value(Parser* parser, YamlEnv* env, size_t n);
        virtual ~c_l_block_map_implicit_value() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_IMPLICIT_C_L_BLOCK_MAP_IMPLICIT_VALUE
