// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_SEQUENCE_NS_S_FLOW_SEQ_ENTRIES
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_SEQUENCE_NS_S_FLOW_SEQ_ENTRIES

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/flow_entry_chain_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-s-flow-seq-entries(n,c) ::= ns-flow-seq-entry(n,c) s-separate(n,c)?
    //   ( c-collect-entry s-separate(n,c)? ns-s-flow-seq-entries(n,c)? )?
    //Consumer: the entry chain: one entry, the optional separator, then
    //after each ',' the optional separator and - unless the sequence close
    //follows (trailing comma) - another entry, the right-recursive star
    //taken by looping. Pops at the close; anything else latches (D7).
    class qor_pp_module_interface(QOR_YAML) ns_s_flow_seq_entries final : public ParserState, public FlowEntryChainBase
    {
    public:
        ns_s_flow_seq_entries(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_s_flow_seq_entries() noexcept;

    private:
        void Run();
        //ns-flow-seq-entry(n,c).
        void BuildEntryChild(Parser* parser) override;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_SEQUENCE_NS_S_FLOW_SEQ_ENTRIES
