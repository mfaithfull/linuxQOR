// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/plain/line/s_ns_plain_next_line.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "s_ns_plain_next_line.h"
#include "../../../wire.h"
#include "../../../structure/linebreak/s_flow_folded.h"
#include "nb_ns_plain_in_line.h"

namespace qor { namespace protocols { namespace yaml {

s_ns_plain_next_line::s_ns_plain_next_line(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text, bool* prevNs) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env), m_n(n), m_ctx(ctx), m_prevNs(prevNs)
{
    WireRun(*this, &s_ns_plain_next_line::Run);
}

s_ns_plain_next_line::~s_ns_plain_next_line() noexcept = default;

void s_ns_plain_next_line::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        const int b = PeekFlowBreak(e, m_n, m_blanks, false);
        if(b < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(b == 0)
        {
            throw Serious("yaml grammar: s-ns-plain-next-line expected a line break");
        }
        m_child = new_ref<s_flow_folded>(GetParser(), m_env, m_n);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //The s-flow-folded production consumed the break and the line prefix;
    //the fold text is contributed here. The break is not an ns-char, so the
    //continuation character cannot fold a leading '#'.
    AppendFoldText(m_blanks);
    m_blanks = 0;
    *m_prevNs = false;
    if(m_phase == 1)
    {
        const int r = TryPlainChar(e, *m_text, m_ctx, *m_prevNs);
        if(r < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(r == 0)
        {
            throw Serious("yaml grammar: s-ns-plain-next-line expected a plain continuation character");
        }
        m_child = new_ref<nb_ns_plain_in_line>(GetParser(), m_env, m_ctx, m_text, m_prevNs);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 2: the continuation line's in-line run completed
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
