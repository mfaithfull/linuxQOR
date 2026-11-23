// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_FLOW_VALUE_CHAIN_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_FLOW_VALUE_CHAIN_BASE

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../../../base/separate_start_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Base for the c-ns-flow-map value tail shared by
    //c-ns-flow-map-separate-value and c-ns-flow-map-adjacent-value
    //(SplitFlowCollections): the c-mapping-value ':' - each production's
    //own lookahead and latch rules stay in its ConsumeMappingValue - then
    //the value: the mandatory or optional s-separate(n,c)?, the close or a
    //collect entry (or EOS) leaving the e-node alternative, anything else
    //the ns-flow-node. This production owns no slot and pops none (D4).
    class qor_pp_module_interface(QOR_YAML) FlowValueChainBase : public SeparateStartProbeBase
    {
    protected:
        FlowValueChainBase(YamlEnv* env, size_t n, EContext ctx);
        ~FlowValueChainBase() = default;

        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};   //0 ':' indicator, 1 value start, 2 after separator, 3 value complete
        ref_of<ParserState>::type m_child;

        //Consume the c-mapping-value ':' with the production's own
        //lookahead and latch messages. true = more input is needed (the
        //caller sets MORE_DATA); false = the indicator is committed,
        //continue the chain.
        virtual bool ConsumeMappingValue(YamlEnv& e) = 0;

        //Advance the value chain. true = resume later (a child was pushed
        //or the view is short: the caller sets MORE_DATA); false = the
        //value alternative is complete (the caller sets SUCCESS and
        //PopStep).
        bool RunValueChain(Parser* parser, Fastflow* wf);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_ENTRY_FLOW_VALUE_CHAIN_BASE
