// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_PROPERTY_AHEAD_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_PROPERTY_AHEAD_PROBE_BASE

#include "flow_content_start_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Base owning the bounded property-token skip and the implicit-entry
    //branch selector shared by the flow collection entry scans
    //(SplitFlowCollections).
    class qor_pp_module_interface(QOR_YAML) FlowPropertyAheadProbeBase
        : public FlowContentStartProbeBase
    {
    protected:
        FlowPropertyAheadProbeBase() = default;
        ~FlowPropertyAheadProbeBase() = default;

        //Skips one property token at view offset i: a '!' or '&', its name
        //token (white/break/flow-indicator stop set, like the env's name
        //readers) and the inline white that follows it. 1 = a token was
        //skipped and i now points at the code point after it, 0 = no token
        //at i (i unchanged), -1 = the view ran out (the caller classifies
        //via e.AtEnd()). Peek-only, nothing consumed.
        static int SkipPropertyToken(YamlEnv& e, size_t& i);

        //Implicit-entry branch selector (lookahead only, D2): 0 = the empty-key
        //entry (':' at the front), 1 = the JSON key entry (a JSON content start,
        //directly or behind the properties), 2 = the YAML key entry, -1 = the
        //view ran out before the decision. The properties scan skips the tag
        //and anchor name tokens (white/break/flow-indicator stop set, like the
        //env's name readers) then classifies the content they prefix.
        static int ImplicitEntryBranch(YamlEnv& e);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_PROPERTY_AHEAD_PROBE_BASE
