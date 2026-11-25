// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/folded/s_nb_folded_text.md

#include "src/configuration/configuration.h"

#include "s_nb_folded_text.h"
#include "../../../wire.h"
#include "../../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

s_nb_folded_text::s_nb_folded_text(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), ScalarLineTextBase(text), m_env(env), m_n(n)
{
    WireRun(*this, &s_nb_folded_text::Run);
}

s_nb_folded_text::~s_nb_folded_text() noexcept = default;

void s_nb_folded_text::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //s-indent(n): provable as one unit (the pusher checked column n).
        const int p = ProbeIndentChar(e, m_n, charclass::ns_char);
        if(p == -2)
        {
            throw Serious("yaml grammar: s-nb-folded-text ran out of input");
        }
        if(p == -1)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(p == 0)
        {
            throw Serious("yaml grammar: s-nb-folded-text expected an ns-char at the content indent");
        }
        e.Commit(m_n);
        m_phase = 1;
    }
    //ns-char nb-char*: the rest of the line enters the text verbatim; the
    //break that ends the line is not consumed.
    if(!AppendNbRunToText(e))
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
