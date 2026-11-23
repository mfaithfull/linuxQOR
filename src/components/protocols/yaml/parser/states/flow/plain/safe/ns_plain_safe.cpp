// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "ns_plain_safe.h"
#include "ns_plain_safe_in.h"
#include "ns_plain_safe_out.h"

namespace qor { namespace protocols { namespace yaml {

ns_plain_safe::ns_plain_safe(Parser* parser, YamlEnv* env, EContext ctx) :
    ParserState(parser), m_env(env), m_ctx(ctx)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

ns_plain_safe::~ns_plain_safe() noexcept = default;

void ns_plain_safe::Run()
{
    if(m_phase == 0)
    {
        if(m_ctx == EContext::FLOW_IN || m_ctx == EContext::FLOW_KEY)
        {
            m_child = new_ref<ns_plain_safe_in>(GetParser(), m_env);
        }
        else
        {
            m_child = new_ref<ns_plain_safe_out>(GetParser(), m_env);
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
