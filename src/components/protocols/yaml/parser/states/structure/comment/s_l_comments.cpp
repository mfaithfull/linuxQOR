// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/structure/comment/s_l_comments.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "s_l_comments.h"
#include "../../wire.h"

namespace qor { namespace protocols { namespace yaml {

s_l_comments::s_l_comments(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &s_l_comments::Run);
}

s_l_comments::~s_l_comments() noexcept = default;

void s_l_comments::Run()
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        size_t len = 0, ws = 0;
        const int r = CommentLineUnit(e, len, ws);
        if(r < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(r == 0 || len == 0)
        {
            break;      //first content line, or EOS, ends the greedy run
        }
        e.Commit(len);
        ++m_phase;      //count of units committed
    }
    if(m_phase == 0 && e.Column() != 0)
    {
        //no unit matched and not at line start: the <start-of-line> first
        //alternative fails too, so the production has no match here.
        throw Serious("yaml grammar: s-l-comments matched neither branch");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
