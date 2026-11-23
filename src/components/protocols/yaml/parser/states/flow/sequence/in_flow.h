// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_SEQUENCE_IN_FLOW
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_SEQUENCE_IN_FLOW

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"

namespace qor { namespace protocols { namespace yaml {

    //in-flow(n,FLOW-OUT)  ::= ns-s-flow-seq-entries(n,FLOW-IN)
    //in-flow(n,FLOW-IN)   ::= ns-s-flow-seq-entries(n,FLOW-IN)
    //in-flow(n,BLOCK-KEY) ::= ns-s-flow-seq-entries(n,FLOW-KEY)
    //in-flow(n,FLOW-KEY)  ::= ns-s-flow-seq-entries(n,FLOW-KEY)
    //(D1 collapse of the four instances.) Dispatcher: pushes the context's
    //entries production with the grammar's inner context; pops when it
    //completes.
    class qor_pp_module_interface(QOR_YAML) in_flow final : public ParserState
    {
    public:
        in_flow(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~in_flow() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_SEQUENCE_IN_FLOW
