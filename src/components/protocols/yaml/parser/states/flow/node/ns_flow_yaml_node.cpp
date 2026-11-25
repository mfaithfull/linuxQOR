// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/node/ns_flow_yaml_node.md

#include "src/configuration/configuration.h"

#include "ns_flow_yaml_node.h"
#include "../../wire.h"
#include "../../../charclass.h"
#include "../alias/c_ns_alias_node.h"
#include "../../properties/tag/c_ns_properties.h"
#include "../../structure/separator/s_separate.h"
#include "../empty/e_scalar.h"
#include "ns_flow_yaml_content.h"

namespace qor { namespace protocols { namespace yaml {

ns_flow_yaml_node::ns_flow_yaml_node(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    WireRun(*this, &ns_flow_yaml_node::Run);
}

ns_flow_yaml_node::~ns_flow_yaml_node() noexcept = default;

void ns_flow_yaml_node::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0 && e.AtEnd())
        {
            throw Serious("yaml grammar: ns-flow-yaml-node ran out of input");
        }
        if(e.ViewSize() > 0 && charclass::c_alias(e.At(0)))
        {
            m_child = new_ref<c_ns_alias_node>(GetParser(), m_env);
            m_phase = 2;   //node complete when the child completes
        }
        else if(PropertiesStartAt(e) == 1)
        {
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 1;
        }
        else
        {
            m_child = new_ref<ns_flow_yaml_content>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 2;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //Properties are complete: s-separate plus content when a separator
        //starts, otherwise the empty scalar (which applies the pending
        //property through the env, D8).
        if(StartsSeparate(e, m_ctx) == 1)
        {
            m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 10;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_child = new_ref<e_scalar>(GetParser(), m_env);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 10)
    {
        m_child = new_ref<ns_flow_yaml_content>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
