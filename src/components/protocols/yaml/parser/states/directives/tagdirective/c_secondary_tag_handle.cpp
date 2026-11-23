// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_secondary_tag_handle.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//---- c-secondary-tag-handle ----

c_secondary_tag_handle::c_secondary_tag_handle(Parser* parser, YamlEnv* env) :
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

c_secondary_tag_handle::~c_secondary_tag_handle() noexcept = default;

void c_secondary_tag_handle::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(2);
    if(e.ViewSize() < 2)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-secondary-tag-handle ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::c_tag(e.At(0)) || !charclass::c_tag(e.At(1)))
    {
        throw Serious("yaml grammar: c-secondary-tag-handle expected '!!'");
    }
    e.Commit(2);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
