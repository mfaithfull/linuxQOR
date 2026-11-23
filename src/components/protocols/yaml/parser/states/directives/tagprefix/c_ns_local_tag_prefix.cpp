// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_ns_local_tag_prefix.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//---- c-ns-local-tag-prefix ----

c_ns_local_tag_prefix::c_ns_local_tag_prefix(Parser* parser, YamlEnv* env) :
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

c_ns_local_tag_prefix::~c_ns_local_tag_prefix() noexcept = default;

void c_ns_local_tag_prefix::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-ns-local-tag-prefix ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::c_tag(e.At(0)))
    {
        throw Serious("yaml grammar: c-ns-local-tag-prefix expected '!'");
    }
    const size_t uri = RunLenAt(e, 1, charclass::ns_uri_char);
    if(uri == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    e.Commit(1 + uri);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
