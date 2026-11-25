// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/map_pair_frame_base.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_MAP_PAIR_FRAME_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_MAP_PAIR_FRAME_BASE

#include "../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the pair reference and the map-pair creation
    //repeated by the flow and block map-entry classes. The entry's pair is
    //appended to its mapping at entry time; the open-container stack then
    //routes the key and value nodes into that pair through Mapping::Append.
    class qor_pp_module_interface(QOR_YAML) MapPairFrameBase
    {
    protected:
        MapPairFrameBase() = default;
        ~MapPairFrameBase() = default;

        //The entry's pair (appended to its map at open).
        ref_of<model::yaml::Pair>::type m_pair;

        //Create the pair, append it to map, and record whether the entry
        //used the explicit '?' key indicator.
        void StartPair(YamlEnv& e, model::yaml::Mapping& map, bool explicitKey = false);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_MAP_PAIR_FRAME_BASE
