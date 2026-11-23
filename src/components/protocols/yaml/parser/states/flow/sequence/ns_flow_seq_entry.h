// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_SEQUENCE_NS_FLOW_SEQ_ENTRY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_SEQUENCE_NS_FLOW_SEQ_ENTRY

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-flow-seq-entry(n,c) ::= ns-flow-pair(n,c) | ns-flow-node(n,c)
    //Dispatcher: pushes the entry production; pops when it completes. The
    //ns-flow-pair branch (grammar 1064) is chosen by the bounded lookahead
    //scan; otherwise ns-flow-node (D2).
    class qor_pp_module_interface(QOR_YAML) ns_flow_seq_entry final : public ParserState
    {
    public:
        ns_flow_seq_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_flow_seq_entry() noexcept;

    private:
        void Run();
        //Single-user pair lookahead (SplitFlowCollections decision): 1 = the
        //entry ahead matches ns-flow-pair, 0 = a plain ns-flow-node entry,
        //-1 = the view ran out before the decision. Peek only (D2).
        static int PairAhead(YamlEnv& e);
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_SEQUENCE_NS_FLOW_SEQ_ENTRY
