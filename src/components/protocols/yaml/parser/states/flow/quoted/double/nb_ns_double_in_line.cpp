// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/quoted/double/nb_ns_double_in_line.md

#include "src/configuration/configuration.h"

#include "nb_ns_double_in_line.h"
#include "../../../wire.h"

namespace qor { namespace protocols { namespace yaml {

nb_ns_double_in_line::nb_ns_double_in_line(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), DoubleEscapeFrameBase(text), m_env(env)
{
    WireRun(*this, &nb_ns_double_in_line::Run);
}

nb_ns_double_in_line::~nb_ns_double_in_line() noexcept = default;

void nb_ns_double_in_line::Run()
{
    if(QuotedRun(*m_env, false) < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
