// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/frame/ns_l_block_map_entry.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_l_block_map_entry.h"
#include "../../../wire.h"
#include "../../../../charclass.h"
#include "../explicit/c_l_block_map_explicit_entry.h"
#include "../implicit/ns_l_block_map_implicit_entry.h"

namespace qor { namespace protocols { namespace yaml {

ns_l_block_map_entry::ns_l_block_map_entry(Parser* parser, YamlEnv* env, size_t n,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_map(map)
{
    WireRun(*this, &ns_l_block_map_entry::Run);
}

ns_l_block_map_entry::~ns_l_block_map_entry() noexcept = default;

void ns_l_block_map_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(2);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: ns-l-block-map-entry ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        //The '?' explicit form needs its white/EOL/EOS lookahead (the same
        //shape the frame loop proved); '?'content is a plain implicit key.
        bool explicitKey = false;
        if(charclass::c_mapping_key(e.At(0)))
        {
            if(e.ViewSize() < 2)
            {
                if(!e.AtEnd())
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                explicitKey = true;   //'?' at EOS: explicit empty key
            }
            else
            {
                const uint32_t nxt = e.At(1);
                explicitKey = (YamlEnv::IsSpace(nxt) || YamlEnv::IsEol(nxt));
            }
        }
        if(explicitKey)
        {
            m_child = new_ref<c_l_block_map_explicit_entry>(GetParser(), m_env, m_n, m_map);
        }
        else
        {
            m_child = new_ref<ns_l_block_map_implicit_entry>(GetParser(), m_env, m_n, m_map);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
