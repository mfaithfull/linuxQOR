// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/structure/linebreak/b_l_folded.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "b_l_folded.h"
#include "../../wire.h"

namespace qor { namespace protocols { namespace yaml {

b_l_folded::b_l_folded(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    WireRun(*this, &b_l_folded::Run);
}

b_l_folded::~b_l_folded() noexcept = default;

void b_l_folded::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        const int len = e.BreakLenAt(0);
        if(len < 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: b-l-folded ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(len == 0)
        {
            throw Serious("yaml grammar: b-l-folded expected a line break");
        }
        e.Commit(static_cast<size_t>(len));
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        //The trimmed branch extends greedily while complete blank lines
        //follow; stopping with none consumed past the break is b-as-space.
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
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
    }
}

}}} //qor::protocols::yaml
