// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "flow_entry_chain_base.h"
#include "../../charclass.h"
#include "../structure/separator/s_separate.h"

namespace qor { namespace protocols { namespace yaml {

FlowEntryChainBase::FlowEntryChainBase(YamlEnv* env, size_t n, EContext ctx, int isSequence) :
    m_env(env), m_n(n), m_ctx(ctx), m_isSequence(isSequence)
{
}

//Advance the chain: phase 0 constructs the first entry; then at each
//sibling the optional separator, the close (SUCCESS) or the ','
//collect-entry, the optional separator after it, and - unless the close
//follows (trailing comma) - the next entry (D7: anything but the close at
//a decision point latches).
bool FlowEntryChainBase::RunEntryChain(Parser* parser, Fastflow* wf)
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        BuildEntryChild(parser);
        m_phase = 1;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    for(;;)
    {
        if(m_phase == 1)
        {
            if(StartsSeparate(e, m_ctx))
            {
                m_child = new_ref<s_separate>(parser, m_env, m_n, m_ctx);
                m_phase = 2;
                wf->PushStep(m_child.AsRef<fastflow::Step>());
                return true;
            }
            m_phase = 2;
        }
        if(m_phase == 2)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious(m_isSequence
                        ? "yaml grammar: unclosed flow sequence at end of input"
                        : "yaml grammar: unclosed flow mapping at end of input");
                }
                return true;
            }
            const uint32_t c = e.At(0);
            if(m_isSequence ? charclass::c_sequence_end(c) : charclass::c_mapping_end(c))
            {
                return false;
            }
            if(charclass::c_collect_entry(c))
            {
                e.Commit(1);
                m_phase = 3;
            }
            else
            {
                throw Serious(m_isSequence
                    ? "yaml grammar: ns-s-flow-seq-entries expected a collect entry ',' or a sequence end"
                    : "yaml grammar: ns-s-flow-map-entries expected a collect entry ',' or a mapping end");
            }
        }
        if(m_phase == 3)
        {
            if(StartsSeparate(e, m_ctx))
            {
                m_child = new_ref<s_separate>(parser, m_env, m_n, m_ctx);
                m_phase = 4;
                wf->PushStep(m_child.AsRef<fastflow::Step>());
                return true;
            }
            m_phase = 4;
        }
        //phase 4: the right-recursive ns-s-flow-seq-entries? /
        //ns-s-flow-map-entries? branch: another entry unless the close
        //follows (trailing comma).
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious(m_isSequence
                    ? "yaml grammar: unclosed flow sequence at end of input"
                    : "yaml grammar: unclosed flow mapping at end of input");
            }
            return true;
        }
        if(m_isSequence ? charclass::c_sequence_end(e.At(0)) : charclass::c_mapping_end(e.At(0)))
        {
            return false;
        }
        BuildEntryChild(parser);
        m_phase = 1;   //stay: re-loop after each sibling entry
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
}

}}} //qor::protocols::yaml
