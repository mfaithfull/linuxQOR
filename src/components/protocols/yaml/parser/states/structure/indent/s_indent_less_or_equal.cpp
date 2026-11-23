// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "s_indent_less_or_equal.h"

namespace qor { namespace protocols { namespace yaml {

s_indent_less_or_equal::s_indent_less_or_equal(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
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

s_indent_less_or_equal::~s_indent_less_or_equal() noexcept = default;

void s_indent_less_or_equal::Run()
{
    YamlEnv& e = *m_env;
    if(e.Column() <= m_n)
    {
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    throw Serious("yaml grammar: s-indent-less-or-equal condition failed");
}

}}} //qor::protocols::yaml
