// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_PROPERTY_STASH_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_PROPERTY_STASH_BASE

#include <string>

#include "../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the pending tag/anchor stash that collection
    //frame classes capture at open and restore at close (LiftSharedStateBases:
    //the flow and block collection frames). Composition only: property
    //application stays with YamlEnv::m_props.
    class qor_pp_module_interface(QOR_YAML) PropertyStashBase
    {
    protected:
        PropertyStashBase() = default;
        ~PropertyStashBase() = default;

        //Properties captured from the env at frame open (D8).
        std::string m_pendingTag;
        std::string m_pendingAnchor;

        //Move the env's pending properties into the stash (the env pair is
        //cleared so entry nodes cannot consume them).
        void StashProps(YamlEnv& e);

        //Write the stashed properties back to the env before the finish's
        //attach, so the attach applies them to the collection node (D8).
        void RestoreProps(YamlEnv& e);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_PROPERTY_STASH_BASE
