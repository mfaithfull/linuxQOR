// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/key/c_s_implicit_json_key.md

#include "src/configuration/configuration.h"

#include "c_s_implicit_json_key.h"
#include "../../wire.h"
#include "../node/c_flow_json_node.h"
#include "../../structure/separator/s_separate_in_line.h"

namespace qor { namespace protocols { namespace yaml {

c_s_implicit_json_key::c_s_implicit_json_key(Parser* parser, YamlEnv* env, EContext ctx) :
    ParserState(parser), m_env(env), m_ctx(ctx)
{
    WireRun(*this, &c_s_implicit_json_key::Run);
}

c_s_implicit_json_key::~c_s_implicit_json_key() noexcept = default;

void c_s_implicit_json_key::Run()
{
    YamlEnv& e = *m_env;
    auto ceiling = [&e, this]()
    {
        if(e.ConsumedTotal() - m_start > 1024)
        {
            throw Serious("yaml grammar: implicit key exceeds 1024 characters");
        }
    };
    for(;;)
    {
        if(m_phase == 0)
        {
            m_start = e.ConsumedTotal();
            //n = 0, and the JSON node's own properties/separator
            //discipline per c-flow-json-node.
            m_child = new_ref<c_flow_json_node>(GetParser(), m_env, 0, m_ctx);
            m_phase = 1;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(m_phase == 1)
        {
            ceiling();
            if(StartsSeparate(e, EContext::FLOW_KEY) == 1)
            {
                m_child = new_ref<s_separate_in_line>(GetParser(), m_env);
                m_phase = 2;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        ceiling();
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
}

}}}//qor::protocols::yaml
