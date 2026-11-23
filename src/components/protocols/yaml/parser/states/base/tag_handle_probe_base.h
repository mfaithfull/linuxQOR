// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_TAG_HANDLE_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_TAG_HANDLE_PROBE_BASE

#include "char_run_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the c-tag-handle shape match duplicated as a
    //TU-local helper (LiftSharedStateBases: directives, tagprops).
    class qor_pp_module_interface(QOR_YAML) TagHandleProbeBase : public CharRunProbeBase
    {
    protected:
        TagHandleProbeBase() = default;
        ~TagHandleProbeBase() = default;

        //c-tag-handle alternatives peeked at view offset off, tried in grammar
        //order. 1 = matched (len, kind 0 named/1 secondary/2 primary), 0 = no
        //match, -1 = more data needed.
        static int TagHandleAt(YamlEnv& e, size_t off, size_t& len, int& kind);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_TAG_HANDLE_PROBE_BASE
