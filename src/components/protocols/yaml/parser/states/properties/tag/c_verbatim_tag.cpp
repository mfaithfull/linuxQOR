// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_verbatim_tag.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//---- c-verbatim-tag ----

c_verbatim_tag::c_verbatim_tag(Parser* parser, YamlEnv* env) :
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

c_verbatim_tag::~c_verbatim_tag() noexcept = default;

void c_verbatim_tag::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(2);
    if(e.ViewSize() < 2)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-verbatim-tag ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(0) != 0x21 || e.At(1) != 0x3C)       //'!' '<'
    {
        throw Serious("yaml grammar: c-verbatim-tag expected '!<'");
    }
    const size_t uri = RunLenAt(e, 2, charclass::ns_uri_char);
    if(uri == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(uri == 0)
    {
        throw Serious("yaml grammar: c-verbatim-tag expected a nonempty URI");
    }
    e.Ensure(2 + uri + 1);
    if(e.ViewSize() < 2 + uri + 1)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-verbatim-tag ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(2 + uri) != 0x3E)       //'>'
    {
        throw Serious("yaml grammar: c-verbatim-tag expected closing '>'");
    }
    std::string text;
    for(size_t i = 0; i < uri; ++i)
    {
        YamlEnv::AppendUTF8(text, e.At(2 + i));
    }
    e.Commit(2 + uri + 1);
    m_env->m_props.m_tag = text;
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
