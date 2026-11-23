// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_EMPTY_E_SCALAR
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_EMPTY_E_SCALAR

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //e-scalar ::= ""
    //Attaches a null model value through the parent-pushed slot (D8).
    class qor_pp_module_interface(QOR_YAML) e_scalar final : public ParserState
    {
    public:
        e_scalar(Parser* parser, YamlEnv* env);
        virtual ~e_scalar() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_EMPTY_E_SCALAR
