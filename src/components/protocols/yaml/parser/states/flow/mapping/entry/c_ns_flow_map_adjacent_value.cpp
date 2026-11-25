// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/mapping/entry/c_ns_flow_map_adjacent_value.md

#include "src/configuration/configuration.h"

#include "c_ns_flow_map_adjacent_value.h"
#include "../../../wire.h"
#include "../../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

c_ns_flow_map_adjacent_value::c_ns_flow_map_adjacent_value(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), FlowValueChainBase(env, n, ctx)
{
    WireRun(*this, &c_ns_flow_map_adjacent_value::Run);
}

c_ns_flow_map_adjacent_value::~c_ns_flow_map_adjacent_value() noexcept = default;

bool c_ns_flow_map_adjacent_value::ConsumeMappingValue(YamlEnv& e)
{
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-ns-flow-map-adjacent-value ran out of input");
        }
        return true;
    }
    if(!charclass::c_mapping_value(e.At(0)))
    {
        throw Serious("yaml grammar: c-ns-flow-map-adjacent-value expected ':'");
    }
    //The JSON key form takes ':' with no plain-safe lookahead:
    //{"a":1} is valid here.
    e.Commit(1);
    return false;
}

void c_ns_flow_map_adjacent_value::Run()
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
