// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_YAMLVERSION_NS_YAML_VERSION
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_YAMLVERSION_NS_YAML_VERSION

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/directive_version_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-yaml-version ::= ns-dec-digit+ '.' ns-dec-digit+
    //Consumer: the dotted version run; parses into the members, no
    //validity judgement (the owning directive decides).
    class qor_pp_module_interface(QOR_YAML) ns_yaml_version final : public ParserState, public DirectiveVersionProbeBase
    {
    public:
        ns_yaml_version(Parser* parser, YamlEnv* env);
        virtual ~ns_yaml_version() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_major{0};
        size_t m_minor{0};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_YAMLVERSION_NS_YAML_VERSION
