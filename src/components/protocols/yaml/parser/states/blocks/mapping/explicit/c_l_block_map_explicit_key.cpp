// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/explicit/c_l_block_map_explicit_key.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_l_block_map_explicit_key.h"
#include "../../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

c_l_block_map_explicit_key::c_l_block_map_explicit_key(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), BlockNodeChainBase(env, n, EContext::BLOCK_OUT, 1, "explicit mapping key")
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

c_l_block_map_explicit_key::~c_l_block_map_explicit_key() noexcept = default;

void c_l_block_map_explicit_key::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //c-mapping-key: the entry dispatcher proved the '?' and its white/
        //EOL/EOS lookahead; the commit is defensive.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: c-l-block-map-explicit-key ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::c_mapping_key(e.At(0)))
        {
            throw Serious("yaml grammar: c-l-block-map-explicit-key expected the mapping key '?'");
        }
        e.Commit(1);
        m_phase = 1;
    }
    if(RunNodeChain(GetParser(), Workflow()))
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    //The key node completed (attached through the entry's capture slot);
    //the view front is a content line start or EOS.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
