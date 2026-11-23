// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_non_specific_tag.h"

namespace qor { namespace protocols { namespace yaml {

//---- c-non-specific-tag ----

c_non_specific_tag::c_non_specific_tag(Parser* parser, YamlEnv* env) :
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

c_non_specific_tag::~c_non_specific_tag() noexcept = default;

void c_non_specific_tag::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-non-specific-tag ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(0) != 0x21)       //'!'
    {
        throw Serious("yaml grammar: c-non-specific-tag expected '!'");
    }
    e.Commit(1);
    m_env->m_props.m_tag = "!";
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
