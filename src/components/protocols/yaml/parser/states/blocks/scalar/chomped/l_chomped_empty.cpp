// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/chomped/l_chomped_empty.md

#include "src/configuration/configuration.h"

#include "l_chomped_empty.h"
#include "../../../wire.h"
#include "l_keep_empty.h"
#include "l_strip_empty.h"

namespace qor { namespace protocols { namespace yaml {

l_chomped_empty::l_chomped_empty(Parser* parser, YamlEnv* env, size_t n, EChomp mode, std::string* text) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env), m_n(n), m_mode(mode)
{
    WireRun(*this, &l_chomped_empty::Run);
}

l_chomped_empty::~l_chomped_empty() noexcept = default;

void l_chomped_empty::Run()
{
    if(m_phase == 0)
    {
        if(m_mode == EChomp::Keep)
        {
            m_child = new_ref<l_keep_empty>(GetParser(), m_env, m_n, m_text);
        }
        else
        {
            m_child = new_ref<l_strip_empty>(GetParser(), m_env, m_n);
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
