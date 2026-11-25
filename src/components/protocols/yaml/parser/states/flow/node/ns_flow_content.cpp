// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/node/ns_flow_content.md

#include "src/configuration/configuration.h"

#include "ns_flow_content.h"
#include "../../wire.h"
#include "ns_flow_yaml_content.h"
#include "c_flow_json_content.h"

namespace qor { namespace protocols { namespace yaml {

ns_flow_content::ns_flow_content(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    WireRun(*this, &ns_flow_content::Run);
}

ns_flow_content::~ns_flow_content() noexcept = default;

void ns_flow_content::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0 && e.AtEnd())
        {
            //Neither content production matches EOS: e-node owns that.
            throw Serious("yaml grammar: ns-flow-content ran out of input");
        }
        if(JsonStartAt(e) == 1)
        {
            m_child = new_ref<c_flow_json_content>(GetParser(), m_env, m_n, m_ctx);
        }
        else
        {
            m_child = new_ref<ns_flow_yaml_content>(GetParser(), m_env, m_n, m_ctx);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
