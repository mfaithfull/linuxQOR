// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_ENTRY_CHAIN_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_ENTRY_CHAIN_BASE

#include "../../tokens.h"

#include "../../env.h"
#include "../structure/context.h"
#include "separate_start_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Base for the right-recursive flow entry chain shared by
    //ns-s-flow-seq-entries and ns-s-flow-map-entries (SplitFlowCollections):
    //one entry, the optional separator, then after each ',' the optional
    //separator and - unless the collection close follows (trailing comma) -
    //another entry, the right-recursive star taken by looping. Pops at the
    //close; anything else latches (D7).
    class qor_pp_module_interface(QOR_YAML) FlowEntryChainBase : public SeparateStartProbeBase
    {
    protected:
        FlowEntryChainBase(YamlEnv* env, size_t n, EContext ctx, int isSequence);
        ~FlowEntryChainBase() = default;

        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        const int m_isSequence;   //1 = ns-s-flow-seq-entries (']'), 0 = ns-s-flow-map-entries ('}')
        int m_phase{0};   //0 first entry, 1 separator?, 2 close-or-collect-entry, 3 separator?, 4 next entry
        ref_of<ParserState>::type m_child;

        //Construct the next ns-flow-seq-entry / ns-flow-map-entry(n,c)
        //child into m_child.
        virtual void BuildEntryChild(Parser* parser) = 0;

        //Advance the chain. true = resume later (a child was pushed or the
        //view is short: the caller sets MORE_DATA); false = the close was
        //seen and the chain is done (the caller sets SUCCESS and PopStep).
        bool RunEntryChain(Parser* parser, Fastflow* wf);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_ENTRY_CHAIN_BASE
