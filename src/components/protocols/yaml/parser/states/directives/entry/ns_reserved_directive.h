// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_ENTRY_NS_RESERVED_DIRECTIVE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_ENTRY_NS_RESERVED_DIRECTIVE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/char_run_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-reserved-directive ::= ns-directive-name
    //(s-separate-in-line ns-directive-parameter)*
    //Consumer: the name run plus every following parameter chain on the
    //directive-content part of the line; '%' and comments belong to the
    //caller.
    class qor_pp_module_interface(QOR_YAML) ns_reserved_directive final : public ParserState, public CharRunProbeBase
    {
    public:
        ns_reserved_directive(Parser* parser, YamlEnv* env);
        virtual ~ns_reserved_directive() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_ENTRY_NS_RESERVED_DIRECTIVE
