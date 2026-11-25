// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/quoted/quoted_scalar_base.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "quoted_scalar_base.h"

namespace qor { namespace protocols { namespace yaml {

QuotedScalarBase::QuotedScalarBase(YamlEnv* env, size_t n, EContext ctx, uint32_t quote, const char* label, const char* kind, model::yaml::ScalarStyle style) :
    m_env(env), m_n(n), m_ctx(ctx), m_quote(quote), m_label(label), m_kind(kind), m_style(style)
{
}

bool QuotedScalarBase::RunQuotedScalar(Parser* parser, Fastflow* wf)
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious(std::string("yaml grammar: ") + m_label + " ran out of input");
            }
            return true;
        }
        if(e.At(0) != m_quote)
        {
            throw Serious(std::string("yaml grammar: ") + m_label + " expected an opening " + m_kind + " quote");
        }
        e.Commit(1);
        m_text.clear();
        BuildBodyChild(parser);
        m_phase = 1;
        wf->PushStep(m_child.AsRef<fastflow::Step>());
        return true;
    }
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious(std::string("yaml grammar: unclosed ") + m_kind + "-quoted scalar at end of input");
        }
        return true;
    }
    if(e.At(0) != m_quote)
    {
        throw Serious(std::string("yaml grammar: ") + m_label + " expected a closing " + m_kind + " quote");
    }
    e.Commit(1);
    //String node, applied through the env's pending property (anchor/tag,
    //D8) onto the open container; the container is not popped (D4).
    m_env->AttachCompleted(m_env->MakeString(m_text, m_style));
    return false;
}

}}} //qor::protocols::yaml
