// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_tag_handle.h"

namespace qor { namespace protocols { namespace yaml {

//---- c-tag-handle ----

c_tag_handle::c_tag_handle(Parser* parser, YamlEnv* env) :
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

c_tag_handle::~c_tag_handle() noexcept = default;

void c_tag_handle::Run()
{
    YamlEnv& e = *m_env;
    size_t len = 0;
    const int r = TagHandleAt(e, 0, len, m_kind);
    if(r < 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-tag-handle ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: c-tag-handle expected '!' to open the tag handle");
    }
    e.Commit(len);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
