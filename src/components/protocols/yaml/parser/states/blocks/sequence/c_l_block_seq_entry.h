// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/sequence/c_l_block_seq_entry.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SEQUENCE_C_L_BLOCK_SEQ_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SEQUENCE_C_L_BLOCK_SEQ_ENTRY

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/block_node_chain_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-l-block-seq-entry(n) ::= c-sequence-entry [lookahead != ns-char]
    //   s-l+block-indented(n,BLOCK-IN)
    //Consumer: '-' at column n (the parent frame consumed the s-indent),
    //then the absorbed s-l+block-indented machine: a same-line compact
    //sequence/mapping behind optional inline s-indent (branch 1), a
    //same-line block scalar, a same-line or following flow/properties node
    //(s-l+flow-in-block), a following block scalar, a following block
    //collection at column > n (seq-space(n,BLOCK-IN) / l+block-mapping(n)),
    //or the empty node when the following line sits at column <= n or is
     //absent. The item value attaches to the frame's open Sequence; this
     //class owns no open-container entry and pops none. Ends at the start
     //of the next content line (every branch runs s-l-comments or the block-scalar
    //chomped tail last) or at EOS.
    class qor_pp_module_interface(QOR_YAML) c_l_block_seq_entry : public ParserState, public BlockNodeChainBase
    {
    public:
        c_l_block_seq_entry(Parser* parser, YamlEnv* env, size_t n);
        virtual ~c_l_block_seq_entry() noexcept;

    private:
        void Run();
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SEQUENCE_C_L_BLOCK_SEQ_ENTRY
