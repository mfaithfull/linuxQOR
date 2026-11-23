// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_DIRECTIVE_VERSION_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_DIRECTIVE_VERSION_PROBE_BASE

#include "char_run_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Base owning the directive version scanning duplicated between the
    //l-directive phase machine and the ns-yaml-version classes
    //(SplitDirectivesAndProp).
    class qor_pp_module_interface(QOR_YAML) DirectiveVersionProbeBase : public CharRunProbeBase
    {
    protected:
        DirectiveVersionProbeBase() = default;
        ~DirectiveVersionProbeBase() = default;

        //Value of a digit run already ensured in the view (saturating).
        static size_t DecValueAt(YamlEnv& e, size_t off, size_t len);

        //Peek the dotted ns-yaml-version at offset off. On success the length
        //lands in len and the parsed halves in major/minor. 1 = matched,
        //0 = shape mismatch, -1 = more data needed.
        static int VersionAt(YamlEnv& e, size_t off, size_t& len, size_t& major, size_t& minor);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_DIRECTIVE_VERSION_PROBE_BASE
