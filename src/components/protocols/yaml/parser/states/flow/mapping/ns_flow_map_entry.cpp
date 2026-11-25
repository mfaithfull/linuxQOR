// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/mapping/ns_flow_map_entry.md

#include "src/configuration/configuration.h"

#include "ns_flow_map_entry.h"
#include "../../wire.h"
#include "../../../charclass.h"
#include "../../structure/separator/s_separate.h"
#include "ns_flow_map_explicit_entry.h"
#include "entry/ns_flow_map_implicit_entry.h"

namespace qor { namespace protocols { namespace yaml {

ns_flow_map_entry::ns_flow_map_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_map(map)
{
    WireRun(*this, &ns_flow_map_entry::Run);
}

ns_flow_map_entry::~ns_flow_map_entry() noexcept = default;

void ns_flow_map_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(2);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: ns-flow-map-entry ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(charclass::c_mapping_key(e.At(0)))
        {
            //c-mapping-key counts as the indicator only when no non-white
            //char follows it; otherwise '?' starts a plain scalar.
            int indicator = 0;
            if(e.ViewSize() < 2)
            {
                if(!e.AtEnd())
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                indicator = 1;
            }
            else
            {
                const uint32_t c = e.At(1);
                indicator = (charclass::s_white(c) || charclass::b_break(c)) ? 1 : 0;
            }
            if(indicator == 1)
            {
                e.Commit(1);
                e.Ensure(1);
                if(e.ViewSize() == 0)
                {
                    if(e.AtEnd())
                    {
                        throw Serious("yaml grammar: ns-flow-map-entry expected s-separate after a mapping key indicator");
                    }
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                if(!StartsSeparate(e, m_ctx))
                {
                    throw Serious("yaml grammar: ns-flow-map-entry expected s-separate after a mapping key indicator");
                }
                m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
                m_phase = 10;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        m_child = new_ref<ns_flow_map_implicit_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 10)
    {
        m_child = new_ref<ns_flow_map_explicit_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}}//qor::protocols::yaml
