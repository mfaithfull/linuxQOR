// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/flow_key_entry_frame_base.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_KEY_ENTRY_FRAME_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_KEY_ENTRY_FRAME_BASE

#include "../../tokens.h"

#include "../../env.h"
#include "../structure/context.h"
#include "separate_start_probe_base.h"
#include "map_pair_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Shared key-entry pair wrapper over MapPairFrameBase for the
    //flow-mapping and flow-pair key-entry classes
    //(SplitFlowCollections): StartPair creates the pair on the entry's
    //mapping; BuildKeyChild lands the key node through the open mapping;
     //BuildValueChild lands the value node through the same open mapping.
     //The entry itself owns no open-container entry and pops none (D4).
    //RunKeyFrame is the direct form - the value chain follows the key
    //unconditionally (the empty-key and pair key entries).
    //RunDispatchedKeyFrame is the implicit-entry form - after the key the
    //optional s-separate(n,c)? and the ':' decide between the value
    //chain and the e-node empty-value alternative (the YAML and JSON
    //flow-mapping key entries).
    class qor_pp_module_interface(QOR_YAML) FlowKeyEntryFrameBase : public MapPairFrameBase, public SeparateStartProbeBase
    {
    protected:
        FlowKeyEntryFrameBase(YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map, bool explicitKey = false);
        ~FlowKeyEntryFrameBase() = default;

        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        bool m_explicitKey{false};
        int m_phase{0};
        ref_of<ParserState>::type m_child;

        //Construct the key node production (ns-flow-yaml-node,
        //c-flow-json-node, the e-node null key, or an implicit-key
        //production) into m_child.
        virtual void BuildKeyChild(Parser* parser) = 0;

        //Construct the value-chain production
        //(c-ns-flow-map-separate-value or c-ns-flow-map-adjacent-value)
        //into m_child.
        virtual void BuildValueChild(Parser* parser) = 0;

        //Advance the direct frame. true = resume later (a child was
        //pushed: the caller sets MORE_DATA); false = the entry is done
        //(the caller sets SUCCESS and PopStep).
        bool RunKeyFrame(Parser* parser, Fastflow* wf);

        //Advance the dispatched frame. Same protocol.
        bool RunDispatchedKeyFrame(Parser* parser, Fastflow* wf);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_KEY_ENTRY_FRAME_BASE
