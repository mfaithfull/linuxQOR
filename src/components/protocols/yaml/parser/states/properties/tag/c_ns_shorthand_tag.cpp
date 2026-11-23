// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_ns_shorthand_tag.h"

namespace qor { namespace protocols { namespace yaml {

//---- c-ns-shorthand-tag ----

c_ns_shorthand_tag::c_ns_shorthand_tag(Parser* parser, YamlEnv* env) :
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

c_ns_shorthand_tag::~c_ns_shorthand_tag() noexcept = default;

void c_ns_shorthand_tag::Run()
{
    YamlEnv& e = *m_env;
    std::string tag;
    const size_t len = ShorthandTagAt(e, 0, tag);
    if(len == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(len == 0)
    {
        throw Serious("yaml grammar: c-ns-shorthand-tag expected a tag handle and a nonempty suffix");
    }
    e.Commit(len);
    m_env->m_props.m_tag = tag;
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
