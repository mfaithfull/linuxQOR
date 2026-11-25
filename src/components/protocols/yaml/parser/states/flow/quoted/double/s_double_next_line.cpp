// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/quoted/double/s_double_next_line.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "s_double_next_line.h"
#include "../../../wire.h"
#include "nb_ns_double_in_line.h"
#include "s_double_break.h"

namespace qor { namespace protocols { namespace yaml {

s_double_next_line::s_double_next_line(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), DoubleEscapeFrameBase(text), m_env(env), m_n(n)
{
    WireRun(*this, &s_double_next_line::Run);
}

s_double_next_line::~s_double_next_line() noexcept = default;

void s_double_next_line::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<s_double_break>(GetParser(), m_env, m_n, m_text);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        const int s = StartsDoubleChar(e, 0, false);
        if(s < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(s == 0)
        {
            //the optional group is absent: the break ended the text
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        const int r = DecodeStep(e, false);
        if(r < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(r == 0)
        {
            throw Serious("yaml grammar: s-double-next-line expected a double-quoted character");
        }
        m_child = new_ref<nb_ns_double_in_line>(GetParser(), m_env, m_text);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 2: the in-line run completed
    size_t blanks = 0;
    const int b = PeekFlowBreak(e, m_n, blanks, true);
    if(b < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(b == 0)
    {
        //the | s-white* alternative: trailing inline white is preserved
        CommitWhiteRunVerbatim(e, *m_text);
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    //the right-recursive s-double-next-line alternative: same parameters and
    //accumulator, taken by looping instead of pushing another frame
    m_child = new_ref<s_double_break>(GetParser(), m_env, m_n, m_text);
    m_phase = 1;
    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
    m_result.code = Result::MORE_DATA;
}

}}} //qor::protocols::yaml
