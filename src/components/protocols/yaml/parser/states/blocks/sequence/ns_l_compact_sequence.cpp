// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/sequence/ns_l_compact_sequence.md

#include "src/configuration/configuration.h"

#include "ns_l_compact_sequence.h"
#include "../../wire.h"
#include "c_l_block_seq_entry.h"

namespace qor { namespace protocols { namespace yaml {

ns_l_compact_sequence::ns_l_compact_sequence(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
{
    WireRun(*this, &ns_l_compact_sequence::Run);
}

ns_l_compact_sequence::~ns_l_compact_sequence() noexcept = default;

void ns_l_compact_sequence::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //The container and its one reused SeqItem slot exist from open
        //(D4): an empty frame still finishes as an empty sequence.
        //Any properties landed in front of the frame are captured so the
        //entry nodes cannot consume them (D8).
        StashProps(e);
        m_seq = new_ref<model::yaml::Sequence>();
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::SeqItem;
        slot.m_seq = m_seq;
        m_env->PushSlot(slot);
        m_child = new_ref<c_l_block_seq_entry>(GetParser(), m_env, m_n);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //Entry sibling loop (l+block-sequence star, D1-collapse): peek-only
    //until the next entry's shape and column are proved. PeekColumn maps
    //the space run to the line's real column, which also covers the first
    //same-line entry where the front already sits at column n.
    for(;;)
    {
        size_t spaces = 0;
        const int line = FrameLineProbe(e, m_n, spaces);
        if(line < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(line == 0)
        {
            break;   //marker, EOS, or shallower: close unconsumed (D1)
        }
        if(line == 2)
        {
            throw Serious("yaml grammar: block sequence content latches deeper than the entry column");
        }
        const int dash = DashShapeAt(e, spaces);
        if(dash < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(dash == 1)
        {
            e.Commit(spaces);
            m_child = new_ref<c_l_block_seq_entry>(GetParser(), m_env, m_n);
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        break;   //not an entry shape: close unconsumed, parent decides
    }
    //Finish: pop the frame's own reused slot, then attach the wrap through
    //the slot the parent pushed (never popping it, D4). The captured
    //properties are restored first so the attach applies them to the
    //collection node (D8).
    m_env->PopSlot();
    RestoreProps(e);
    m_env->AttachCompleted(m_env->Wrap(m_seq));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
