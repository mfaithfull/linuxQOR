// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/pair/ns_flow_pair.md

#include "src/configuration/configuration.h"

#include "ns_flow_pair.h"
#include "../../wire.h"
#include "../../../charclass.h"
#include "../../structure/separator/s_separate.h"
#include "ns_flow_pair_entry.h"
#include "../mapping/ns_flow_map_explicit_entry.h"

namespace qor { namespace protocols { namespace yaml {

ns_flow_pair::ns_flow_pair(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    WireRun(*this, &ns_flow_pair::Run);
}

ns_flow_pair::~ns_flow_pair() noexcept = default;

void ns_flow_pair::Run()
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        if(m_phase == 0)
        {
            e.Ensure(2);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: ns-flow-pair ran out of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            //The mapping receives its one pair from the branch; created at
            //entry and opened so the entry's key/value nodes land in it.
            m_map = new_ref<model::yaml::Mapping>();
            m_map->m_flow = true;
            e.PushOpen(m_map);
            if(charclass::c_mapping_key(e.At(0)))
            {
                if(e.ViewSize() < 2 && !e.AtEnd())
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                bool indicator = true;   //'?' at EOS: no non-white follower
                if(e.ViewSize() >= 2)
                {
                    indicator = charclass::s_white(e.At(1))
                        || charclass::b_non_content(e.At(1));
                }
                if(indicator)
                {
                    //c-mapping-key s-separate(n,c) ns-flow-map-explicit-
                    //entry(n,c): the separator is mandatory (s-separate
                    //latches when none starts, D7).
                    e.Commit(1);
                    m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
                    m_phase = 1;
                    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                    m_result.code = Result::MORE_DATA;
                    return;
                }
            }
            m_child = new_ref<ns_flow_pair_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
            m_phase = 2;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(m_phase == 1)
        {
            //The reused mapping production lands the pair through the
            //entry's mapping (D1); its e-node form covers '? : v'.
            m_child = new_ref<ns_flow_map_explicit_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
            m_phase = 2;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        //phase 2: the pair landed in m_map; close the mapping, then attach
        //Wrap(map) through the parent's open container (D4).
        e.PopOpen();
        m_env->AttachCompleted(m_env->Wrap(m_map));
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
}

}}}//qor::protocols::yaml
