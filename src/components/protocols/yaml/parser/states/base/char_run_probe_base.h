// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/char_run_probe_base.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_CHAR_RUN_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_CHAR_RUN_PROBE_BASE

#include "../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the greedy character-run scanners duplicated as
    //TU-local helpers (LiftSharedStateBases: directives, tagprops, foundational).
    class qor_pp_module_interface(QOR_YAML) CharRunProbeBase
    {
    protected:
        CharRunProbeBase() = default;
        ~CharRunProbeBase() = default;

        //Greedy run length of pred() items starting at view offset off. SIZE_MAX
        //= starved ring (more data); EOS terminates the run.
        static size_t RunLenAt(YamlEnv& e, size_t off, bool (*pred)(uint32_t));

        //Like RunLenAt but treats '%' as a URI escape: a '%' is part of the run
        //only when followed by two ns-hex-digit items, and consumes all three.
        //A bare '%' (or a truncated one at EOS) ends the run before it. SIZE_MAX
        //= starved ring (more data).
        static size_t UriRunAt(YamlEnv& e, size_t off, bool (*pred)(uint32_t));

        //Greedy s-white run length peeked at the current position. SIZE_MAX =
        //starved ring (more data); EOS terminates the run.
        static size_t WsRunLen(YamlEnv& e);

        //Greedy committed s-white run; stops at the first non-white item.
        static void ConsumeWhiteRun(YamlEnv& e);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_CHAR_RUN_PROBE_BASE
