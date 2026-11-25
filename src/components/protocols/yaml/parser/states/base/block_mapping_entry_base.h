// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/block_mapping_entry_base.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_MAPPING_ENTRY_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_MAPPING_ENTRY_BASE

#include "../../env.h"
#include "indent_shape_probe_base.h"
#include "map_pair_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base for the block map-entry pair owners: the map ref and
    //the value-line probe over MapPairFrameBase. The open-container stack
    //routes the entry's key and value into the pair, so the entry has no
    //slot to pop at finish.
    class qor_pp_module_interface(QOR_YAML) BlockMappingEntryBase : public MapPairFrameBase, public IndentShapeProbeBase
    {
    protected:
        BlockMappingEntryBase() = default;
        ~BlockMappingEntryBase() = default;

        //The mapping the entry's pair appends to (passed in by the frame).
        ref_of<model::yaml::Mapping>::type m_map;

        //1 = the content line at the view front is exactly n spaces deep
        //and starts l-block-map-explicit-value's ':' (followed by white/
        //EOL/EOS), 0 = it does not (the e-node branch), -1 = more data.
        static int ExplicitValueAhead(YamlEnv& e, size_t n);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_MAPPING_ENTRY_BASE
