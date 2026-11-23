// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "flow_collection_frame_base.h"
#include "../../charclass.h"
#include "../structure/separator/s_separate.h"

namespace qor { namespace protocols { namespace yaml {

FlowCollectionFrameBase::FlowCollectionFrameBase(YamlEnv* env, size_t n, EContext ctx, int isSequence) :
    m_env(env), m_n(n), m_ctx(ctx), m_isSequence(isSequence)
{
}

//Advance the frame: phase 0 the open indicator and the property capture
//(D8); the container exists from open (D4); phase 1 the optional
//line-crossing separator; phase 2 the entries, taken unless the close or
//EOS follows (at EOS the close check reports the unclosed flow, D7);
//phase 3 the close, then the null-container guard and the finish (D8).
bool FlowCollectionFrameBase::RunCollectionFrame(Parser* parser, Fastflow* wf)
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        if(m_phase == 0)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious(m_isSequence
                        ? "yaml grammar: c-flow-sequence ran out of input"
                        : "yaml grammar: c-flow-mapping ran out of input");
                }
                return true;
            }
            if(m_isSequence ? !charclass::c_sequence_start(e.At(0)) : !charclass::c_mapping_start(e.At(0)))
            {
                throw Serious(m_isSequence
                    ? "yaml grammar: c-flow-sequence expected a sequence start '['"
                    : "yaml grammar: c-flow-mapping expected a mapping start '{'");
            }
            e.Commit(1);
            //The collection node owns the properties c-ns-properties landed
            //in front of the open: capture them so the entry nodes cannot
            //consume them through their own attaches (D8).
            StashProps(e);
            if(m_isSequence)
            {
                //One SeqItem slot for the whole sequence, reused across
                //sibling entries (D4); the container exists from open, so
                //the finish's wrap also covers the empty collection.
                m_seq = new_ref<model::yaml::Sequence>();
                YamlEnv::Pending slot;
                slot.m_kind = YamlEnv::Pending::SeqItem;
                slot.m_seq = m_seq;
                m_env->PushSlot(slot);
            }
            else
            {
                //The container exists from open; the finish's wrap also
                //covers the empty mapping. No slot is pushed here: each
                //entry pushes and pops its own MapPair slot (D4).
                m_map = new_ref<model::yaml::Mapping>();
            }
            m_phase = 1;
            continue;
        }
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
            //The entries are taken unless the close or EOS follows; at EOS
            //the close check below reports the unclosed flow (D7).
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    m_phase = 3;
                    continue;
                }
                return true;
            }
            if(m_isSequence ? !charclass::c_sequence_end(e.At(0)) : !charclass::c_mapping_end(e.At(0)))
            {
                BuildEntriesChild(parser);
                m_phase = 3;
                wf->PushStep(m_child.AsRef<fastflow::Step>());
                return true;
            }
            m_phase = 3;
        }
        //phase 3: c-sequence-end / c-mapping-end, then the finish.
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
        if(m_isSequence ? !charclass::c_sequence_end(e.At(0)) : !charclass::c_mapping_end(e.At(0)))
        {
            throw Serious(m_isSequence
                ? "yaml grammar: c-flow-sequence expected a sequence end ']'"
                : "yaml grammar: c-flow-mapping expected a mapping end '}'");
        }
        e.Commit(1);
        if(m_isSequence ? m_seq.IsNull() : m_map.IsNull())
        {
            //Null-container guard: wrap an empty container when none was
            //ever opened.
            if(m_isSequence)
            {
                m_seq = new_ref<model::yaml::Sequence>();
            }
            else
            {
                m_map = new_ref<model::yaml::Mapping>();
            }
        }
        //The pusher pops its own slot, then the wrap attaches through the
        //slot the parent pushed, which is not popped (D4). The captured
        //properties are restored to the env first so the attach applies
        //them to the collection node and registers its anchor (D8).
        if(m_isSequence)
        {
            m_env->PopSlot();
            RestoreProps(e);
            m_env->AttachCompleted(m_env->Wrap(m_seq));
        }
        else
        {
            RestoreProps(e);
            m_env->AttachCompleted(m_env->Wrap(m_map));
        }
        return false;
    }
}

}}} //qor::protocols::yaml
