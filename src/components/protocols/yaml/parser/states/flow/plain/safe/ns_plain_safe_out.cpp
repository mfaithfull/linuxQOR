// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_plain_safe_out.h"
#include "../../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

ns_plain_safe_out::ns_plain_safe_out(Parser* parser, YamlEnv* env) :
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

ns_plain_safe_out::~ns_plain_safe_out() noexcept = default;

void ns_plain_safe_out::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: ns-plain-safe-out ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::ns_char(e.At(0)))
    {
        throw Serious("yaml grammar: ns-plain-safe-out expected an ns-char");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();   //lookahead guard: never commits
}

}}} //qor::protocols::yaml
