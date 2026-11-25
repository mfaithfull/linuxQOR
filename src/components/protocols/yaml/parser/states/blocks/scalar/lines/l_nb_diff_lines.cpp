// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/lines/l_nb_diff_lines.md

#include "src/configuration/configuration.h"

#include "l_nb_diff_lines.h"
#include "l_nb_same_lines.h"
#include "../../../../charclass.h"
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
        //break plus blank lines are provably followed by another nb line.
        size_t blanks = 0;
        const int next = NextTextLineAt(e, m_n, &charclass::nb_char, blanks);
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
