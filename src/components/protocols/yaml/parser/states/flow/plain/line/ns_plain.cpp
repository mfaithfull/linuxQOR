// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/plain/line/ns_plain.md

#include "src/configuration/configuration.h"

#include "ns_plain.h"
#include "../../../wire.h"
#include "ns_plain_one_line.h"
#include "ns_plain_multi_line.h"

namespace qor { namespace protocols { namespace yaml {

ns_plain::ns_plain(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    WireRun(*this, &ns_plain::Run);
}

ns_plain::~ns_plain() noexcept = default;

void ns_plain::Run()
{
    if(m_phase == 0)
    {
        m_prevNs = false;
        m_text.clear();
        if(m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
        {
            m_child = new_ref<ns_plain_one_line>(GetParser(), m_env, m_ctx, &m_text, &m_prevNs);
        }
        else
        {
            m_child = new_ref<ns_plain_multi_line>(GetParser(), m_env, m_n, m_ctx, &m_text, &m_prevNs);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //The body is complete: resolve the text as a core-schema scalar
    //(null/true/false/int/float, else string) and attach it through the
    //open container, applying the env's pending anchor/tag (D8); the
    //container is not popped (D4).
    m_env->AttachCompleted(m_env->ResolveScalar(m_text, m_env->m_props.m_tag, model::yaml::ScalarStyle::plain));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
