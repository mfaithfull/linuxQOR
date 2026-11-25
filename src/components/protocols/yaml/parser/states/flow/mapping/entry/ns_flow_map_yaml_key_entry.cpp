// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/mapping/entry/ns_flow_map_yaml_key_entry.md

#include "src/configuration/configuration.h"

#include "ns_flow_map_yaml_key_entry.h"
#include "../../../wire.h"
#include "../../node/ns_flow_yaml_node.h"
#include "c_ns_flow_map_separate_value.h"

namespace qor { namespace protocols { namespace yaml {

ns_flow_map_yaml_key_entry::ns_flow_map_yaml_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map, bool explicitKey) :
    ParserState(parser), FlowKeyEntryFrameBase(env, n, ctx, map, explicitKey)
{
    WireRun(*this, &ns_flow_map_yaml_key_entry::Run);
}

ns_flow_map_yaml_key_entry::~ns_flow_map_yaml_key_entry() noexcept = default;

void ns_flow_map_yaml_key_entry::BuildKeyChild(Parser* parser)
{
    m_child = new_ref<ns_flow_yaml_node>(parser, m_env, m_n, m_ctx);
}

void ns_flow_map_yaml_key_entry::BuildValueChild(Parser* parser)
{
    m_child = new_ref<c_ns_flow_map_separate_value>(parser, m_env, m_n, m_ctx);
}

void ns_flow_map_yaml_key_entry::Run()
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
