// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/mapping/c_flow_mapping.md

#include "src/configuration/configuration.h"

#include "c_flow_mapping.h"
#include "../../wire.h"
#include "ns_s_flow_map_entries.h"

namespace qor { namespace protocols { namespace yaml {

c_flow_mapping::c_flow_mapping(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), FlowCollectionFrameBase(env, n, ctx, 0)
{
    WireRun(*this, &c_flow_mapping::Run);
}

c_flow_mapping::~c_flow_mapping() noexcept = default;

void c_flow_mapping::BuildEntriesChild(Parser* parser)
{
    //The grammar's inner context: FLOW-IN for the line-crossing outer
    //contexts, FLOW-KEY for the key contexts.
    const EContext inner = (m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
        ? EContext::FLOW_KEY : EContext::FLOW_IN;
    m_child = new_ref<ns_s_flow_map_entries>(parser, m_env, m_n, inner, m_map);
}

void c_flow_mapping::Run()
{
    if(RunCollectionFrame(GetParser(), Workflow()))
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}}//qor::protocols::yaml
