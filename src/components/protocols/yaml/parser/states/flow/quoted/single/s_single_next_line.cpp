// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/quoted/single/s_single_next_line.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "s_single_next_line.h"
#include "../../../wire.h"
#include "nb_ns_single_in_line.h"
#include "../../../structure/linebreak/s_flow_folded.h"

namespace qor { namespace protocols { namespace yaml {

s_single_next_line::s_single_next_line(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), SingleQuotedFrameBase(text), m_env(env), m_n(n)
{
    WireRun(*this, &s_single_next_line::Run);
}

s_single_next_line::~s_single_next_line() noexcept = default;

void s_single_next_line::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        const int b = PeekFlowBreak(e, m_n, m_blanks, false);
        if(b < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(b == 0)
        {
            throw Serious("yaml grammar: s-single-next-line expected a line break");
        }
        m_child = new_ref<s_flow_folded>(GetParser(), m_env, m_n);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //The s-flow-folded production consumed the break and line prefix; the
    //fold text is contributed here.
    AppendFoldText(m_blanks);
    m_blanks = 0;
    if(m_phase == 1)
    {
        const int s = StartsSingleChar(e, 0, false);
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
        const int r = TrySingleChar(e, *m_text, false);
        if(r < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(r == 0)
        {
            throw Serious("yaml grammar: s-single-next-line expected a single-quoted character");
        }
        m_child = new_ref<nb_ns_single_in_line>(GetParser(), m_env, m_text);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 2: the in-line run completed
    size_t blanks = 0;
    const int b = PeekFlowBreak(e, m_n, blanks, false);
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
    //the right-recursive s-single-next-line alternative: same parameters and
    //accumulator, taken by looping instead of pushing another frame
    m_blanks = blanks;
    m_child = new_ref<s_flow_folded>(GetParser(), m_env, m_n);
    m_phase = 1;
    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
    m_result.code = Result::MORE_DATA;
}

}}} //qor::protocols::yaml
