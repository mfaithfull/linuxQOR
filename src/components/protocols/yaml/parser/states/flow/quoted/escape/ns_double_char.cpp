// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "ns_double_char.h"

namespace qor { namespace protocols { namespace yaml {

ns_double_char::ns_double_char(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), DoubleEscapeFrameBase(text), m_env(env)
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

ns_double_char::~ns_double_char() noexcept = default;

void ns_double_char::Run()
{
    const int r = DecodeStep(*m_env, false);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: ns-double-char expected a non-space double-quoted character");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
