// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/key/ns_s_implicit_yaml_key.md

#include "src/configuration/configuration.h"

#include "ns_s_implicit_yaml_key.h"
#include "../../wire.h"
#include "../node/ns_flow_yaml_node.h"
#include "../../structure/separator/s_separate_in_line.h"

namespace qor { namespace protocols { namespace yaml {

ns_s_implicit_yaml_key::ns_s_implicit_yaml_key(Parser* parser, YamlEnv* env, EContext ctx) :
    ParserState(parser), m_env(env), m_ctx(ctx)
{
    WireRun(*this, &ns_s_implicit_yaml_key::Run);
}

ns_s_implicit_yaml_key::~ns_s_implicit_yaml_key() noexcept = default;

void ns_s_implicit_yaml_key::Run()
{
    YamlEnv& e = *m_env;
    //The grammar's 1024-character ceiling, measured over everything this
    //production commits (properties and content included).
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
            //n = 0: no line-crossing separator inside an implicit key.
            m_child = new_ref<ns_flow_yaml_node>(GetParser(), m_env, 0, m_ctx);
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
