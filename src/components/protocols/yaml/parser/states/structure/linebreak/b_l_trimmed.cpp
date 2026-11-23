// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "b_l_trimmed.h"

namespace qor { namespace protocols { namespace yaml {

b_l_trimmed::b_l_trimmed(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

b_l_trimmed::~b_l_trimmed() noexcept = default;

void b_l_trimmed::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        const int len = e.BreakLenAt(0);
        if(len < 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: b-l-trimmed ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(len == 0)
        {
            throw Serious("yaml grammar: b-l-trimmed expected a line break");
        }
        e.Commit(static_cast<size_t>(len));
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        for(;;)
        {
            const int r = ConsumeBlankLines(e, m_n, m_ctx, m_blanks);
            if(r == 1)
            {
                continue;
            }
            if(r < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            break;
        }
        if(m_blanks == 0)
        {
            throw Serious("yaml grammar: b-l-trimmed requires a blank line");
        }
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
    }
}

}}} //qor::protocols::yaml
