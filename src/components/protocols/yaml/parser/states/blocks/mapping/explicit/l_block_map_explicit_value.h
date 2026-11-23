// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_L_BLOCK_MAP_EXPLICIT_VALUE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_L_BLOCK_MAP_EXPLICIT_VALUE

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/block_indented_node_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-block-map-explicit-value(n) ::= s-indent(n) c-mapping-value
    //   s-l+block-indented(n,BLOCK-OUT)
    //Consumer: the ':' at column n (the entry consumed that line's
    //s-indent after proving the shape), then the absorbed BLOCK-OUT
    //s-l+block-indented machine. The value node attaches through the
    //entry's MapPair slot; no slot owned here.
    class qor_pp_module_interface(QOR_YAML) l_block_map_explicit_value : public ParserState, public BlockIndentedNodeBase
    {
    public:
        l_block_map_explicit_value(Parser* parser, YamlEnv* env, size_t n);
        virtual ~l_block_map_explicit_value() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_L_BLOCK_MAP_EXPLICIT_VALUE
