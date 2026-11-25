// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/quoted/double/s_double_break.md

#include "src/configuration/configuration.h"

#include "s_double_break.h"
#include "../../../wire.h"
#include "../../../structure/linebreak/s_flow_folded.h"
#include "../escape/s_double_escaped.h"

namespace qor { namespace protocols { namespace yaml {

s_double_break::s_double_break(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env), m_n(n)
{
    WireRun(*this, &s_double_break::Run);
}

s_double_break::~s_double_break() noexcept = default;

void s_double_break::Run()
{
    if(m_phase == 0)
    {
        const int b = PeekFlowBreak(*m_env, m_n, m_blanks, true);
        if(b < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(b == 0)
        {
            throw Serious("yaml grammar: s-double-break expected a line break");
        }
        m_branch = b;
        if(b == 1)
        {
            m_child = new_ref<s_double_escaped>(GetParser(), m_env, m_n);
        }
        else
        {
            m_child = new_ref<s_flow_folded>(GetParser(), m_env, m_n);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //The escaped branch contributes nothing; a single plain break folds to
    //one space, and each additional blank line folds to one line feed.
    if(m_branch == 2)
    {
        AppendFoldText(m_blanks);
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
