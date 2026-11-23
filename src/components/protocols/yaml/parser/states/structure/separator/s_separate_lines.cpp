// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "s_separate_lines.h"

namespace qor { namespace protocols { namespace yaml {

s_separate_lines::s_separate_lines(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), SeparatorLinesPhaseBase(n), m_env(env)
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

s_separate_lines::~s_separate_lines() noexcept = default;

void s_separate_lines::Run()
{
    YamlEnv& e = *m_env;
    const int r = SeparateLinesPhase(e);
    if(r == 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
