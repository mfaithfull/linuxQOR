// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/structure/comment/c_nb_comment_text.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_nb_comment_text.h"
#include "../../wire.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

c_nb_comment_text::c_nb_comment_text(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &c_nb_comment_text::Run);
}

c_nb_comment_text::~c_nb_comment_text() noexcept = default;

void c_nb_comment_text::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-nb-comment-text ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(0) != 0x23)
    {
        throw Serious("yaml grammar: c-nb-comment-text expected '#'");
    }
    size_t k = 1;
    for(;;)
    {
        e.Ensure(k + 1);
        if(e.ViewSize() < k + 1)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            break;
        }
        if(!charclass::nb_char(e.At(k)))
        {
            break;
        }
        ++k;
    }
    e.Commit(k);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
