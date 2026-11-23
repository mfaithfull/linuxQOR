// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_ENTRY_NS_DIRECTIVE_PARAMETER
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_ENTRY_NS_DIRECTIVE_PARAMETER

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/char_run_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-directive-parameter ::= ns-char+
    //Consumer: one greedy ns-char run.
    class qor_pp_module_interface(QOR_YAML) ns_directive_parameter final : public ParserState, public CharRunProbeBase
    {
    public:
        ns_directive_parameter(Parser* parser, YamlEnv* env);
        virtual ~ns_directive_parameter() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_ENTRY_NS_DIRECTIVE_PARAMETER
