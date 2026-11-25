// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/document_marker_probe_base.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_DOCUMENT_MARKER_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_DOCUMENT_MARKER_PROBE_BASE

#include "../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the c-document-end ('...') marker probe
    //shared by the document chrome and stream classes.
    class qor_pp_module_interface(QOR_YAML) DocumentMarkerProbeBase
    {
    protected:
        DocumentMarkerProbeBase() = default;
        ~DocumentMarkerProbeBase() = default;

        //1 = the view front is a c-document-end marker: '...' not followed
        //by a non-ws char ('....' and '...x' are plain content); 0 = not a
        //marker, -1 = more data needed. Nothing consumed.
        static int DotsMarkerAt(YamlEnv& e);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_DOCUMENT_MARKER_PROBE_BASE
