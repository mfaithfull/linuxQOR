// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "l_literal_content.h"
#include "l_nb_literal_text.h"
#include "b_nb_literal_next.h"
#include "../chomped/b_chomped_last.h"
#include "../chomped/l_chomped_empty.h"

namespace qor { namespace protocols { namespace yaml {

l_literal_content::l_literal_content(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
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

l_literal_content::~l_literal_content() noexcept = default;

void l_literal_content::Run()
{
    YamlEnv& e = *m_env;
    const EChomp mode = ChompMode(e);
    if(m_phase == 0)
    {
        //The optional text group is present only when its first
        //l-nb-literal-text is provable past the leading blank lines and
        //the auto-detected content indent.
        const int start = ScanContentStart(e, m_n, 0);
        if(start == -1)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(start >= 0)
        {
            const int lit = LiteralLineAt(e, m_n, static_cast<size_t>(start));
            if(lit < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(lit > 0)
            {
                m_child = new_ref<l_nb_literal_text>(GetParser(), m_env, m_n, &m_text);
                m_phase = 1;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        m_phase = 2;    //the whole group is absent
    }
    if(m_phase == 1)
    {
        //b-nb-literal-next(n)*: take the next join only when the break,
        //the blank lines and the following literal line are all provable;
        //otherwise the star ends and the chomped tail owns the break.
        for(;;)
        {
            const int brk = e.BreakLenAt(0);
            if(brk < 0)
            {
                if(e.AtEnd())
                {
                    m_phase = 2;    //EOS: b-chomped-last takes <eos>
                    break;
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(brk == 0)
            {
                throw Serious("yaml grammar: l-literal-content expected a line break after the text line");
            }
            const int off = ScanBlankLinesAt(e, m_n, static_cast<size_t>(brk));
            if(off < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            const int lit = LiteralLineAt(e, m_n, static_cast<size_t>(off));
            if(lit < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(lit == 0)
            {
                m_phase = 2;    //the star ends here
                break;
            }
            m_child = new_ref<b_nb_literal_next>(GetParser(), m_env, m_n, &m_text);
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
    }
    if(m_phase == 2)
    {
        m_child = new_ref<b_chomped_last>(GetParser(), m_env, mode, &m_text);
        m_phase = 3;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 3)
    {
        m_child = new_ref<l_chomped_empty>(GetParser(), m_env, m_n, mode, &m_text);
        m_phase = 4;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //String node, applied through the env's pending property (anchor/tag,
    //D8) onto the slot the parent pushed; the slot is not popped (D4).
    FinalizeStringNode(e, m_text);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
