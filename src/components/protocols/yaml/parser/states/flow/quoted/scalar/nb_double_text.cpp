// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "nb_double_text.h"
#include "../double/nb_double_one_line.h"
#include "../double/nb_double_multi_line.h"

namespace qor { namespace protocols { namespace yaml {

nb_double_text::nb_double_text(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env), m_n(n), m_ctx(ctx)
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

nb_double_text::~nb_double_text() noexcept = default;

void nb_double_text::Run()
{
    if(m_phase == 0)
    {
        if(m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
        {
            m_child = new_ref<nb_double_one_line>(GetParser(), m_env, m_text);
        }
        else
        {
            m_child = new_ref<nb_double_multi_line>(GetParser(), m_env, m_n, m_text);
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
