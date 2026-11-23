// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "flow_value_chain_base.h"
#include "../../../../charclass.h"
#include "../../empty/e_node.h"
#include "../../../structure/separator/s_separate.h"
#include "../../node/ns_flow_node.h"

namespace qor { namespace protocols { namespace yaml {

FlowValueChainBase::FlowValueChainBase(YamlEnv* env, size_t n, EContext ctx) :
    m_env(env), m_n(n), m_ctx(ctx)
{
}

//Advance the value chain: the ':' is consumed by the production's own
//rule; then the value - the close, a collect entry, or EOS leave the
//e-node alternative, a starting separator is consumed first when the
//production's own phase 1 permits, and after the separator (or without
//it) the close or EOS again leaves the e-node, anything else the value
//node. Phase 3 completes with no slot of this production's own (D4).
bool FlowValueChainBase::RunValueChain(Parser* parser, Fastflow* wf)
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        if(m_phase == 0)
        {
            if(ConsumeMappingValue(e))
            {
                return true;
            }
            m_phase = 1;
            continue;
        }
        if(m_phase == 1)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(!e.AtEnd())
                {
                    return true;
                }
                m_child = new_ref<e_node>(parser, m_env);
                m_phase = 3;
                wf->PushStep(m_child.AsRef<fastflow::Step>());
                return true;
            }
            const uint32_t c = e.At(0);
            if(charclass::c_mapping_end(c) || charclass::c_collect_entry(c))
            {
                //The close or a collect entry follows: the e-node value.
                m_child = new_ref<e_node>(parser, m_env);
                m_phase = 3;
                wf->PushStep(m_child.AsRef<fastflow::Step>());
                return true;
            }
            if(StartsSeparate(e, m_ctx) == 1)
            {
                m_child = new_ref<s_separate>(parser, m_env, m_n, m_ctx);
                m_phase = 2;
                wf->PushStep(m_child.AsRef<fastflow::Step>());
                return true;
            }
            m_child = new_ref<ns_flow_node>(parser, m_env, m_n, m_ctx);
            m_phase = 3;
            wf->PushStep(m_child.AsRef<fastflow::Step>());
            return true;
        }
        if(m_phase == 2)
        {
            //After the separator: the close or a collect entry (or EOS)
            //leaves the e-node value, anything else the value node.
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(!e.AtEnd())
                {
                    return true;
                }
                m_child = new_ref<e_node>(parser, m_env);
                m_phase = 3;
                wf->PushStep(m_child.AsRef<fastflow::Step>());
                return true;
            }
            const uint32_t c = e.At(0);
            if(charclass::c_mapping_end(c) || charclass::c_collect_entry(c))
            {
                m_child = new_ref<e_node>(parser, m_env);
                m_phase = 3;
                wf->PushStep(m_child.AsRef<fastflow::Step>());
                return true;
            }
            m_child = new_ref<ns_flow_node>(parser, m_env, m_n, m_ctx);
            m_phase = 3;
            wf->PushStep(m_child.AsRef<fastflow::Step>());
            return true;
        }
        //phase 3: the value alternative is complete; this production owns
        //no slot (D4).
        return false;
    }
}

}}} //qor::protocols::yaml
