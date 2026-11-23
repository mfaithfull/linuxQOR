// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_PLAIN_SAFE_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_PLAIN_SAFE_PROBE_BASE

#include <string>

#include "../../env.h"
#include "../structure/context.h"

namespace qor { namespace protocols { namespace yaml {

    //Base owning the ns-plain-safe guards and the in-line plain run with
    //their prevNs lookbehind threading (SplitFlowScalarStates).
    class qor_pp_module_interface(QOR_YAML) PlainSafeProbeBase
    {
    protected:
        PlainSafeProbeBase() = default;
        ~PlainSafeProbeBase() = default;

        //1 = the item at off is an ns-plain-safe code point for ctx,
        //0 = it is not, -1 = more data needed. Peek-only.
        static int PlainSafeAt(YamlEnv& e, size_t off, EContext ctx);

        //1 = off starts an ns-plain-char for ctx given prevNs, 0 = none,
        //-1 = more data needed. Mirrors TryPlainChar without consuming.
        static int StartsPlainChar(YamlEnv& e, size_t off, EContext ctx, bool prevNs);

        //Consumes one ns-plain-char at the view front, updating prevNs.
        static int TryPlainChar(YamlEnv& e, std::string& out, EContext ctx, bool& prevNs);

        //Greedy in-line plain run ((s-white* ns-plain-char)*). 0/-1.
        static int PlainInLineRun(YamlEnv& e, std::string& out, EContext ctx, bool& prevNs);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_PLAIN_SAFE_PROBE_BASE
