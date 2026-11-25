// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/pair/ns_flow_pair_entry.md

#include "src/configuration/configuration.h"

#include "ns_flow_pair_entry.h"
#include "../../wire.h"
#include "ns_flow_pair_yaml_key_entry.h"
#include "c_ns_flow_pair_json_key_entry.h"
#include "../mapping/entry/c_ns_flow_map_empty_key_entry.h"

namespace qor { namespace protocols { namespace yaml {

ns_flow_pair_entry::ns_flow_pair_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_map(map)
{
    WireRun(*this, &ns_flow_pair_entry::Run);
}

ns_flow_pair_entry::~ns_flow_pair_entry() noexcept = default;

void ns_flow_pair_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: ns-flow-pair-entry ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        //The same bounded property-skipping selector as the flow mapping's
        //implicit entry: ':' front = empty-key form (reused production,
        //D1), JSON content start = the JSON key entry, else YAML key.
        switch(ImplicitEntryBranch(e))
        {
        case -1:
            m_result.code = Result::MORE_DATA;
            return;
        case 0:
            m_child = new_ref<c_ns_flow_map_empty_key_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
            break;
        case 1:
            m_child = new_ref<c_ns_flow_pair_json_key_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
            break;
        default:
            m_child = new_ref<ns_flow_pair_yaml_key_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
            break;
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}}//qor::protocols::yaml
