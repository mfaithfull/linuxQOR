// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/plain/line/nb_ns_plain_in_line.md

#include "src/configuration/configuration.h"

#include "nb_ns_plain_in_line.h"
#include "../../../wire.h"

namespace qor { namespace protocols { namespace yaml {

nb_ns_plain_in_line::nb_ns_plain_in_line(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env), m_ctx(ctx), m_prevNs(prevNs)
{
    WireRun(*this, &nb_ns_plain_in_line::Run);
}

nb_ns_plain_in_line::~nb_ns_plain_in_line() noexcept = default;

void nb_ns_plain_in_line::Run()
{
    if(PlainInLineRun(*m_env, *m_text, m_ctx, *m_prevNs) < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
