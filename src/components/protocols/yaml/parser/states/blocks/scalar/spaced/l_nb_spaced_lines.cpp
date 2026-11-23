// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "l_nb_spaced_lines.h"
#include "s_nb_spaced_text.h"
#include "b_l_spaced.h"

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
        const int brk = e.BreakLenAt(0);
        if(brk < 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_result.code = Result::SUCCESS;   //EOS: the star ends
            Workflow()->PopStep();
            return;
        }
        if(brk == 0)
        {
            m_result.code = Result::SUCCESS;   //no break: the star ends
            Workflow()->PopStep();
            return;
        }
        const int off = ScanBlankLinesAt(e, m_n, static_cast<size_t>(brk));
        if(off < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        const int sp = SpacedLineAt(e, m_n, static_cast<size_t>(off));
        if(sp < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(sp == 0)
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
