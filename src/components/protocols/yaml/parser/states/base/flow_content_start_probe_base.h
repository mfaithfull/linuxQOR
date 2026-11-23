// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_CONTENT_START_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_CONTENT_START_PROBE_BASE

#include "../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //Base owning the c-flow-json-content and c-ns-properties start probes
    //shared by the flow collections (SplitFlowCollections).
    class qor_pp_module_interface(QOR_YAML) FlowContentStartProbeBase
    {
    protected:
        FlowContentStartProbeBase() = default;
        ~FlowContentStartProbeBase() = default;

        //1 = the view front starts a c-flow-json-content production (a flow
        //collection open or a quote), 0 = it does not (including EOS).
        static int JsonStartAt(YamlEnv& e);

        //1 = the view front starts the c-ns-properties production ('!' tag or
        //'&' anchor), 0 = it does not.
        static int PropertiesStartAt(YamlEnv& e);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_CONTENT_START_PROBE_BASE
