// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/spaced/b_l_spaced.md

#include "src/configuration/configuration.h"

#include "b_l_spaced.h"
#include "../../../wire.h"

namespace qor { namespace protocols { namespace yaml {

b_l_spaced::b_l_spaced(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env), m_n(n)
{
    WireRun(*this, &b_l_spaced::Run);
}

b_l_spaced::~b_l_spaced() noexcept = default;

void b_l_spaced::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //b-as-line-feed: the join break enters the text as one line feed.
        const int len = e.BreakLenAt(0);
        if(len < 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: b-l-spaced expected a line break");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(len == 0)
        {
            throw Serious("yaml grammar: b-l-spaced expected a line break");
        }
        e.Commit(static_cast<size_t>(len));
        m_text->push_back('\n');
        m_phase = 1;
    }
    //l-empty(n,BLOCK-IN)*: every following complete blank line of at most
    //n spaces contributes one line feed.
    for(;;)
    {
        if(e.AtEnd())
        {
            break;
        }
        const int got = ConsumeBlankBlockLine(e, m_n, true, m_text);
        if(got < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(got == 0)
        {
            break;
        }
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
