// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "nb_single_char.h"

namespace qor { namespace protocols { namespace yaml {

nb_single_char::nb_single_char(Parser* parser, YamlEnv* env, std::string* text) :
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

nb_single_char::~nb_single_char() noexcept = default;

void nb_single_char::Run()
{
    const int r = TrySingleChar(*m_env, *m_text, true);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: nb-single-char expected a single-quoted character");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
