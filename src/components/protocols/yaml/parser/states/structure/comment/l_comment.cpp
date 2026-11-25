// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/structure/comment/l_comment.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "l_comment.h"
#include "../../wire.h"

namespace qor { namespace protocols { namespace yaml {

l_comment::l_comment(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &l_comment::Run);
}

l_comment::~l_comment() noexcept = default;

void l_comment::Run()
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
        throw Serious("yaml grammar: l-comment expected a comment or blank line");
    }
    if(ws == 0 && e.Column() != 0)
    {
        //s-separate-in-line demanded: neither s-white+ nor start-of-line
        throw Serious("yaml grammar: l-comment expected inline white at line start");
    }
    e.Commit(len);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
