// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/explicit/l_block_map_explicit_value.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "l_block_map_explicit_value.h"
#include "../../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

l_block_map_explicit_value::l_block_map_explicit_value(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), BlockNodeChainBase(env, n, EContext::BLOCK_OUT, 1, "explicit mapping value")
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

l_block_map_explicit_value::~l_block_map_explicit_value() noexcept = default;

void l_block_map_explicit_value::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //c-mapping-value: the entry proved the shape and consumed this
        //line's s-indent(n); the front is the ':' (defensive check).
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: l-block-map-explicit-value ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::c_mapping_value(e.At(0)))
        {
            throw Serious("yaml grammar: l-block-map-explicit-value expected the mapping value ':'");
        }
        e.Commit(1);
        m_phase = 1;
    }
    if(RunNodeChain(GetParser(), Workflow()))
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    //The value node completed (attached through the entry's MapPair slot);
    //the view front is a content line start or EOS.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
