// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/structure/linebreak/s_flow_folded.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "s_flow_folded.h"
#include "../../wire.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

s_flow_folded::s_flow_folded(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), CharRunProbeBase(), BlankLineProbeBase(), ExactSpaceRunBase(n), m_env(env)
{
    WireRun(*this, &s_flow_folded::Run);
}

s_flow_folded::~s_flow_folded() noexcept = default;

void s_flow_folded::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //s-separate-in-line? is consumed only when it ends at a break; the
        //b-l-folded that follows demands a break at the end of the run.
        size_t scan = 0;
        for(;;)
        {
            e.Ensure(scan + 1);
            if(e.ViewSize() < scan + 1)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: s-flow-folded ran out of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            const uint32_t c = e.At(scan);
            if(charclass::s_white(c))
            {
                ++scan;
                continue;
            }
            int brk = 0;
            if(charclass::b_line_feed(c))
            {
                brk = 1;
            }
            else if(charclass::b_carriage_return(c))
            {
                e.Ensure(scan + 2);
                if(e.ViewSize() < scan + 2)
                {
                    if(!e.AtEnd())
                    {
                        m_result.code = Result::MORE_DATA;
                        return;
                    }
                    brk = 1;
                }
                else
                {
                    brk = e.At(scan + 1) == 0x0A ? 2 : 1;
                }
            }
            else
            {
                throw Serious("yaml grammar: s-flow-folded expected a line break");
            }
            e.Commit(scan + static_cast<size_t>(brk));
            m_phase = 1;
            break;
        }
    }
    if(m_phase == 1)
    {
        for(;;)
        {
            const int r = ConsumeBlankLines(e, m_n, EContext::FLOW_IN, m_blanks);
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
        m_phase = 2;
    }
    if(m_phase == 2)
    {
        //s-flow-line-prefix(n): exactly n spaces then optional inline white.
        if(ConsumeExactSpaces(e, "s-flow-folded") == 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        ConsumeWhiteRun(e);
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
    }
}

}}} //qor::protocols::yaml
