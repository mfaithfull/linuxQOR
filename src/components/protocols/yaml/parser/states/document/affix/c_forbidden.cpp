// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_forbidden.h"

namespace qor { namespace protocols { namespace yaml {

c_forbidden::c_forbidden(Parser* parser, YamlEnv* env) :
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

c_forbidden::~c_forbidden() noexcept = default;

void c_forbidden::Run()
{
    YamlEnv& e = *m_env;
    //Called at a content-line start inside node content: a complete
    //document marker there is c-forbidden content (D7 latch); anything
    //else passes without consuming.
    const int dash = e.AtDocMarker();
    if(dash < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    const int dots = DotsMarkerAt(e);
    if(dots < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(dash == 1 || dots == 1)
    {
        throw Serious("yaml grammar: c-forbidden document marker inside content");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
