// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/spaced/l_nb_spaced_lines.md

#include "src/configuration/configuration.h"

#include "l_nb_spaced_lines.h"
#include "s_nb_spaced_text.h"
#include "b_l_spaced.h"
#include "../../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

l_nb_spaced_lines::l_nb_spaced_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env), m_n(n)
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

l_nb_spaced_lines::~l_nb_spaced_lines() noexcept = default;

void l_nb_spaced_lines::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<s_nb_spaced_text>(GetParser(), m_env, m_n, m_text);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //(b-l-spaced(n) s-nb-spaced-text(n))*: take the next join only when
        //the break, its blank lines and the following spaced line are all
        //provable.
        size_t blanks = 0;
        const int next = NextTextLineAt(e, m_n, &charclass::s_white, blanks);
        if(next == -1)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(next <= 0)
        {
            m_result.code = Result::SUCCESS;   //the star ends here
            Workflow()->PopStep();
            return;
        }
        m_child = new_ref<b_l_spaced>(GetParser(), m_env, m_n, m_text);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_child = new_ref<s_nb_spaced_text>(GetParser(), m_env, m_n, m_text);
    m_phase = 1;
    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
    m_result.code = Result::MORE_DATA;
}

}}} //qor::protocols::yaml
