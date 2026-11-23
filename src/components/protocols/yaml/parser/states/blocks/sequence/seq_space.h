// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SEQUENCE_SEQ_SPACE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SEQUENCE_SEQ_SPACE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/block_shape_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //seq-space(n,BLOCK-OUT) ::= l+block-sequence(n-1)
    //seq-space(n,BLOCK-IN)  ::= l+block-sequence(n) (D1 collapse)
    //Dispatcher/verifier: probes the content line at the current position,
    //requires the sequence-entry shape at a column at or above n (BLOCK-OUT)
    //or n+1 (BLOCK-IN), commits the line's s-indent run and pushes the
    //ns-l-compact-sequence frame pinned to that column; latches when the
    //probe contradicts the caller's dispatch (D7). Pops when the frame
    //completes.
    class qor_pp_module_interface(QOR_YAML) seq_space : public ParserState, public BlockShapeProbeBase
    {
    public:
        seq_space(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~seq_space() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SEQUENCE_SEQ_SPACE
