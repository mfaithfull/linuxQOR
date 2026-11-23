// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_reserved_directive.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//---- ns-reserved-directive ----

ns_reserved_directive::ns_reserved_directive(Parser* parser, YamlEnv* env) :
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

ns_reserved_directive::~ns_reserved_directive() noexcept = default;

void ns_reserved_directive::Run()
{
    YamlEnv& e = *m_env;
    size_t total = RunLenAt(e, 0, charclass::ns_char);
    if(total == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(total == 0)
    {
        throw Serious("yaml grammar: ns-reserved-directive expected a directive name");
    }
    for(;;)
    {
        const size_t ws = RunLenAt(e, total, charclass::s_white);
        if(ws == SIZE_MAX)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(ws == 0)
        {
            break;
        }
        const size_t p = RunLenAt(e, total + ws, charclass::ns_char);
        if(p == SIZE_MAX)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(p == 0)
        {
            break;      //trailing white belongs to s-l-comments
        }
        total += ws + p;
    }
    e.Commit(total);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
