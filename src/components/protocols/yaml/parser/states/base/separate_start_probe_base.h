// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_SEPARATE_START_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_SEPARATE_START_PROBE_BASE

#include "../../env.h"
#include "../structure/context.h"

namespace qor { namespace protocols { namespace yaml {

    //Base owning the s-separate start probe shared by the flow collection
    //entries (SplitFlowCollections).
    class qor_pp_module_interface(QOR_YAML) SeparateStartProbeBase
    {
    protected:
        SeparateStartProbeBase() = default;
        ~SeparateStartProbeBase() = default;

        //1 = an s-separate(n,ctx) starts at the view front (inline white, or a
        //line-crossing start: break / valid comment), 0 = none does. Peek-only;
        //EOS is not a separator start (the caller's close check decides).
        static int StartsSeparate(YamlEnv& e, EContext ctx);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_SEPARATE_START_PROBE_BASE
