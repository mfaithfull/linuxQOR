// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "c_quoted_quote.h"

namespace qor { namespace protocols { namespace yaml {

c_quoted_quote::c_quoted_quote(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env)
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

c_quoted_quote::~c_quoted_quote() noexcept = default;

void c_quoted_quote::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(2);
    if(e.ViewSize() < 2)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-quoted-quote ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(0) != 0x27 || e.At(1) != 0x27)
    {
        throw Serious("yaml grammar: c-quoted-quote expected a doubled single quote");
    }
    e.Commit(2);
    m_text->push_back('\'');
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
