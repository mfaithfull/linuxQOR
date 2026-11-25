// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/flow_key_entry_frame_base.md

#include "src/configuration/configuration.h"

#include "flow_key_entry_frame_base.h"
#include "../../charclass.h"
#include "../flow/empty/e_node.h"
#include "../structure/separator/s_separate.h"

namespace qor { namespace protocols { namespace yaml {

FlowKeyEntryFrameBase::FlowKeyEntryFrameBase(YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map, bool explicitKey) :
    m_env(env), m_n(n), m_ctx(ctx), m_map(map), m_explicitKey(explicitKey)
{
}

//The direct frame: the pair at entry, the key node, the value chain, then
//the entry is done. The open mapping routes both children into the pair.
bool FlowKeyEntryFrameBase::RunKeyFrame(Parser* parser, Fastflow* wf)
{
    if(m_phase == 0)
    {
        StartPair(*m_env, *m_map, m_explicitKey);
        BuildKeyChild(parser);
        m_phase = 1;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    if(m_phase == 1)
    {
        BuildValueChild(parser);
        m_phase = 2;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    return false;
}

//The dispatched frame: same pair creation; after the key completes the
//':' takes the value chain (its own separator rules follow inside), a
//starting separator is consumed first, and EOS or anything else leaves
//the e-node empty-value alternative. Phase 3/4: the value alternative is
//complete; the entry is done (D4).
bool FlowKeyEntryFrameBase::RunDispatchedKeyFrame(Parser* parser, Fastflow* wf)
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //The pair is created and appended at entry; the key node attaches
        //through the open mapping so its pending anchor/tag apply normally
        //(D8).
        StartPair(e, *m_map, m_explicitKey);
        BuildKeyChild(parser);
        m_phase = 1;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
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
            //EOS after the key: the e-node value alternative; the parent
            //reports the unclosed flow (D7).
            m_child = new_ref<e_node>(parser, m_env);
            m_phase = 4;
            wf->PushStep(m_child.AsRef<fastflow::Step>());
            return true;
        }
        if(charclass::c_mapping_value(e.At(0)))
        {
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
            m_child = new_ref<e_node>(parser, m_env);
            m_phase = 4;
            wf->PushStep(m_child.AsRef<fastflow::Step>());
            return true;
        }
        if(charclass::c_mapping_value(e.At(0)))
        {
            BuildValueChild(parser);
            m_phase = 3;
            wf->PushStep(m_child.AsRef<fastflow::Step>());
            return true;
        }
        m_child = new_ref<e_node>(parser, m_env);
        m_phase = 4;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    return false;
}

}}} //qor::protocols::yaml
