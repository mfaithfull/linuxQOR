// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/document/affix/l_document_suffix.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "l_document_suffix.h"
#include "../../wire.h"
#include "../../structure/comment/s_l_comments.h"

namespace qor { namespace protocols { namespace yaml {

l_document_suffix::l_document_suffix(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &l_document_suffix::Run);
}

l_document_suffix::~l_document_suffix() noexcept = default;

void l_document_suffix::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //c-document-end: this class is pushed only where the suffix is
        //required, so a non-marker front is the caller's bug or invalid
        //input (latch, D7).
        const int marker = DotsMarkerAt(e);
        if(marker < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(marker != 1)
        {
            throw Serious("yaml grammar: l-document-suffix expected '...'");
        }
        e.Commit(3);
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //s-l-comments done: the front is a content line start, a marker line
    //or EOS.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
