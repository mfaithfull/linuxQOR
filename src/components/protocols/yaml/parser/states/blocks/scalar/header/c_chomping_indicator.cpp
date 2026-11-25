// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/header/c_chomping_indicator.md

#include "src/configuration/configuration.h"

#include "c_chomping_indicator.h"
#include "../../../wire.h"

namespace qor { namespace protocols { namespace yaml {

c_chomping_indicator::c_chomping_indicator(Parser* parser, YamlEnv* env, EChomp mode) :
    ParserState(parser), m_env(env), m_mode(mode)
{
    WireRun(*this, &c_chomping_indicator::Run);
}

c_chomping_indicator::~c_chomping_indicator() noexcept = default;

void c_chomping_indicator::Run()
{
    YamlEnv& e = *m_env;
    if(m_mode == EChomp::Clip)
    {
        //c-chomping-indicator(CLIP) ::= "": matches empty, consumes nothing.
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-chomping-indicator ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    const uint32_t want = m_mode == EChomp::Strip ? 0x2D /*-*/ : 0x2B /*+*/;
    if(e.At(0) != want)
    {
        throw Serious("yaml grammar: c-chomping-indicator expected the mode's indicator");
    }
    e.m_blockScalar.m_chomp = static_cast<int>(m_mode);
    e.Commit(1);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
