// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "s_line_prefix.h"

namespace qor { namespace protocols { namespace yaml {

s_line_prefix::s_line_prefix(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), CharRunProbeBase(), ExactSpaceRunBase(n), m_env(env), m_ctx(ctx)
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

s_line_prefix::~s_line_prefix() noexcept = default;

void s_line_prefix::Run()
{
    YamlEnv& e = *m_env;
    if(ConsumeExactSpaces(e, "s-line-prefix") == 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_ctx == EContext::FLOW_OUT || m_ctx == EContext::FLOW_IN)
    {
        ConsumeWhiteRun(e);
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
