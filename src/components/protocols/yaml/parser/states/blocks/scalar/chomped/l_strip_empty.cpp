// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/chomped/l_strip_empty.md

#include "src/configuration/configuration.h"

#include "l_strip_empty.h"
#include "../../../wire.h"
#include "l_trail_comments.h"

namespace qor { namespace protocols { namespace yaml {

l_strip_empty::l_strip_empty(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), ChompedEmptyTailBase(nullptr), m_env(env), m_n(n)
{
    WireRun(*this, &l_strip_empty::Run);
}

l_strip_empty::~l_strip_empty() noexcept = default;

void l_strip_empty::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //The star (breaks never enter the text) plus the optional trailing
        //comment peek: both owned by the chomped-tail base.
        const int tc = EmptyTailPhase(e, m_n, false);
        if(tc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(tc > 0)
        {
            m_child = new_ref<l_trail_comments>(GetParser(), m_env, m_n);
            m_phase = 2;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_phase = 2;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
