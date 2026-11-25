// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/document/stream/l_explicit_document.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "l_explicit_document.h"
#include "../../wire.h"
#include "../affix/c_directives_end.h"
#include "../../structure/comment/s_l_comments.h"
#include "../../structure/separator/s_separate.h"
#include "../../flow/empty/e_node.h"
#include "l_bare_document.h"

namespace qor { namespace protocols { namespace yaml {

l_explicit_document::l_explicit_document(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &l_explicit_document::Run);
}

l_explicit_document::~l_explicit_document() noexcept = default;

void l_explicit_document::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<c_directives_end>(GetParser(), m_env);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //The absorbed s-l+block-node's leading s-separate: inline white,
        //then comment/break runs up to the document content or EOS.
        m_child = new_ref<s_separate>(GetParser(), m_env, 0, EContext::BLOCK_IN);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        //l-bare-document | (e-node s-l-comments): the separator left the
        //front at the document content, a marker/EOS (empty document) or
        //needs more data.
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
        m_child = new_ref<l_bare_document>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 8)
    {
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
