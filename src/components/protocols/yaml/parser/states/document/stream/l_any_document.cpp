// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/document/stream/l_any_document.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "l_any_document.h"
#include "../../wire.h"
#include "l_bare_document.h"
#include "l_explicit_document.h"
#include "l_directive_document.h"

namespace qor { namespace protocols { namespace yaml {

l_any_document::l_any_document(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &l_any_document::Run);
}

l_any_document::~l_any_document() noexcept = default;

void l_any_document::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //D2 dispatch: '%' followed by directive-name content selects the
        //directive document ('% x' is a plain scalar, not a directive);
        //a directives-end marker the explicit document; else bare.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                m_child = new_ref<l_bare_document>(GetParser(), m_env);
                m_phase = 9;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == '%' /*c-directive*/)
        {
            e.Ensure(2);
            if(e.ViewSize() < 2)
            {
                if(e.AtEnd())
                {
                    //'%': directive name cannot end at EOS, but a lone
                    //leading '%' is plain content.
                    m_child = new_ref<l_bare_document>(GetParser(), m_env);
                    m_phase = 9;
                    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            const uint32_t nxt = e.At(1);
            if(YamlEnv::IsSpace(nxt) || YamlEnv::IsEol(nxt))
            {
                m_child = new_ref<l_bare_document>(GetParser(), m_env);
            }
            else
            {
                m_child = new_ref<l_directive_document>(GetParser(), m_env);
            }
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        const int marker = e.AtDocMarker();
        if(marker < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(marker == 1)
        {
            m_child = new_ref<l_explicit_document>(GetParser(), m_env);
        }
        else
        {
            m_child = new_ref<l_bare_document>(GetParser(), m_env);
        }
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 9: the document child completed.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
