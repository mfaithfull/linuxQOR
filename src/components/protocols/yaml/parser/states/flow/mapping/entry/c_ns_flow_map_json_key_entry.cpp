// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/mapping/entry/c_ns_flow_map_json_key_entry.md

#include "src/configuration/configuration.h"

#include "c_ns_flow_map_json_key_entry.h"
#include "../../../wire.h"
#include "../../node/c_flow_json_node.h"
#include "c_ns_flow_map_adjacent_value.h"

namespace qor { namespace protocols { namespace yaml {

c_ns_flow_map_json_key_entry::c_ns_flow_map_json_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map, bool explicitKey) :
    ParserState(parser), FlowKeyEntryFrameBase(env, n, ctx, map, explicitKey)
{
    WireRun(*this, &c_ns_flow_map_json_key_entry::Run);
}

c_ns_flow_map_json_key_entry::~c_ns_flow_map_json_key_entry() noexcept = default;

void c_ns_flow_map_json_key_entry::BuildKeyChild(Parser* parser)
{
    m_child = new_ref<c_flow_json_node>(parser, m_env, m_n, m_ctx);
}

void c_ns_flow_map_json_key_entry::BuildValueChild(Parser* parser)
{
    m_child = new_ref<c_ns_flow_map_adjacent_value>(parser, m_env, m_n, m_ctx);
}

void c_ns_flow_map_json_key_entry::Run()
{
    if(RunDispatchedKeyFrame(GetParser(), Workflow()))
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}}//qor::protocols::yaml
