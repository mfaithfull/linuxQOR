// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "l_nb_diff_lines.h"
#include "l_nb_same_lines.h"
#include "../../../structure/linebreak/b_as_space.h"

namespace qor { namespace protocols { namespace yaml {

l_nb_diff_lines::l_nb_diff_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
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

l_nb_diff_lines::~l_nb_diff_lines() noexcept = default;

void l_nb_diff_lines::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<l_nb_same_lines>(GetParser(), m_env, m_n, m_text);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //(b-as-line-feed l-nb-same-lines(n))*: the star ends unless the
        //break plus leading blank lines are provably followed by another
        //same-lines group (its first line must differ in run type, since
        //the finished group's own star would otherwise have taken it).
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
        const size_t o = static_cast<size_t>(off);
        const int f = FoldedLineAt(e, m_n, o);
        const int sp = SpacedLineAt(e, m_n, o);
        if(f < 0 || sp < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(f == 0 && sp == 0)
        {
            m_result.code = Result::SUCCESS;   //the star ends here
            Workflow()->PopStep();
            return;
        }
        m_child = new_ref<b_as_space>(GetParser(), m_env);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //b-as-space consumed the join break: b-as-line-feed enters the text as
    //one line feed, then the next group.
    m_text->push_back('\n');
    m_child = new_ref<l_nb_same_lines>(GetParser(), m_env, m_n, m_text);
    m_phase = 1;
    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
    m_result.code = Result::MORE_DATA;
}

}}} //qor::protocols::yaml
