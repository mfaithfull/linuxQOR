// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "l_nb_folded_lines.h"
#include "s_nb_folded_text.h"
#include "../../../structure/linebreak/b_l_folded.h"

namespace qor { namespace protocols { namespace yaml {

l_nb_folded_lines::l_nb_folded_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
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

l_nb_folded_lines::~l_nb_folded_lines() noexcept = default;

void l_nb_folded_lines::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<s_nb_folded_text>(GetParser(), m_env, m_n, m_text);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //(b-l-folded(n,BLOCK-IN) s-nb-folded-text(n))*: take the next fold
        //only when the break, its blank lines and the following folded
        //line are all provable; the fold text is computed here (0 blanks
        //fold to one space, k blanks to k line feeds).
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
        size_t off = static_cast<size_t>(brk);
        m_blanks = 0;
        for(;;)
        {
            const int len = EmptyBlockLineOffAt(e, m_n, off);
            if(len < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(len == 0)
            {
                break;
            }
            off += static_cast<size_t>(len);
            ++m_blanks;
        }
        const int f = FoldedLineAt(e, m_n, off);
        if(f < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(f == 0)
        {
            m_result.code = Result::SUCCESS;   //the star ends here
            Workflow()->PopStep();
            return;
        }
        m_child = new_ref<b_l_folded>(GetParser(), m_env, m_n, EContext::BLOCK_IN);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //b-l-folded consumed the break and the blank lines; the fold text is
    //contributed here, then the next folded line.
    AppendFoldText(m_blanks);
    m_child = new_ref<s_nb_folded_text>(GetParser(), m_env, m_n, m_text);
    m_phase = 1;
    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
    m_result.code = Result::MORE_DATA;
}

}}} //qor::protocols::yaml
