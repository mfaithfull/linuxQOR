// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/frame/ns_l_compact_mapping.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_FRAME_NS_L_COMPACT_MAPPING
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_FRAME_NS_L_COMPACT_MAPPING

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/block_collection_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-l-compact-mapping(n) ::= ns-l-block-map-entry(n)
    //   (s-indent(n) ns-l-block-map-entry(n))*
    //Mapping frame: creates the Mapping at open and loops the entries
    //pinned to column n; the frame ends on EOS, a document marker, or a
     //content line at or below n that starts no map entry (closed
     //unconsumed), and latches on a deeper line (D7). The finish pops its
     //own open-container entry and attaches Wrap(map) through the
     //parent's open container.
    class qor_pp_module_interface(QOR_YAML) ns_l_compact_mapping : public ParserState, public BlockCollectionFrameBase
    {
    public:
        ns_l_compact_mapping(Parser* parser, YamlEnv* env, size_t n);
        virtual ~ns_l_compact_mapping() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        ref_of<model::yaml::Mapping>::type m_map;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_FRAME_NS_L_COMPACT_MAPPING
