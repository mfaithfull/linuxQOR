// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_NON_SPECIFIC_TAG
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_NON_SPECIFIC_TAG

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //c-non-specific-tag ::= '!'
    //Consumer: a lone '!'; the env pending tag becomes "!".
    class qor_pp_module_interface(QOR_YAML) c_non_specific_tag final : public ParserState
    {
    public:
        c_non_specific_tag(Parser* parser, YamlEnv* env);
        virtual ~c_non_specific_tag() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_NON_SPECIFIC_TAG
