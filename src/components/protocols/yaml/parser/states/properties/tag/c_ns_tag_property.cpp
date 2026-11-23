// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_ns_tag_property.h"

namespace qor { namespace protocols { namespace yaml {

//---- c-ns-tag-property ----

c_ns_tag_property::c_ns_tag_property(Parser* parser, YamlEnv* env) :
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

c_ns_tag_property::~c_ns_tag_property() noexcept = default;

void c_ns_tag_property::Run()
{
    YamlEnv& e = *m_env;
    std::string tag;
    const size_t len = PeekTagAt(e, 0, tag);
    if(len == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(len == 0)
    {
        throw Serious("yaml grammar: c-ns-tag-property expected a tag");
    }
    e.Commit(len);
    m_env->m_props.m_tag = tag;
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
