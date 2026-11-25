// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/explicit/l_block_map_explicit_value.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_L_BLOCK_MAP_EXPLICIT_VALUE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_L_BLOCK_MAP_EXPLICIT_VALUE

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/block_node_chain_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-block-map-explicit-value(n) ::= s-indent(n) c-mapping-value
    //   s-l+block-indented(n,BLOCK-OUT)
    //Consumer: the ':' at column n (the entry consumed that line's
    //s-indent after proving the shape), then the absorbed BLOCK-OUT
     //s-l+block-indented machine. The value node attaches through the
     //entry's open mapping; no open-container entry owned here.
    class qor_pp_module_interface(QOR_YAML) l_block_map_explicit_value : public ParserState, public BlockNodeChainBase
    {
    public:
        l_block_map_explicit_value(Parser* parser, YamlEnv* env, size_t n);
        virtual ~l_block_map_explicit_value() noexcept;

    private:
        void Run();
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_EXPLICIT_L_BLOCK_MAP_EXPLICIT_VALUE
