// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/mapping/ns_s_flow_map_entries.md

#include "src/configuration/configuration.h"

#include "ns_s_flow_map_entries.h"
#include "../../wire.h"
#include "ns_flow_map_entry.h"

namespace qor { namespace protocols { namespace yaml {

ns_s_flow_map_entries::ns_s_flow_map_entries(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), FlowEntryChainBase(env, n, ctx, 0), m_map(map)
{
    WireRun(*this, &ns_s_flow_map_entries::Run);
}

ns_s_flow_map_entries::~ns_s_flow_map_entries() noexcept = default;

void ns_s_flow_map_entries::BuildEntryChild(Parser* parser)
{
    m_child = new_ref<ns_flow_map_entry>(parser, m_env, m_n, m_ctx, m_map);
}

void ns_s_flow_map_entries::Run()
{
    if(RunEntryChain(GetParser(), Workflow()))
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}}//qor::protocols::yaml
