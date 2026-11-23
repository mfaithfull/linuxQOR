// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_MAP_PAIR_FRAME_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_MAP_PAIR_FRAME_BASE

#include <string>

#include "../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the pair/capture references and the map-pair
    //slot plumbing repeated by the flow and block map-entry classes
    //(LiftSharedStateBases: the flow and block map entries). Pending
    //properties stay in PropertyStashBase; the slot-stack discipline stays
    //with YamlEnv.
    class qor_pp_module_interface(QOR_YAML) MapPairFrameBase
    {
    protected:
        MapPairFrameBase() = default;
        ~MapPairFrameBase() = default;

        //The entry's pair (appended to its map at open) and the throwaway
        //capture pair the key node attaches through (D8).
        ref_of<model::yaml::Pair>::type m_pair;
        ref_of<model::yaml::Pair>::type m_capture;

        //Scalar rendering of the captured key slot for the model Pair's
        //string key. Collections and unrepresentable keys yield the empty
        //string (the gate asserts structure, not text).
        static std::string PairKeyText(model::yaml::Value& slot);

        //Create the pair (appended to map), create the capture pair, and
        //push the capture's MapPair slot so the key node attaches there.
        void StartPair(YamlEnv& e, model::yaml::Mapping& map);

        //Pop the capture slot and set the pair's string key from the key
        //node captured through it.
        void SetPairKeyFromCapture(YamlEnv& e);

        //Push the entry's own MapPair slot so the value node attaches into
        //the stored pair (D4).
        void PushPairSlot(YamlEnv& e);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_MAP_PAIR_FRAME_BASE
