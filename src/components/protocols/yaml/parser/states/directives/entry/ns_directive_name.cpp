// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_directive_name.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//---- ns-directive-name ----

ns_directive_name::ns_directive_name(Parser* parser, YamlEnv* env) :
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

ns_directive_name::~ns_directive_name() noexcept = default;

void ns_directive_name::Run()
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
        throw Serious("yaml grammar: ns-directive-name expected an ns-char");
    }
    e.Commit(k);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
