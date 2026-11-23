// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_SEQUENCE_C_FLOW_SEQUENCE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_SEQUENCE_C_FLOW_SEQUENCE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/flow_collection_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-flow-sequence(n,c) ::= c-sequence-start s-separate(n,c)? in-flow(n,c)?
    //                       c-sequence-end
    //Consumer: '[', the optional line-crossing separator, the optional
    //entries (taken unless the close or EOS follows), then ']'. The
    //Sequence model and its one reused SeqItem slot are pushed at open; the
    //finish pops that slot and attaches Wrap(seq) through the slot the
    //parent pushed, creating the container first when it was never opened
    //(null-container guard). Unclosed flow at EOS latches a grammar error
    //(D7).
    class qor_pp_module_interface(QOR_YAML) c_flow_sequence final : public ParserState, public FlowCollectionFrameBase
    {
    public:
        c_flow_sequence(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_flow_sequence() noexcept;

    private:
        void Run();
        //in-flow(n,c) for this context.
        void BuildEntriesChild(Parser* parser) override;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_SEQUENCE_C_FLOW_SEQUENCE
