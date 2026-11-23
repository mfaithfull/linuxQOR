// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "e_node.h"
#include "e_scalar.h"

namespace qor { namespace protocols { namespace yaml {

e_node::e_node(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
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

e_node::~e_node() noexcept = default;

void e_node::Run()
{
    if(m_phase == 0)
    {
        m_child = new_ref<e_scalar>(GetParser(), m_env);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
