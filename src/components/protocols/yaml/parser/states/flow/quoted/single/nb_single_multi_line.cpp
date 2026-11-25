// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/quoted/single/nb_single_multi_line.md

#include "src/configuration/configuration.h"

#include "nb_single_multi_line.h"
#include "../../../wire.h"
#include "s_single_next_line.h"

namespace qor { namespace protocols { namespace yaml {

nb_single_multi_line::nb_single_multi_line(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), SingleQuotedFrameBase(text), m_env(env), m_n(n)
{
    WireRun(*this, &nb_single_multi_line::Run);
}

nb_single_multi_line::~nb_single_multi_line() noexcept = default;

void nb_single_multi_line::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        if(QuotedRun(e, false) < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t blanks = 0;
        const int b = PeekFlowBreak(e, m_n, blanks, false);
        if(b < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(b == 0)
        {
            //the | s-white* alternative: the text ends on this line
            CommitWhiteRunVerbatim(e, *m_text);
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        m_child = new_ref<s_single_next_line>(GetParser(), m_env, m_n, m_text);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
