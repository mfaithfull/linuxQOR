// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/document/affix/l_document_prefix.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "l_document_prefix.h"
#include "../../wire.h"

namespace qor { namespace protocols { namespace yaml {

l_document_prefix::l_document_prefix(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &l_document_prefix::Run);
}

l_document_prefix::~l_document_prefix() noexcept = default;

void l_document_prefix::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //c-byte-order-mark? at the stream position.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                m_result.code = Result::SUCCESS;
                Workflow()->PopStep();
                return;
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == 0xFEFF /*c-byte-order-mark*/)
        {
            e.Commit(1);
        }
        m_phase = 1;
    }
    //l-comment*: blank lines, comment lines and trailing s-white, stopping
    //at a content column or EOS without consuming it (the env helper).
    e.SkipBlankLines();
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
