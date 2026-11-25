// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/quoted/escape/s_double_escaped.md

#include "src/configuration/configuration.h"

#include "s_double_escaped.h"
#include "../../../wire.h"
#include "../../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

s_double_escaped::s_double_escaped(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
{
    WireRun(*this, &s_double_escaped::Run);
}

s_double_escaped::~s_double_escaped() noexcept = default;

void s_double_escaped::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //s-white* before the backslash
        for(;;)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                break;
            }
            if(!charclass::s_white(e.At(0)))
            {
                break;
            }
            e.Commit(1);
        }
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: s-double-escaped expected an escape at end of line");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) != 0x5C)
        {
            throw Serious("yaml grammar: s-double-escaped expected an escaped line break");
        }
        e.Commit(1);
        m_phase = 2;
    }
    if(m_phase == 2)
    {
        const int brk = e.BreakLenAt(0);
        if(brk < 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: s-double-escaped expected a line break");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(brk == 0)
        {
            throw Serious("yaml grammar: s-double-escaped expected a line break after the escape");
        }
        e.Commit(static_cast<size_t>(brk));
        m_phase = 3;
    }
    if(m_phase == 3)
    {
        //l-empty(n,FLOW-IN)*
        for(;;)
        {
            const int r = CommitBlankLines(e, m_n);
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
        m_phase = 4;
    }
    if(m_phase == 4)
    {
        //s-flow-line-prefix(n): exactly n spaces, then optional inline white
        for(size_t i = 0; i < m_n; ++i)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: s-double-escaped ran out of input in the line prefix");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(!charclass::s_space(e.At(0)))
            {
                throw Serious("yaml grammar: s-double-escaped continuation line is under-indented");
            }
            e.Commit(1);
        }
        for(;;)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                break;
            }
            if(!charclass::s_white(e.At(0)))
            {
                break;
            }
            e.Commit(1);
        }
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
