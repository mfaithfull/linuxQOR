// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/chomped/l_keep_empty.md

#include "src/configuration/configuration.h"

#include "l_keep_empty.h"
#include "../../../wire.h"
#include "l_trail_comments.h"

namespace qor { namespace protocols { namespace yaml {

l_keep_empty::l_keep_empty(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), ChompedEmptyTailBase(text), m_env(env), m_n(n)
{
    WireRun(*this, &l_keep_empty::Run);
}

l_keep_empty::~l_keep_empty() noexcept = default;

void l_keep_empty::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //l-empty(n,BLOCK-IN)*: every kept blank line contributes one line
        //feed, then the optional trailing comment peek (base-owned).
        const int tc = EmptyTailPhase(e, m_n, true);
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
