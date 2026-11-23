// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_anchor_char.h"

namespace qor { namespace protocols { namespace yaml {

//---- ns-anchor-char ----

ns_anchor_char::ns_anchor_char(Parser* parser, YamlEnv* env) :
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

ns_anchor_char::~ns_anchor_char() noexcept = default;

void ns_anchor_char::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: ns-anchor-char ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!AnchorChar(e.At(0)))
    {
        throw Serious("yaml grammar: ns-anchor-char expected an ns-char that is not a flow indicator");
    }
    e.Commit(1);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
