// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_directive_parameter.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//---- ns-directive-parameter ----

ns_directive_parameter::ns_directive_parameter(Parser* parser, YamlEnv* env) :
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

ns_directive_parameter::~ns_directive_parameter() noexcept = default;

void ns_directive_parameter::Run()
{
    YamlEnv& e = *m_env;
    const size_t k = RunLenAt(e, 0, charclass::ns_char);
    if(k == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(k == 0)
    {
        throw Serious("yaml grammar: ns-directive-parameter expected an ns-char");
    }
    e.Commit(k);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
