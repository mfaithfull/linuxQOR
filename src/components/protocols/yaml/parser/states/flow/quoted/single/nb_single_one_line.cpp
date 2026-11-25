// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/quoted/single/nb_single_one_line.md

#include "src/configuration/configuration.h"

#include "nb_single_one_line.h"
#include "../../../wire.h"

namespace qor { namespace protocols { namespace yaml {

nb_single_one_line::nb_single_one_line(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), SingleQuotedFrameBase(text), m_env(env)
{
    WireRun(*this, &nb_single_one_line::Run);
}

nb_single_one_line::~nb_single_one_line() noexcept = default;

void nb_single_one_line::Run()
{
    if(QuotedRun(*m_env, true) < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
