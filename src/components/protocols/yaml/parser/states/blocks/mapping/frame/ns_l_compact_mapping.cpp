// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/frame/ns_l_compact_mapping.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_l_compact_mapping.h"
#include "../../../wire.h"
#include "ns_l_block_map_entry.h"

namespace qor { namespace protocols { namespace yaml {

ns_l_compact_mapping::ns_l_compact_mapping(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
{
    WireRun(*this, &ns_l_compact_mapping::Run);
}

ns_l_compact_mapping::~ns_l_compact_mapping() noexcept = default;

void ns_l_compact_mapping::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //The mapping exists from open, is opened for the entry chain, and
        //is passed to the entry chain directly: pairs are appended at entry
        //time, and the key/value nodes attach through the open mapping
        //(D4). Any properties landed in front of the frame are captured so
        //the entry nodes cannot consume them (D8).
        StashProps(e);
        m_map = new_ref<model::yaml::Mapping>();
        m_map->m_flow = false;
        m_env->PushOpen(m_map);
        m_child = new_ref<ns_l_block_map_entry>(GetParser(), m_env, m_n, m_map);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //Entry sibling loop (l+block-mapping star, D1-collapse): peek-only
    //until the next entry's shape and column are proved (PeekColumn also
    //covers the first same-line entry, already at column n).
    for(;;)
    {
        size_t spaces = 0;
        const int line = FrameLineProbe(e, m_n, spaces);
        if(line < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(line == 0)
        {
            break;   //marker, EOS, or shallower: close unconsumed (D1)
        }
        if(line == 2)
        {
            throw Serious("yaml grammar: block mapping content latches deeper than the entry column");
        }
        const int shape = MapEntryAt(e, spaces);
        if(shape < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(shape == 1)
        {
            e.Commit(spaces);
            m_child = new_ref<ns_l_block_map_entry>(GetParser(), m_env, m_n, m_map);
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        break;   //not an entry shape: close unconsumed, parent decides
    }
    //Finish: close the frame's own open mapping, then attach the wrap
    //through the parent's open container (D4). The captured properties are
    //restored first so the attach applies them to the collection node (D8).
    m_env->PopOpen();
    RestoreProps(e);
    m_env->AttachCompleted(m_env->Wrap(m_map));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
