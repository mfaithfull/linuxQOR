// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/header/c_indentation_indicator.md

#include "src/configuration/configuration.h"

#include "c_indentation_indicator.h"
#include "../../../wire.h"

namespace qor { namespace protocols { namespace yaml {

c_indentation_indicator::c_indentation_indicator(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &c_indentation_indicator::Run);
}

c_indentation_indicator::~c_indentation_indicator() noexcept = default;

void c_indentation_indicator::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-indentation-indicator ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    const uint32_t c = e.At(0);
    if(c < 0x31 || c > 0x39)   //[x31-x39]
    {
        throw Serious("yaml grammar: c-indentation-indicator expected an indentation digit");
    }
    e.m_blockScalar.m_explicitDigit = static_cast<size_t>(c - 0x30);
    e.Commit(1);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
