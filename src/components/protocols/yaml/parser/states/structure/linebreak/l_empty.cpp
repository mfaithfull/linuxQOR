// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "l_empty.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

l_empty::l_empty(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

l_empty::~l_empty() noexcept = default;

void l_empty::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        for(;;)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: l-empty ran out of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(charclass::s_space(e.At(0)))
            {
                e.Commit(1);
                ++m_spaces;
                continue;
            }
            m_phase = 1;
            break;
        }
    }
    if(m_phase == 1)
    {
        const bool flow = m_ctx == EContext::FLOW_OUT || m_ctx == EContext::FLOW_IN;
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: l-empty ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(charclass::s_tab(e.At(0)))
        {
            //Only the s-line-prefix branch reaches a blank line through white:
            //s-indent(n) then s-separate-in-line, so n spaces must precede.
            if(!flow || m_spaces < m_n)
            {
                throw Serious("yaml grammar: l-empty tab outside line prefix");
            }
            e.Commit(1);
            ConsumeWhiteRun(e);
            m_phase = 2;
        }
        else if(m_spaces > m_n && !flow)
        {
            throw Serious("yaml grammar: l-empty over-indented blank line");
        }
        else
        {
            m_phase = 2;
        }
    }
    if(m_phase == 2)
    {
        const int len = e.BreakLenAt(0);
        if(len < 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: l-empty ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(len == 0)
        {
            throw Serious("yaml grammar: l-empty expected a line break");
        }
        e.Commit(static_cast<size_t>(len));
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
    }
}

}}} //qor::protocols::yaml
