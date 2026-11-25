// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/sequence/c_flow_sequence.md

#include "src/configuration/configuration.h"

#include "c_flow_sequence.h"
#include "../../wire.h"
#include "in_flow.h"

namespace qor { namespace protocols { namespace yaml {

c_flow_sequence::c_flow_sequence(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), FlowCollectionFrameBase(env, n, ctx, 1)
{
    WireRun(*this, &c_flow_sequence::Run);
}

c_flow_sequence::~c_flow_sequence() noexcept = default;

void c_flow_sequence::BuildEntriesChild(Parser* parser)
{
    m_child = new_ref<in_flow>(parser, m_env, m_n, m_ctx);
}

void c_flow_sequence::Run()
{
    if(RunCollectionFrame(GetParser(), Workflow()))
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
