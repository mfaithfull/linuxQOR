// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/lines/l_nb_same_lines.md

#include "src/configuration/configuration.h"

#include "l_nb_same_lines.h"
#include "../folded/l_nb_folded_lines.h"
#include "../spaced/l_nb_spaced_lines.h"

namespace qor { namespace protocols { namespace yaml {

l_nb_same_lines::l_nb_same_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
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

l_nb_same_lines::~l_nb_same_lines() noexcept = default;

void l_nb_same_lines::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //l-empty(n,BLOCK-IN)*: every leading blank line contributes one
        //line feed to the text.
        for(;;)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: l-nb-same-lines ran out of input");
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
        //The run type is chosen by the first text line: s-white at column
        //n selects the spaced run, otherwise the folded run (the pusher
        //proved one of the two follows).
        const int f = FoldedLineAt(e, m_n, 0);
        const int sp = SpacedLineAt(e, m_n, 0);
        if(f < 0 || sp < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(sp > 0)
        {
            m_child = new_ref<l_nb_spaced_lines>(GetParser(), m_env, m_n, m_text);
        }
        else if(f > 0)
        {
            m_child = new_ref<l_nb_folded_lines>(GetParser(), m_env, m_n, m_text);
        }
        else
        {
            throw Serious("yaml grammar: l-nb-same-lines expected a folded or spaced text line");
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
