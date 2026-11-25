// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/literal/b_nb_literal_next.md

#include "src/configuration/configuration.h"

#include "b_nb_literal_next.h"
#include "../../../wire.h"
#include "l_nb_literal_text.h"

namespace qor { namespace protocols { namespace yaml {

b_nb_literal_next::b_nb_literal_next(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env), m_n(n)
{
    WireRun(*this, &b_nb_literal_next::Run);
}

b_nb_literal_next::~b_nb_literal_next() noexcept = default;

void b_nb_literal_next::Run()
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
                throw Serious("yaml grammar: b-nb-literal-next expected a line break");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(len == 0)
        {
            throw Serious("yaml grammar: b-nb-literal-next expected a line break");
        }
        e.Commit(static_cast<size_t>(len));
        m_text->push_back('\n');
        m_child = new_ref<l_nb_literal_text>(GetParser(), m_env, m_n, m_text);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
