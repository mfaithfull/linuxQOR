// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_document_end.h"

namespace qor { namespace protocols { namespace yaml {

c_document_end::c_document_end(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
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

c_document_end::~c_document_end() noexcept = default;

void c_document_end::Run()
{
    YamlEnv& e = *m_env;
    const int marker = DotsMarkerAt(e);
    if(marker < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(marker != 1)
    {
        throw Serious("yaml grammar: c-document-end expected '...'");
    }
    e.Commit(3);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
