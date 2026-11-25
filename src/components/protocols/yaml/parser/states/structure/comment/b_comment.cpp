// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/structure/comment/b_comment.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "b_comment.h"
#include "../../wire.h"

namespace qor { namespace protocols { namespace yaml {

b_comment::b_comment(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &b_comment::Run);
}

b_comment::~b_comment() noexcept = default;

void b_comment::Run()
{
    YamlEnv& e = *m_env;
    const int brk = e.BreakLenAt(0);
    if(brk < 0)
    {
        if(e.AtEnd())
        {
            //<end-of-input> alternative: zero-width match
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(brk == 0)
    {
        throw Serious("yaml grammar: b-comment expected a line break");
    }
    e.Commit(static_cast<size_t>(brk));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
