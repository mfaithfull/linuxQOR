// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/structure/separator/s_separate.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "s_separate.h"
#include "../../wire.h"

namespace qor { namespace protocols { namespace yaml {

s_separate::s_separate(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), SeparatorLinesPhaseBase(n), m_env(env), m_ctx(ctx)
{
    WireRun(*this, &s_separate::Run);
}

s_separate::~s_separate() noexcept = default;

void s_separate::Run()
{
    YamlEnv& e = *m_env;
    if(m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
    {
        //s-separate(n,BLOCK-KEY|FLOW-KEY) ::= s-separate-in-line
        const size_t k = WsRunLen(e);
        if(k == SIZE_MAX)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(k == 0 && e.Column() != 0)
        {
            throw Serious("yaml grammar: s-separate key context expected inline white");
        }
        e.Commit(k);
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    const int r = SeparateLinesPhase(e);
    if(r == 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
