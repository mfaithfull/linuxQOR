// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_YAMLVERSION_NS_YAML_DIRECTIVE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_YAMLVERSION_NS_YAML_DIRECTIVE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/directive_version_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-yaml-directive ::= "YAML" s-separate-in-line ns-yaml-version
    //Consumer: the whole version directive; 1.x-with-warning acceptance per
    //the tolerance note in ns_yaml_directive.cpp, storing major/minor in
    //YamlEnv.
    class qor_pp_module_interface(QOR_YAML) ns_yaml_directive final : public ParserState, public DirectiveVersionProbeBase
    {
    public:
        ns_yaml_directive(Parser* parser, YamlEnv* env);
        virtual ~ns_yaml_directive() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_YAMLVERSION_NS_YAML_DIRECTIVE
