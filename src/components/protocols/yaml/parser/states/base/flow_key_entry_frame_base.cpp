// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "flow_key_entry_frame_base.h"
#include "../../charclass.h"
#include "../flow/empty/e_node.h"
#include "../structure/separator/s_separate.h"

namespace qor { namespace protocols { namespace yaml {

FlowKeyEntryFrameBase::FlowKeyEntryFrameBase(YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map) :
    m_env(env), m_n(n), m_ctx(ctx), m_map(map)
{
}

//The direct frame: the pair and capture slot at entry, the key node, the
//capture pop and key set, the entry's own MapPair slot, the value chain,
//then the slot pop (D4).
bool FlowKeyEntryFrameBase::RunKeyFrame(Parser* parser, Fastflow* wf)
{
    if(m_phase == 0)
    {
        StartPair(*m_env, *m_map);
        BuildKeyChild(parser);
        m_phase = 1;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    if(m_phase == 1)
    {
        SetPairKeyFromCapture(*m_env);
        PushPairSlot(*m_env);
        BuildValueChild(parser);
        m_phase = 2;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    m_env->PopSlot();
    return false;
}

//The dispatched frame: same pair plumbing; after the key completes the
//':' takes the value chain (its own separator rules follow inside), a
//starting separator is consumed first, and EOS or anything else leaves
//the e-node empty-value alternative. Phase 3/4: the value alternative is
//complete; the entry pops the slot it pushed (D4).
bool FlowKeyEntryFrameBase::RunDispatchedKeyFrame(Parser* parser, Fastflow* wf)
{
    YamlEnv& e = *m_env;
    //The value half of the pair always attaches through the entry's own
    //MapPair slot (D4).
    auto valueSlot = [this]
    {
        PushPairSlot(*m_env);
    };
    if(m_phase == 0)
    {
        //The pair is created and appended at entry; the key node attaches
        //through the throwaway capture slot so its pending anchor/tag apply
        //normally (D8).
        StartPair(e, *m_map);
        BuildKeyChild(parser);
        m_phase = 1;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    if(m_phase == 1)
    {
        SetPairKeyFromCapture(e);
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                return true;
            }
            //EOS after the key: the e-node value alternative; the parent
            //reports the unclosed flow (D7).
            valueSlot();
            m_child = new_ref<e_node>(parser, m_env);
            m_phase = 4;
            wf->PushStep(m_child.AsRef<fastflow::Step>());
            return true;
        }
        if(charclass::c_mapping_value(e.At(0)))
        {
            valueSlot();
            BuildValueChild(parser);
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
        //Neither the separator nor ':' follows: the e-node value
        //alternative (whatever follows then latches at the entry chain).
        valueSlot();
        m_child = new_ref<e_node>(parser, m_env);
        m_phase = 4;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    if(m_phase == 2)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                return true;
            }
            valueSlot();
            m_child = new_ref<e_node>(parser, m_env);
            m_phase = 4;
            wf->PushStep(m_child.AsRef<fastflow::Step>());
            return true;
        }
        if(charclass::c_mapping_value(e.At(0)))
        {
            valueSlot();
            BuildValueChild(parser);
            m_phase = 3;
            wf->PushStep(m_child.AsRef<fastflow::Step>());
            return true;
        }
        valueSlot();
        m_child = new_ref<e_node>(parser, m_env);
        m_phase = 4;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    m_env->PopSlot();
    return false;
}

}}} //qor::protocols::yaml
