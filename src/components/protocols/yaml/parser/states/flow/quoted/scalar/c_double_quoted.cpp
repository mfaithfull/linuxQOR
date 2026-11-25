// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/quoted/scalar/c_double_quoted.md

#include "src/configuration/configuration.h"

#include "c_double_quoted.h"
#include "../../../wire.h"
#include "../double/nb_double_one_line.h"
#include "../double/nb_double_multi_line.h"

namespace qor { namespace protocols { namespace yaml {

c_double_quoted::c_double_quoted(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), QuotedScalarBase(env, n, ctx, 0x22, "c-double-quoted", "double", model::yaml::ScalarStyle::double_)
{
    WireRun(*this, &c_double_quoted::Run);
}

c_double_quoted::~c_double_quoted() noexcept = default;

void c_double_quoted::BuildBodyChild(Parser* parser)
{
    if(m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
    {
        m_child = new_ref<nb_double_one_line>(parser, m_env, &m_text);
    }
    else
    {
        m_child = new_ref<nb_double_multi_line>(parser, m_env, m_n, &m_text);
    }
}

void c_double_quoted::Run()
{
    if(RunQuotedScalar(GetParser(), Workflow()))
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
