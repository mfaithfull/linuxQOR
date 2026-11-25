// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/node/c_flow_json_node.md

#include "src/configuration/configuration.h"

#include "c_flow_json_node.h"
#include "../../wire.h"
#include "../../../charclass.h"
#include "../../properties/tag/c_ns_properties.h"
#include "../../structure/separator/s_separate.h"
#include "c_flow_json_content.h"

namespace qor { namespace protocols { namespace yaml {

c_flow_json_node::c_flow_json_node(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    WireRun(*this, &c_flow_json_node::Run);
}

c_flow_json_node::~c_flow_json_node() noexcept = default;

void c_flow_json_node::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0 && e.AtEnd())
        {
            throw Serious("yaml grammar: c-flow-json-node ran out of input");
        }
        if(PropertiesStartAt(e) == 1)
        {
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 1;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(JsonStartAt(e) == 1)
        {
            m_child = new_ref<c_flow_json_content>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 2;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        throw Serious("yaml grammar: c-flow-json-node expected a JSON content start or properties");
    }
    if(m_phase == 1)
    {
        //The properties branch: the s-separate is mandatory (the grammar
        //only applies the properties with a separator in front of the
        //JSON content); latching without one is the strict route (D7).
        if(StartsSeparate(e, m_ctx) != 1)
        {
            throw Serious("yaml grammar: c-flow-json-node expected s-separate after properties");
        }
        m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 10;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 10)
    {
        m_child = new_ref<c_flow_json_content>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
