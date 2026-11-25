// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/plain/safe/ns_plain_first.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_plain_first.h"
#include "../../../wire.h"
#include "../../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

ns_plain_first::ns_plain_first(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env), m_ctx(ctx), m_prevNs(prevNs)
{
    WireRun(*this, &ns_plain_first::Run);
}

ns_plain_first::~ns_plain_first() noexcept = default;

void ns_plain_first::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: ns-plain-first ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    const uint32_t c = e.At(0);
    if(charclass::ns_char(c) && !charclass::c_indicator(c))
    {
        e.Commit(1);
        YamlEnv::AppendUTF8(*m_text, c);
        *m_prevNs = true;
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    if(charclass::c_mapping_key(c) || charclass::c_mapping_value(c) || charclass::c_sequence_entry(c))
    {
        const int s = PlainSafeAt(e, 1, m_ctx);
        if(s < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(s == 1)
        {
            e.Commit(1);
            YamlEnv::AppendUTF8(*m_text, c);
            *m_prevNs = false;   //an indicator start is not an ns-char
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
    }
    throw Serious("yaml grammar: ns-plain-first expected a plain scalar start");
}

}}} //qor::protocols::yaml
