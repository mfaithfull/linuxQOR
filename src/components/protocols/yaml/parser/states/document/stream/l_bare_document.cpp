// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/document/stream/l_bare_document.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "l_bare_document.h"
#include "../../wire.h"
#include "../../structure/comment/s_l_comments.h"
#include "../../flow/empty/e_node.h"
#include "../../flow/node/ns_flow_node.h"
#include "../../properties/tag/c_ns_properties.h"
#include "../../blocks/sequence/ns_l_compact_sequence.h"
#include "../../blocks/mapping/frame/ns_l_compact_mapping.h"
#include "../../blocks/scalar/header/c_b_block_header.h"
#include "../../blocks/scalar/literal/l_literal_content.h"
#include "../../blocks/scalar/folded/l_folded_content.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

l_bare_document::l_bare_document(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &l_bare_document::Run);
}

l_bare_document::~l_bare_document() noexcept = default;

void l_bare_document::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //Absorbed s-l+block-node lead: a marker line, EOS or a bare
        //comment/break line at the front empties the node and leaves the
        //position unconsumed for the stream loop (the grammar's
        //"excluding c-forbidden content" boundary).
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                m_child = new_ref<e_node>(GetParser(), m_env);
                m_phase = 8;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        const int marker = e.AtDocMarker();
        if(marker < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(marker == 1 || YamlEnv::IsEol(e.At(0)) || e.AtCommentStart())
        {
            m_child = new_ref<e_node>(GetParser(), m_env);
            m_phase = 8;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        //Node dispatch at the content line (D2 probes, nothing consumed):
        //block scalar header, block collection frame, or the flow/plain
        //node; a frame or scalar chain ends at the next content line or
        //EOS, so those branches finish straight away.
        size_t ind = 0;
        const int scan = ScanIndent(e, ind);
        if(scan < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(scan == 0)
        {
            m_child = new_ref<e_node>(GetParser(), m_env);
            m_phase = 8;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_n = ind;
        if(e.At(ind) == '!' /*c-tag*/ || e.At(ind) == '&' /*c-anchor*/)
        {
            //A properties-only line in front of the document node: the
            //block-node machine lands the tag/anchor in the env and the
            //node on the following line carries them (D8 capture at the
            //frame open). Lines with inline content after the properties
            //keep the flow/plain route below (they already pass).
            const int props = PropsOnlyLineAt(e, ind);
            if(props < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(props == 1)
            {
                e.Commit(ind);
                m_child = new_ref<c_ns_properties>(GetParser(), m_env, 0, EContext::BLOCK_IN);
                m_phase = 10;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        if(e.At(ind) == '|' /*c-literal*/ || e.At(ind) == '>' /*c-folded*/)
        {
            m_folded = (e.At(ind) == '>');
            e.Commit(ind + 1);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 2;
        }
        else
        {
            const int dash = e.PeekDashSpace(ind);
            if(dash < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            const int map = MapEntryAt(e, ind);
            if(map < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(dash == 1)
            {
                e.Commit(ind);
                m_child = new_ref<ns_l_compact_sequence>(GetParser(), m_env, ind);
                m_phase = 9;
            }
            else if(map == 1)
            {
                e.Commit(ind);
                m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind);
                m_phase = 9;
            }
            else
            {
                e.Commit(ind);
                m_child = new_ref<ns_flow_node>(GetParser(), m_env, ind, EContext::BLOCK_IN);
                m_phase = 3;
            }
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        //Header done: the content frame runs at the effective indent and
        //attaches the string node to the open Document entry (D4).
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
    if(m_phase == 3)
    {
        //Flow/plain node done: s-l-comments ends the document line.
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 8)
    {
        //Empty node: the production pairs it with s-l-comments.
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 10)
    {
        //Properties landed in the env: a block-scalar header follows the
        //properties directly, or the properties line ends and
        //s-l-comments hands over to the node line below.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: document properties ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == '|' /*c-literal*/ || e.At(0) == '>' /*c-folded*/)
        {
            m_folded = (e.At(0) == '>');
            e.Commit(1);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 2;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t ws = 0;
        for(;;)
        {
            e.Ensure(ws + 1);
            if(ws >= e.ViewSize())
            {
                break;
            }
            if(!charclass::s_space(e.At(ws)))
            {
                break;
            }
            ++ws;
        }
        e.Commit(ws);
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 11;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 11)
    {
        //Properties in front of the document's following node line: the
        //collection frame or scalar chain attaches the env properties to
        //the node itself (captured at frame open, D8).
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            throw Serious("yaml grammar: document properties expect a node");
        }
        size_t ind2 = 0;
        const int scan = ScanIndent(e, ind2);
        if(scan < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(scan == 0)
        {
            throw Serious("yaml grammar: document properties ran out of input");
        }
        if(e.At(ind2) == '!' /*c-tag*/ || e.At(ind2) == '&' /*c-anchor*/)
        {
            throw Serious("yaml grammar: document properties expect a node");
        }
        if(e.At(ind2) == '|' /*c-literal*/ || e.At(ind2) == '>' /*c-folded*/)
        {
            m_n = ind2;
            m_folded = (e.At(ind2) == '>');
            e.Commit(ind2 + 1);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 2;
        }
        else
        {
            const int dash = e.PeekDashSpace(ind2);
            if(dash < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            const int map = MapEntryAt(e, ind2);
            if(map < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(dash == 1)
            {
                e.Commit(ind2);
                m_child = new_ref<ns_l_compact_sequence>(GetParser(), m_env, ind2);
                m_phase = 9;
            }
            else if(map == 1)
            {
                e.Commit(ind2);
                m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind2);
                m_phase = 9;
            }
            else
            {
                e.Commit(ind2);
                m_child = new_ref<ns_flow_node>(GetParser(), m_env, ind2, EContext::BLOCK_IN);
                m_phase = 3;
            }
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 9: the document node completed into the stream's open
    //Document entry; the view front is a content line start, a marker
    //line or EOS.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
