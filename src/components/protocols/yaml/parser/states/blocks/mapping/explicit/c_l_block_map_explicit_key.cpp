// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/explicit/c_l_block_map_explicit_key.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_l_block_map_explicit_key.h"
#include "../../../../charclass.h"
#include "../../sequence/ns_l_compact_sequence.h"
#include "../../sequence/seq_space.h"
#include "../../scalar/header/c_b_block_header.h"
#include "../../scalar/literal/l_literal_content.h"
#include "../../scalar/folded/l_folded_content.h"
#include "../../../properties/tag/c_ns_properties.h"
#include "../../../structure/separator/s_separate.h"
#include "../../../structure/comment/s_l_comments.h"
#include "../../../flow/empty/e_scalar.h"
#include "../../../flow/node/ns_flow_node.h"
#include "../frame/ns_l_compact_mapping.h"

namespace qor { namespace protocols { namespace yaml {

c_l_block_map_explicit_key::c_l_block_map_explicit_key(Parser* parser, YamlEnv* env, size_t n) :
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

c_l_block_map_explicit_key::~c_l_block_map_explicit_key() noexcept = default;

void c_l_block_map_explicit_key::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //c-mapping-key: the entry dispatcher proved the '?' and its white/
        //EOL/EOS lookahead; the commit is defensive.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: c-l-block-map-explicit-key ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::c_mapping_key(e.At(0)))
        {
            throw Serious("yaml grammar: c-l-block-map-explicit-key expected the mapping key '?'");
        }
        e.Commit(1);
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        //s-l+block-indented(n,BLOCK-OUT), key side: the node attaches
        //through the capture slot the entry pushed (no slot owned here).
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
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n + 1, EContext::BLOCK_OUT);
            m_phase = 6;
            break;
        default:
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
        //BLOCK-OUT following-line dispatch: the following sequence may
        //start at the key's own column n; everything else indented must
        //clear n. Content at column n that is not a sequence entry closes
        //the node (the frame loop owns the line).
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
        if(kind == N_EOS || ind < m_n)
        {
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(ind == m_n)
        {
            if(kind == N_SEQ)
            {
                m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_OUT);
                m_phase = 9;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        switch(kind)
        {
        case N_SEQ:
            m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_OUT);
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
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n + 1, EContext::BLOCK_OUT);
            m_phase = 6;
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
    if(m_phase == 3)
    {
        //Header done: content frame at the effective content indent.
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
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 6)
    {
        //Properties landed in the env: header indicator directly, node
        //content continuing on the same line, or the properties line ends
        //and s-l-comments hands over to the following content line.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: explicit mapping key properties ran out of input");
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
        //Properties in front of a following node line (s-l+block-collection,
        //BLOCK-OUT: the sequence may start at the entry's own column): the
        //frame or chain attaches the env properties to the collection node
        //itself (captured at frame open, D8).
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            throw Serious("yaml grammar: explicit mapping key properties expect a node");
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
            throw Serious("yaml grammar: explicit mapping key properties ran out of input");
        }
        if(kind == N_PROP || ind < m_n || (ind == m_n && kind != N_SEQ))
        {
            throw Serious("yaml grammar: explicit mapping key properties expect a node");
        }
        switch(kind)
        {
        case N_SEQ:
            m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_OUT);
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
    //phase 9: the key node completed (attached through the entry's capture
    //slot); the view front is a content line start or EOS.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
