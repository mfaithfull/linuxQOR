// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/chomped/l_trail_comments.md

#include "src/configuration/configuration.h"

#include "l_trail_comments.h"
#include "../../../wire.h"
#include "../../../structure/indent/s_indent_less_than.h"
#include "../../../structure/comment/c_nb_comment_text.h"
#include "../../../structure/comment/b_comment.h"
#include "../../../structure/comment/l_comment.h"

namespace qor { namespace protocols { namespace yaml {

l_trail_comments::l_trail_comments(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), ChompedEmptyTailBase(nullptr), m_env(env), m_n(n)
{
    WireRun(*this, &l_trail_comments::Run);
}

l_trail_comments::~l_trail_comments() noexcept = default;

void l_trail_comments::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<s_indent_less_than>(GetParser(), m_env, m_n);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        m_child = new_ref<c_nb_comment_text>(GetParser(), m_env);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        m_child = new_ref<b_comment>(GetParser(), m_env);
        m_phase = 3;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //l-comment*: every following comment or blank line, greedily, stopping
    //at the first content line or EOS without consuming it.
    for(;;)
    {
        if(e.AtEnd())
        {
            break;
        }
        const int ok = CommentLineAt(e);
        if(ok < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(ok == 0)
        {
            break;
        }
        m_child = new_ref<l_comment>(GetParser(), m_env);
        m_phase = 3;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
