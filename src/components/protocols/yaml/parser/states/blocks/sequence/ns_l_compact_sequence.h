// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/sequence/ns_l_compact_sequence.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SEQUENCE_NS_L_COMPACT_SEQUENCE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SEQUENCE_NS_L_COMPACT_SEQUENCE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/block_collection_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-l-compact-sequence(n) ::= c-l-block-seq-entry(n)
    //   (s-indent(n) c-l-block-seq-entry(n))*
    //Sequence frame: creates the Sequence and pushes it as the open container
    //at open, then loops the entries pinned to column n; the frame ends on
    //EOS, a document marker, or a content line at column below n (closed
    //unconsumed for the parent), and latches on a deeper line (D7). The
    //finish pops its own open-container entry and attaches Wrap(seq) through
    //the parent's open container.
    class qor_pp_module_interface(QOR_YAML) ns_l_compact_sequence : public ParserState, public BlockCollectionFrameBase
    {
    public:
        ns_l_compact_sequence(Parser* parser, YamlEnv* env, size_t n);
        virtual ~ns_l_compact_sequence() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        ref_of<model::yaml::Sequence>::type m_seq;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SEQUENCE_NS_L_COMPACT_SEQUENCE
