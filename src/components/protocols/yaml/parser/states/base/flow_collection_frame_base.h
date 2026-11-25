// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/flow_collection_frame_base.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_COLLECTION_FRAME_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_COLLECTION_FRAME_BASE

#include "../../tokens.h"

#include "../../env.h"
#include "../structure/context.h"
#include "property_stash_base.h"
#include "separate_start_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Base for the c-flow-sequence / c-flow-mapping frame
    //(SplitFlowCollections): the open indicator, the property capture (D8),
    //the container that exists from open, the optional separator, the
    //entries taken unless the close or EOS follows, the close, the
    //null-container guard, the restore, wrap and attach (D4), and the
    //latch of an unclosed flow at EOS (D7). The collection kind selects
    //the indicators, the container, and the latch messages.
    class qor_pp_module_interface(QOR_YAML) FlowCollectionFrameBase
        : public PropertyStashBase, public SeparateStartProbeBase
    {
    protected:
        FlowCollectionFrameBase(YamlEnv* env, size_t n, EContext ctx, int isSequence);
        ~FlowCollectionFrameBase() = default;

        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        const int m_isSequence;   //1 = c-flow-sequence ('[' ... ']'), 0 = c-flow-mapping ('{' ... '}')
        int m_phase{0};   //0 open, 1 separator?, 2 entries?, 3 close and finish
        ref_of<ParserState>::type m_child;

        //The collection model, created at open and again at finish under
        //the null-container guard: the Sequence for a flow sequence, the
        //Mapping for a flow mapping.
        ref_of<model::yaml::Sequence>::type m_seq;
        ref_of<model::yaml::Mapping>::type m_map;
        bool m_opened{false};

        //Construct the entries child into m_child: in-flow(n,c) for a
        //sequence, ns-s-flow-map-entries(n,in-flow(c),map) for a mapping.
        virtual void BuildEntriesChild(Parser* parser) = 0;

        //Advance the frame. true = resume later (a child was pushed or the
        //view is short: the caller sets MORE_DATA); false = closed,
        //attached and finished (the caller sets SUCCESS and PopStep).
        bool RunCollectionFrame(Parser* parser, Fastflow* wf);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_COLLECTION_FRAME_BASE
