// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/block_node_chain_base.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "block_node_chain_base.h"
#include "../blocks/sequence/ns_l_compact_sequence.h"
#include "../blocks/sequence/seq_space.h"
#include "../blocks/mapping/frame/ns_l_compact_mapping.h"
#include "../blocks/scalar/header/c_b_block_header.h"
#include "../blocks/scalar/literal/l_literal_content.h"
#include "../blocks/scalar/folded/l_folded_content.h"
#include "../properties/tag/c_ns_properties.h"
#include "../structure/separator/s_separate.h"
#include "../structure/comment/s_l_comments.h"
#include "../flow/empty/e_scalar.h"
#include "../flow/node/ns_flow_node.h"

namespace qor { namespace protocols { namespace yaml {

BlockNodeChainBase::BlockNodeChainBase(YamlEnv* env, size_t n, EContext ctx, int allowCompact, const char* label) :
    m_env(env), m_n(n), m_ctx(ctx), m_allowCompact(allowCompact), m_label(label)
{
}

bool BlockNodeChainBase::AtColumnLegal(int kind, size_t ind) const
{
    return ind > m_n || (ind == m_n && m_ctx == EContext::BLOCK_OUT && kind == N_SEQ);
}

bool BlockNodeChainBase::RunNodeChain(Parser* parser, Fastflow* wf)
{
    YamlEnv& e = *m_env;
    if(m_phase == 1)
    {
        //Same-line dispatch: the node attaches to the innermost open
        //container; no open-container entry is owned or popped here.
        const int kind = SameLineProbe(e, m_sp);
        if(kind < 0)
        {
            return true;
        }
        if(m_allowCompact && (kind == K_SEQ || kind == K_MAP))
        {
            e.Commit(m_sp);
            if(kind == K_SEQ)
            {
                m_child = new_ref<ns_l_compact_sequence>(parser, m_env, m_n + 1 + m_sp);
            }
            else
            {
                m_child = new_ref<ns_l_compact_mapping>(parser, m_env, m_n + 1 + m_sp);
            }
            m_phase = 9;
        }
        else switch(kind)
        {
        case K_END:
            m_child = new_ref<s_l_comments>(parser, m_env);
            m_phase = 2;
            break;
        case K_LITERAL:
        case K_FOLDED:
            e.Commit(m_sp + 1);
            m_folded = (kind == K_FOLDED);
            m_child = new_ref<c_b_block_header>(parser, m_env, m_n);
            m_phase = 3;
            break;
        case K_PROPS:
            e.Commit(m_sp);
            m_child = new_ref<c_ns_properties>(parser, m_env, m_n + 1, m_ctx);
            m_phase = 6;
            break;
        default:
            m_child = new_ref<s_separate>(parser, m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 4;
            break;
        }
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    if(m_phase == 2)
    {
        //Following-line dispatch after s-l-comments: a document marker or
        //a line that cannot host the node leaves the node empty.
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            return true;
        }
        if(doc == 1)
        {
            m_child = new_ref<e_scalar>(parser, m_env);
            m_phase = 9;
            wf->PushStep(m_child.AsRef<fastflow::Step>());
            return true;
        }
        size_t ind = 0;
        const int kind = NextLineProbe(e, ind);
        if(kind < 0)
        {
            return true;
        }
        if(kind == N_EOS || !AtColumnLegal(kind, ind))
        {
            m_child = new_ref<e_scalar>(parser, m_env);
            m_phase = 9;
            wf->PushStep(m_child.AsRef<fastflow::Step>());
            return true;
        }
        switch(kind)
        {
        case N_SEQ:
            m_child = new_ref<seq_space>(parser, m_env, m_n, m_ctx);
            m_phase = 9;
            break;
        case N_MAP:
            //A mapping-shaped line after a line break opens a block
            //mapping at its own column; a value starts fresh there.
            e.Commit(ind);
            m_child = new_ref<ns_l_compact_mapping>(parser, m_env, ind);
            m_phase = 9;
            break;
        case N_LITERAL:
        case N_FOLDED:
            e.Commit(ind + 1);
            m_folded = (kind == N_FOLDED);
            m_child = new_ref<c_b_block_header>(parser, m_env, m_n);
            m_phase = 3;
            break;
        case N_PROP:
            e.Commit(ind);
            m_child = new_ref<c_ns_properties>(parser, m_env, m_n + 1, m_ctx);
            m_phase = 6;
            break;
        default:
            e.Commit(ind);
            m_child = new_ref<ns_flow_node>(parser, m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            break;
        }
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    if(m_phase == 3)
    {
        //Header done: content frame at the effective content indent.
        const size_t content = m_n + m_env->m_blockScalar.m_explicitDigit;
        if(m_folded)
        {
            m_child = new_ref<l_folded_content>(parser, m_env, content);
        }
        else
        {
            m_child = new_ref<l_literal_content>(parser, m_env, content);
        }
        m_phase = 9;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    if(m_phase == 4)
    {
        m_child = new_ref<ns_flow_node>(parser, m_env, m_n + 1, EContext::FLOW_OUT);
        m_phase = 5;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    if(m_phase == 5)
    {
        m_child = new_ref<s_l_comments>(parser, m_env);
        m_phase = 9;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    if(m_phase == 6)
    {
        //Properties landed in the env: header indicator directly, node
        //content continuing on the same line, or the line ends.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious(std::string("yaml grammar: ") + m_label + " properties ran out of input");
            }
            return true;
        }
        if(e.At(0) == '|' /*c-literal*/ || e.At(0) == '>' /*c-folded*/)
        {
            m_folded = (e.At(0) == '>');
            e.Commit(1);
            m_child = new_ref<c_b_block_header>(parser, m_env, m_n);
            m_phase = 3;
            wf->PushStep(m_child.AsRef<fastflow::Step>());
            return true;
        }
        size_t ws = 0;
        const int ends = PropsLineEnds(e, ws);
        if(ends < 0)
        {
            return true;
        }
        if(ends == 1)
        {
            m_child = new_ref<s_separate>(parser, m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 4;
            wf->PushStep(m_child.AsRef<fastflow::Step>());
            return true;
        }
        e.Commit(ws);
        m_child = new_ref<s_l_comments>(parser, m_env);
        m_phase = 7;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    if(m_phase == 7)
    {
        //Properties in front of a following node line (s-l+block-collection):
        //the frame or chain attaches the env properties to the collection
        //node itself (captured at frame open, D8).
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            return true;
        }
        if(doc == 1)
        {
            throw Serious(std::string("yaml grammar: ") + m_label + " properties expect a node");
        }
        size_t ind = 0;
        const int kind = NextLineProbe(e, ind);
        if(kind < 0)
        {
            return true;
        }
        if(kind == N_EOS)
        {
            throw Serious(std::string("yaml grammar: ") + m_label + " properties ran out of input");
        }
        if(kind == N_PROP || !AtColumnLegal(kind, ind))
        {
            throw Serious(std::string("yaml grammar: ") + m_label + " properties expect a node");
        }
        switch(kind)
        {
        case N_SEQ:
            m_child = new_ref<seq_space>(parser, m_env, m_n, m_ctx);
            m_phase = 9;
            break;
        case N_MAP:
            e.Commit(ind);
            m_child = new_ref<ns_l_compact_mapping>(parser, m_env, ind);
            m_phase = 9;
            break;
        case N_LITERAL:
        case N_FOLDED:
            e.Commit(ind + 1);
            m_folded = (kind == N_FOLDED);
            m_child = new_ref<c_b_block_header>(parser, m_env, m_n);
            m_phase = 3;
            break;
        default:
            e.Commit(ind);
            m_child = new_ref<ns_flow_node>(parser, m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            break;
        }
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    //phase 9: the node completed; the view front is a content line start
    //or EOS.
    return false;
}

}}} //qor::protocols::yaml
