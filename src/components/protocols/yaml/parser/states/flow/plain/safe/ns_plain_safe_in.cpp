// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_plain_safe_in.h"
#include "../../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

ns_plain_safe_in::ns_plain_safe_in(Parser* parser, YamlEnv* env) :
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

ns_plain_safe_in::~ns_plain_safe_in() noexcept = default;

void ns_plain_safe_in::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: ns-plain-safe-in ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    const uint32_t c = e.At(0);
    if(!charclass::ns_char(c) || charclass::c_flow_indicator(c))
    {
        throw Serious("yaml grammar: ns-plain-safe-in expected a non-flow-indicator ns-char");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();   //lookahead guard: never commits
}

}}} //qor::protocols::yaml
