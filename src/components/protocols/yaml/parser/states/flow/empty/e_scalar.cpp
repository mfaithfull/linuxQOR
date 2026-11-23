// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "e_scalar.h"

namespace qor { namespace protocols { namespace yaml {

e_scalar::e_scalar(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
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

e_scalar::~e_scalar() noexcept = default;

void e_scalar::Run()
{
    m_env->AttachCompleted(m_env->MakeNull());
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
