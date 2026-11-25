// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/structure/comment/s_b_comment.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "s_b_comment.h"
#include "../../wire.h"

namespace qor { namespace protocols { namespace yaml {

s_b_comment::s_b_comment(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &s_b_comment::Run);
}

s_b_comment::~s_b_comment() noexcept = default;

void s_b_comment::Run()
{
    YamlEnv& e = *m_env;
    size_t len = 0, ws = 0;
    const int r = CommentLineUnit(e, len, ws);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: s-b-comment expected a comment or blank line");
    }
    e.Commit(len);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
