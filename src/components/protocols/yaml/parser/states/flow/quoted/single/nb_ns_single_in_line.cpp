// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "nb_ns_single_in_line.h"

namespace qor { namespace protocols { namespace yaml {

nb_ns_single_in_line::nb_ns_single_in_line(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), SingleQuotedFrameBase(text), m_env(env)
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

nb_ns_single_in_line::~nb_ns_single_in_line() noexcept = default;

void nb_ns_single_in_line::Run()
{
    if(QuotedRun(*m_env, false) < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
