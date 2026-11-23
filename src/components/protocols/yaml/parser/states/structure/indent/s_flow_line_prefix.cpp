// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "s_flow_line_prefix.h"

namespace qor { namespace protocols { namespace yaml {

s_flow_line_prefix::s_flow_line_prefix(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), CharRunProbeBase(), ExactSpaceRunBase(n), m_env(env)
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

s_flow_line_prefix::~s_flow_line_prefix() noexcept = default;

void s_flow_line_prefix::Run()
{
    YamlEnv& e = *m_env;
    if(ConsumeExactSpaces(e, "s-flow-line-prefix") == 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    ConsumeWhiteRun(e);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
