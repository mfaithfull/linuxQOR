// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/mapping/c_flow_mapping.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_C_FLOW_MAPPING
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_C_FLOW_MAPPING

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/flow_collection_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-flow-mapping(n,c) ::= c-mapping-start s-separate(n,c)?
    //   ns-s-flow-map-entries(n,in-flow(c))? c-mapping-end
    //Consumer: '{', the optional line-crossing separator, the optional
     //entries (taken unless the close or EOS follows, with the grammar's
     //in-flow(c) inner context), then '}'. The Mapping model is pushed as
     //the open container at open and the finish's wrap also covers the
     //empty collection (null-container guard); the entries own no
     //open-container entry. Unclosed flow at EOS latches (D7).
    class qor_pp_module_interface(QOR_YAML) c_flow_mapping final : public ParserState, public FlowCollectionFrameBase
    {
    public:
        c_flow_mapping(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_flow_mapping() noexcept;

    private:
        void Run();
        //ns-s-flow-map-entries(n,in-flow(c),map).
        void BuildEntriesChild(Parser* parser) override;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_MAPPING_C_FLOW_MAPPING
