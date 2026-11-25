// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/document/affix/c_directives_end.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_directives_end.h"
#include "../../wire.h"

namespace qor { namespace protocols { namespace yaml {

c_directives_end::c_directives_end(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &c_directives_end::Run);
}

c_directives_end::~c_directives_end() noexcept = default;

void c_directives_end::Run()
{
    YamlEnv& e = *m_env;
    //The env's strict marker probe (three '-' plus the ws/b-char/EOS
    //lookahead; a fourth '-' is not a marker).
    const int marker = e.AtDocMarker();
    if(marker < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(marker != 1)
    {
        throw Serious("yaml grammar: c-directives-end expected '---'");
    }
    e.Commit(3);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
