// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "nb_double_char.h"

namespace qor { namespace protocols { namespace yaml {

nb_double_char::nb_double_char(Parser* parser, YamlEnv* env, std::string* text) :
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

nb_double_char::~nb_double_char() noexcept = default;

void nb_double_char::Run()
{
    const int r = DecodeStep(*m_env, true);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: nb-double-char expected a double-quoted character");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
