// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/structure/indent/s_indent_less_than.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "s_indent_less_than.h"
#include "../../wire.h"

namespace qor { namespace protocols { namespace yaml {

s_indent_less_than::s_indent_less_than(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
{
    WireRun(*this, &s_indent_less_than::Run);
}

s_indent_less_than::~s_indent_less_than() noexcept = default;

void s_indent_less_than::Run()
{
    YamlEnv& e = *m_env;
    if(e.Column() < m_n)
    {
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    throw Serious("yaml grammar: s-indent-less-than condition failed");
}

}}} //qor::protocols::yaml
