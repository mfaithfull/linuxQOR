// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/structure/separator/s_separate_in_line.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "s_separate_in_line.h"
#include "../../wire.h"

namespace qor { namespace protocols { namespace yaml {

s_separate_in_line::s_separate_in_line(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &s_separate_in_line::Run);
}

s_separate_in_line::~s_separate_in_line() noexcept = default;

void s_separate_in_line::Run()
{
    YamlEnv& e = *m_env;
    const size_t k = WsRunLen(e);
    if(k == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(k == 0 && e.Column() != 0)
    {
        throw Serious("yaml grammar: s-separate-in-line expected inline white");
    }
    e.Commit(k);    //k == 0 at line start is the <start-of-line> alternative
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
