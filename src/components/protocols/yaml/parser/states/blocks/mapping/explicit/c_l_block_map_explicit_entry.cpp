// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/explicit/c_l_block_map_explicit_entry.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_l_block_map_explicit_entry.h"
#include "../../../wire.h"
#include "c_l_block_map_explicit_key.h"
#include "l_block_map_explicit_value.h"
#include "../../../flow/empty/e_node.h"

namespace qor { namespace protocols { namespace yaml {

c_l_block_map_explicit_entry::c_l_block_map_explicit_entry(Parser* parser, YamlEnv* env, size_t n,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n)
{
    m_map = map;
    WireRun(*this, &c_l_block_map_explicit_entry::Run);
}

c_l_block_map_explicit_entry::~c_l_block_map_explicit_entry() noexcept = default;

void c_l_block_map_explicit_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //Pair created and appended at entry; the key node attaches through
        //the throwaway capture slot so its pending properties apply (D8).
        StartPair(e, *m_map);
        m_child = new_ref<c_l_block_map_explicit_key>(GetParser(), m_env, m_n);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //The value decision is a peek-only probe (no commit on MORE_DATA),
        //so the phase stays idempotent (D3): the capture slot pop and the
        //own slot push happen only once the probe has proved.
        const int has = ExplicitValueAhead(e, m_n);
        if(has < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        SetPairKeyFromCapture(e);
        PushPairSlot(e);
        if(has == 1)
        {
            //l-block-map-explicit-value: the probe proved the following
            //line is n spaces deep and starts the ':'; the entry consumes
            //that s-indent(n) here.
            e.Commit(m_n);
            m_child = new_ref<l_block_map_explicit_value>(GetParser(), m_env, m_n);
        }
        else
        {
            m_child = new_ref<e_node>(GetParser(), m_env);
        }
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 2: the value alternative completed; pop the entry's own slot.
    FinishEntry(e);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
