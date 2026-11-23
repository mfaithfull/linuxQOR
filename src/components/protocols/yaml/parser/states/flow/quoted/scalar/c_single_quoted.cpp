// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_single_quoted.h"
#include "../single/nb_single_one_line.h"
#include "../single/nb_single_multi_line.h"

namespace qor { namespace protocols { namespace yaml {

c_single_quoted::c_single_quoted(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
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

c_single_quoted::~c_single_quoted() noexcept = default;

void c_single_quoted::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: c-single-quoted ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) != 0x27)
        {
            throw Serious("yaml grammar: c-single-quoted expected an opening single quote");
        }
        e.Commit(1);
        m_text.clear();
        if(m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
        {
            m_child = new_ref<nb_single_one_line>(GetParser(), m_env, &m_text);
        }
        else
        {
            m_child = new_ref<nb_single_multi_line>(GetParser(), m_env, m_n, &m_text);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: unclosed single-quoted scalar at end of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(0) != 0x27)
    {
        throw Serious("yaml grammar: c-single-quoted expected a closing single quote");
    }
    e.Commit(1);
    //String node, applied through the env's pending property (anchor/tag,
    //D8) onto the slot the parent pushed; the slot is not popped (D4).
    m_env->AttachCompleted(m_env->MakeString(m_text));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
