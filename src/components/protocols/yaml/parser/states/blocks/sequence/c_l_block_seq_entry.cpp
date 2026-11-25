// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/sequence/c_l_block_seq_entry.md

#include "src/configuration/configuration.h"

#include "c_l_block_seq_entry.h"
#include "ns_l_compact_sequence.h"
#include "seq_space.h"
#include "../scalar/header/c_b_block_header.h"
#include "../scalar/literal/l_literal_content.h"
#include "../scalar/folded/l_folded_content.h"
#include "../../properties/tag/c_ns_properties.h"
#include "../../structure/separator/s_separate.h"
#include "../../structure/comment/s_l_comments.h"
#include "../../flow/empty/e_scalar.h"
#include "../../flow/node/ns_flow_node.h"
#include "../mapping/frame/ns_l_compact_mapping.h"

namespace qor { namespace protocols { namespace yaml {

c_l_block_seq_entry::c_l_block_seq_entry(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

c_l_block_seq_entry::~c_l_block_seq_entry() noexcept = default;

void c_l_block_seq_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //c-sequence-entry: the parent frame consumed the line's s-indent,
        //so the view front is the '-'; the env's dash probe enforces its
        //white/EOL/EOS lookahead (never an ns-char).
        const int dash = DashShapeAt(e, 0);
        if(dash < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(dash != 1)
        {
            throw Serious("yaml grammar: c-l-block-seq-entry expected a sequence entry '-'");
        }
        e.Commit(1);
        m_phase = 1;
        //The same-line probe consumes nothing: fall through (D3).
    }
    if(m_phase == 1)
    {
        //s-l+block-indented(n,BLOCK-IN): the same-line content decides the
        //node branch; K_END hands the node to the following-line probe.
        const int kind = SameLineProbe(e, m_sp);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        switch(kind)
        {
        case K_END:
            m_child = new_ref<s_l_comments>(GetParser(), m_env);
            m_phase = 2;
            break;
        case K_SEQ:
            e.Commit(m_sp);
            m_child = new_ref<ns_l_compact_sequence>(GetParser(), m_env, m_n + 1 + m_sp);
            m_phase = 9;
            break;
        case K_MAP:
            e.Commit(m_sp);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, m_n + 1 + m_sp);
            m_phase = 9;
            break;
        case K_LITERAL:
        case K_FOLDED:
            e.Commit(m_sp + 1);
            m_folded = (kind == K_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        case K_PROPS:
            e.Commit(m_sp);
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n + 1, EContext::BLOCK_IN);
            m_phase = 6;
            break;
        default:
            //s-l+flow-in-block: in-line separator, then the flow node.
            m_child = new_ref<s_separate>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 4;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        //s-l-comments done: the front is the following content line or
        //EOS; a document marker empties the node and leaves the marker for
        //the parent frame (the probe would read it as plain content).
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t ind = 0;
        const int kind = NextLineProbe(e, ind);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(kind == N_EOS || ind <= m_n)
        {
            //No following content, or it sits at or above the frame's
            //entry column: the item node is empty and the line belongs to
            //the parent frame (a sibling entry or its successor).
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        switch(kind)
        {
        case N_SEQ:
            //seq-space(n,BLOCK-IN): the following sequence starts deeper
            //than n and pins itself to its own column.
            m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_IN);
            m_phase = 9;
            break;
        case N_MAP:
            //A mapping-shaped line after a line break opens a block
            //mapping at its own column (the n+1 indentation variable
            //resolves to the real content column; a value cannot be
            //continued onto the first following line, it starts fresh).
            e.Commit(ind);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind);
            m_phase = 9;
            break;
        case N_LITERAL:
        case N_FOLDED:
            e.Commit(ind + 1);
            m_folded = (kind == N_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        case N_PROP:
            e.Commit(ind);
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n + 1, EContext::BLOCK_IN);
            m_phase = 6;
            break;
        default:
            //The plain/flow node branch: the line's own indent is committed
            //so the node starts at its first content column.
            e.Commit(ind);
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 3)
    {
        //Header done (indent digit and chomp recorded on the env): the
        //content frame runs at the effective content indent and attaches
        //the finished string node (block scalars never resolve).
        const size_t content = m_n + m_env->m_blockScalar.m_explicitDigit;
        if(m_folded)
        {
            m_child = new_ref<l_folded_content>(GetParser(), m_env, content);
        }
        else
        {
            m_child = new_ref<l_literal_content>(GetParser(), m_env, content);
        }
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 4)
    {
        m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
        m_phase = 5;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 5)
    {
        //s-l-comments after the flow node: the entry ends at the start of
        //the next content line or EOS (frame-loop invariant).
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 6)
    {
        //Properties landed in the env: a block scalar header may follow
        //directly (s-l+block-scalar), the node may continue on the same
        //line (s-l+flow-in-block), or the properties line ends and
        //s-l-comments hands over to the following content line.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: block sequence entry properties ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == '|' /*c-literal*/ || e.At(0) == '>' /*c-folded*/)
        {
            m_folded = (e.At(0) == '>');
            e.Commit(1);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t ws = 0;
        const int ends = PropsLineEnds(e, ws);
        if(ends < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(ends == 1)
        {
            m_child = new_ref<s_separate>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 4;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        e.Commit(ws);
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 7;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 7)
    {
        //Properties in front of a following node line (s-l+block-collection):
        //s-l-comments left the front at a content line start or EOS; the
        //line's shape decides seq-space(n,BLOCK-IN) / l+block-mapping(n) /
        //block scalar / flow node. The properties are still in the env; the
        //frame or chain attaches them to the collection node itself
        //(captured at frame open, D8).
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            throw Serious("yaml grammar: block sequence entry properties expect a node");
        }
        size_t ind = 0;
        const int kind = NextLineProbe(e, ind);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(kind == N_EOS)
        {
            throw Serious("yaml grammar: block sequence entry properties ran out of input");
        }
        if(kind == N_PROP || ind <= m_n)
        {
            throw Serious("yaml grammar: block sequence entry properties expect a node");
        }
        switch(kind)
        {
        case N_SEQ:
            m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_IN);
            m_phase = 9;
            break;
        case N_MAP:
            e.Commit(ind);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind);
            m_phase = 9;
            break;
        case N_LITERAL:
        case N_FOLDED:
            e.Commit(ind + 1);
            m_folded = (kind == N_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        default:
            e.Commit(ind);
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 9: the item node completed (attached through the frame's reused
    //SeqItem slot, D4); this entry owns no slot and never pops one. The
    //view front is a content line start or EOS.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
