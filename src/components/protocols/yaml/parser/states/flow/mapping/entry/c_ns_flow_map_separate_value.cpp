// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/mapping/entry/c_ns_flow_map_separate_value.md

#include "src/configuration/configuration.h"

#include "c_ns_flow_map_separate_value.h"
#include "../../../wire.h"
#include "../../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

namespace
{
    //1 = c is ns-plain-safe for the context: FLOW-IN/FLOW-KEY take
    //ns-plain-safe-in (ns-char minus the flow indicators), the rest take
    //ns-plain-safe-out (ns-char).
    int NsPlainSafe(uint32_t c, EContext ctx)
    {
        if(!charclass::ns_char(c))
        {
            return 0;
        }
        if(ctx == EContext::FLOW_IN || ctx == EContext::FLOW_KEY)
        {
            return charclass::c_flow_indicator(c) ? 0 : 1;
        }
        return 1;
    }
}//anonymous namespace

c_ns_flow_map_separate_value::c_ns_flow_map_separate_value(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), FlowValueChainBase(env, n, ctx)
{
    WireRun(*this, &c_ns_flow_map_separate_value::Run);
}

c_ns_flow_map_separate_value::~c_ns_flow_map_separate_value() noexcept = default;

bool c_ns_flow_map_separate_value::ConsumeMappingValue(YamlEnv& e)
{
    e.Ensure(2);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-ns-flow-map-separate-value ran out of input");
        }
        return true;
    }
    if(!charclass::c_mapping_value(e.At(0)))
    {
        throw Serious("yaml grammar: c-ns-flow-map-separate-value expected ':'");
    }
    if(e.ViewSize() < 2)
    {
        if(!e.AtEnd())
        {
            return true;
        }
    }
    else if(NsPlainSafe(e.At(1), m_ctx))
    {
        //The grammar's ns-plain-safe(c] lookahead: this ':' can
        //only belong to a plain scalar, so the separate-value
        //production does not match here (D7).
        throw Serious("yaml grammar: ':' cannot separate a flow mapping value here (D7)");
    }
    e.Commit(1);
    return false;
}

void c_ns_flow_map_separate_value::Run()
{
    if(RunValueChain(GetParser(), Workflow()))
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}}//qor::protocols::yaml
