// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/mapping/ns_flow_map_explicit_entry.md

#include "src/configuration/configuration.h"

#include "ns_flow_map_explicit_entry.h"
#include "../../wire.h"
#include "../../../charclass.h"
#include "../empty/e_node.h"
#include "entry/ns_flow_map_implicit_entry.h"

namespace qor { namespace protocols { namespace yaml {

ns_flow_map_explicit_entry::ns_flow_map_explicit_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_map(map)
{
    WireRun(*this, &ns_flow_map_explicit_entry::Run);
}

ns_flow_map_explicit_entry::~ns_flow_map_explicit_entry() noexcept = default;

void ns_flow_map_explicit_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: unclosed flow mapping at end of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        const uint32_t c = e.At(0);
        if(charclass::c_collect_entry(c) || charclass::c_mapping_end(c))
        {
            //e-node e-node: the null-key, null-value pair. The key e-node
            //attaches into the capture slot; the value e-node into the
            //pair itself (D4).
            StartPair(e, *m_map);
            m_child = new_ref<e_node>(GetParser(), m_env);
            m_phase = 1;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_child = new_ref<ns_flow_map_implicit_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
        m_phase = 3;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        SetPairKeyFromCapture(*m_env);
        PushPairSlot(*m_env);
        m_child = new_ref<e_node>(GetParser(), m_env);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        m_env->PopSlot();
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}}//qor::protocols::yaml
