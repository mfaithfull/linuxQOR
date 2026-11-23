// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PAIR_NS_FLOW_PAIR
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PAIR_NS_FLOW_PAIR

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-flow-pair(n,c) ::= ( c-mapping-key s-separate(n,c)
    //   ns-flow-map-explicit-entry(n,c) ) | ns-flow-pair-entry(n,c)
    //Consumer/dispatcher: the single-pair flow mapping a flow sequence entry
    //takes (grammar 960). '?' counts as the c-mapping-key indicator only
    //when no non-white char follows it; then the separator is mandatory
    //before the reused ns-flow-map-explicit-entry production. Everything
    //else routes through the pair entry. The Mapping is created at entry,
    //receives its one pair from the branch, and the finish attaches
    //Wrap(map) through the slot the parent pushed - the enclosing
    //sequence's reused SeqItem slot - popping nothing of its own (D4).
    class qor_pp_module_interface(QOR_YAML) ns_flow_pair final : public ParserState
    {
    public:
        ns_flow_pair(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_flow_pair() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PAIR_NS_FLOW_PAIR
