// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_ANCHOR_PROPERTY_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_ANCHOR_PROPERTY_PROBE_BASE

#include "../base/char_run_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Folder base owning the anchor peeking shared by the anchor and tag
    //property subfolders (SplitDirectivesAndProp).
    class qor_pp_module_interface(QOR_YAML) AnchorPropertyProbeBase : public CharRunProbeBase
    {
    protected:
        AnchorPropertyProbeBase() = default;
        ~AnchorPropertyProbeBase() = default;

        //ns-anchor-char ::= ns-char - c-flow-indicator.
        static bool AnchorChar(uint32_t cp);

        //c-ns-anchor-property peeked at view offset off: '&' then a greedy
        //ns-anchor-name run. SIZE_MAX = more data, 0 = no match, otherwise the
        //total length with the anchor name (without '&') in out.
        static size_t PeekAnchorAt(YamlEnv& e, size_t off, std::string& out);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_ANCHOR_PROPERTY_PROBE_BASE
