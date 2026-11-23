// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_plain_char.h"

namespace qor { namespace protocols { namespace yaml {

ns_plain_char::ns_plain_char(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env), m_ctx(ctx), m_prevNs(prevNs)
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

ns_plain_char::~ns_plain_char() noexcept = default;

void ns_plain_char::Run()
{
    const int r = TryPlainChar(*m_env, *m_text, m_ctx, *m_prevNs);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: ns-plain-char expected a plain character");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
