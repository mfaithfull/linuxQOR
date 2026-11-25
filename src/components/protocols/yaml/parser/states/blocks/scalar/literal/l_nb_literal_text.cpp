// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/literal/l_nb_literal_text.md

#include "src/configuration/configuration.h"

#include "l_nb_literal_text.h"
#include "../../../wire.h"
#include "../../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

l_nb_literal_text::l_nb_literal_text(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), ScalarLineTextBase(text), m_env(env), m_n(n)
{
    WireRun(*this, &l_nb_literal_text::Run);
}

l_nb_literal_text::~l_nb_literal_text() noexcept = default;

void l_nb_literal_text::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //l-empty(n,BLOCK-IN)*: every complete blank line of at most n
        //spaces contributes one line feed to the text.
        for(;;)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: l-nb-literal-text ran out of input");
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
        //s-indent(n): provable as one unit (the pusher checked column n).
        const int p = ProbeIndentChar(e, m_n, charclass::nb_char);
        if(p == -2)
        {
            throw Serious("yaml grammar: l-nb-literal-text ran out of input");
        }
        if(p == -1)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(p == 0)
        {
            throw Serious("yaml grammar: l-nb-literal-text expected an nb-char at the content indent");
        }
        e.Commit(m_n);
        m_phase = 1;
    }
    //nb-char+: every following non-break code point enters the text
    //verbatim; the break that ends the line is not consumed.
    if(!AppendNbRunToText(e))
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
