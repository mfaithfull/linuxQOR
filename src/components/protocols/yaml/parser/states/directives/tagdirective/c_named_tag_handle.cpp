// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_named_tag_handle.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//---- c-named-tag-handle ----

c_named_tag_handle::c_named_tag_handle(Parser* parser, YamlEnv* env) :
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

c_named_tag_handle::~c_named_tag_handle() noexcept = default;

void c_named_tag_handle::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-named-tag-handle ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::c_tag(e.At(0)))
    {
        throw Serious("yaml grammar: c-named-tag-handle expected '!'");
    }
    const size_t w = RunLenAt(e, 1, charclass::ns_word_char);
    if(w == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(w == 0)
    {
        throw Serious("yaml grammar: c-named-tag-handle expected a word-char name");
    }
    e.Ensure(w + 2);
    if(e.ViewSize() < w + 2)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-named-tag-handle ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::c_tag(e.At(1 + w)))
    {
        throw Serious("yaml grammar: c-named-tag-handle expected closing '!'");
    }
    e.Commit(w + 2);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
