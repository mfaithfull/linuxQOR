// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_primary_tag_handle.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//---- c-primary-tag-handle ----

c_primary_tag_handle::c_primary_tag_handle(Parser* parser, YamlEnv* env) :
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

c_primary_tag_handle::~c_primary_tag_handle() noexcept = default;

void c_primary_tag_handle::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-primary-tag-handle ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::c_tag(e.At(0)))
    {
        throw Serious("yaml grammar: c-primary-tag-handle expected '!'");
    }
    e.Commit(1);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
