// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/structure/linebreak/b_as_space.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "b_as_space.h"
#include "../../wire.h"

namespace qor { namespace protocols { namespace yaml {

b_as_space::b_as_space(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &b_as_space::Run);
}

b_as_space::~b_as_space() noexcept = default;

void b_as_space::Run()
{
    YamlEnv& e = *m_env;
    const int len = e.BreakLenAt(0);
    if(len < 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: b-as-space ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(len == 0)
    {
        throw Serious("yaml grammar: b-as-space expected a line break");
    }
    e.Commit(static_cast<size_t>(len));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
