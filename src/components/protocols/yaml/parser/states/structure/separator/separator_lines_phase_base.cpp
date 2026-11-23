// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "separator_lines_phase_base.h"

namespace qor { namespace protocols { namespace yaml {

int SeparatorLinesPhaseBase::SeparateLinesPhase(YamlEnv& e)
{
    for(;;)
    {
        if(m_phase == 0)
        {
            size_t len = 0, ws = 0;
            const int r = CommentLineUnit(e, len, ws);
            if(r < 0)
            {
                return 0;
            }
            if(r == 1)
            {
                e.Commit(len);      //s-b-comment first unit
                m_phase = 1;
                continue;
            }
            //no comment or blank line here: choose by position
            if(ws >= 1)
            {
                e.Commit(ws);       //s-separate-in-line branch
                return 1;
            }
            if(e.Column() == 0)
            {
                m_phase = 2;        //start-of-line, then line prefix
                continue;
            }
            throw Serious("yaml grammar: s-separate-lines matched neither branch");
        }
        if(m_phase == 1)
        {
            //l-comment* greedy continuation, stopping before content
            for(;;)
            {
                size_t len = 0, ws = 0;
                const int r = CommentLineUnit(e, len, ws);
                if(r < 0)
                {
                    return 0;
                }
                if(r == 0 || len == 0)
                {
                    break;
                }
                e.Commit(len);
            }
            m_phase = 2;
        }
        if(m_phase == 2)
        {
            //s-flow-line-prefix(n): exactly n spaces then optional white
            if(ConsumeExactSpaces(e, "s-separate-lines") == 0)
            {
                return 0;
            }
            ConsumeWhiteRun(e);
            return 1;
        }
    }
}

}}} //qor::protocols::yaml
