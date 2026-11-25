// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/implicit/ns_l_block_map_implicit_entry.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_l_block_map_implicit_entry.h"
#include "../../../wire.h"
#include "../../../../charclass.h"
#include "ns_s_block_map_implicit_key.h"
#include "c_l_block_map_implicit_value.h"
#include "../../../flow/empty/e_scalar.h"

namespace qor { namespace protocols { namespace yaml {

ns_l_block_map_implicit_entry::ns_l_block_map_implicit_entry(Parser* parser, YamlEnv* env, size_t n,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n)
{
    m_map = map;
    WireRun(*this, &ns_l_block_map_implicit_entry::Run);
}

ns_l_block_map_implicit_entry::~ns_l_block_map_implicit_entry() noexcept = default;

void ns_l_block_map_implicit_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //Key form dispatch is a peek-only probe (D2/D3): the line's first
        //':' being the mapping-value indicator at offset 0 selects the
        //empty-key alternative; otherwise the implicit key production.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: ns-l-block-map-implicit-entry ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        const int colon = e.PeekKeyColon(0);
        if(colon < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        StartPair(e, *m_map);
        if(colon == 1 && charclass::c_mapping_value(e.At(0)))
        {
            m_child = new_ref<e_scalar>(GetParser(), m_env);
        }
        else
        {
            m_child = new_ref<ns_s_block_map_implicit_key>(GetParser(), m_env);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        SetPairKeyFromCapture(e);
        PushPairSlot(e);
        m_child = new_ref<c_l_block_map_implicit_value>(GetParser(), m_env, m_n);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 2: the value production completed; pop the entry's own slot.
    FinishEntry(e);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
