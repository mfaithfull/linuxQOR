// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/sequence/ns_s_flow_seq_entries.md

#include "src/configuration/configuration.h"

#include "ns_s_flow_seq_entries.h"
#include "../../wire.h"
#include "ns_flow_seq_entry.h"

namespace qor { namespace protocols { namespace yaml {

ns_s_flow_seq_entries::ns_s_flow_seq_entries(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), FlowEntryChainBase(env, n, ctx, 1)
{
    WireRun(*this, &ns_s_flow_seq_entries::Run);
}

ns_s_flow_seq_entries::~ns_s_flow_seq_entries() noexcept = default;

void ns_s_flow_seq_entries::BuildEntryChild(Parser* parser)
{
    m_child = new_ref<ns_flow_seq_entry>(parser, m_env, m_n, m_ctx);
}

void ns_s_flow_seq_entries::Run()
{
    if(RunEntryChain(GetParser(), Workflow()))
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
