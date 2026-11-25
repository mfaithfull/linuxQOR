// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/sequence/in_flow.md

#include "src/configuration/configuration.h"

#include "in_flow.h"
#include "../../wire.h"
#include "ns_s_flow_seq_entries.h"

namespace qor { namespace protocols { namespace yaml {

in_flow::in_flow(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    WireRun(*this, &in_flow::Run);
}

in_flow::~in_flow() noexcept = default;

void in_flow::Run()
{
    if(m_phase == 0)
    {
        //The grammar's inner context: FLOW-IN for the line-crossing outer
        //contexts, FLOW-KEY for the key contexts.
        const EContext inner = (m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
            ? EContext::FLOW_KEY : EContext::FLOW_IN;
        m_child = new_ref<ns_s_flow_seq_entries>(GetParser(), m_env, m_n, inner);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
