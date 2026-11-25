// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/plain/line/ns_plain_one_line.md

#include "src/configuration/configuration.h"

#include "ns_plain_one_line.h"
#include "../../../wire.h"
#include "../safe/ns_plain_first.h"
#include "nb_ns_plain_in_line.h"

namespace qor { namespace protocols { namespace yaml {

ns_plain_one_line::ns_plain_one_line(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env), m_ctx(ctx), m_prevNs(prevNs)
{
    WireRun(*this, &ns_plain_one_line::Run);
}

ns_plain_one_line::~ns_plain_one_line() noexcept = default;

void ns_plain_one_line::Run()
{
    if(m_phase == 0)
    {
        m_child = new_ref<ns_plain_first>(GetParser(), m_env, m_ctx, m_text, m_prevNs);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        m_child = new_ref<nb_ns_plain_in_line>(GetParser(), m_env, m_ctx, m_text, m_prevNs);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
