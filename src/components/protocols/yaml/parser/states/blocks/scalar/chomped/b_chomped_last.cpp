// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/chomped/b_chomped_last.md

#include "src/configuration/configuration.h"

#include "b_chomped_last.h"
#include "../../../wire.h"

namespace qor { namespace protocols { namespace yaml {

b_chomped_last::b_chomped_last(Parser* parser, YamlEnv* env, EChomp mode, std::string* text) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env), m_mode(mode)
{
    WireRun(*this, &b_chomped_last::Run);
}

b_chomped_last::~b_chomped_last() noexcept = default;

void b_chomped_last::Run()
{
    YamlEnv& e = *m_env;
    const int len = e.BreakLenAt(0);
    if(len < 0)
    {
        if(e.AtEnd())
        {
            //The <end-of-input> alternative of every mode: consumes nothing.
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(len == 0)
    {
        throw Serious("yaml grammar: b-chomped-last expected a line break or end of input");
    }
    e.Commit(static_cast<size_t>(len));
    if(m_mode != EChomp::Strip)
    {
        //b-as-line-feed (CLIP/KEEP): the break enters the text as one line
        //feed; STRIP's b-non-content break is discarded.
        m_text->push_back('\n');
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
