// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGDIRECTIVE_C_PRIMARY_TAG_HANDLE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGDIRECTIVE_C_PRIMARY_TAG_HANDLE

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //c-primary-tag-handle ::= '!'
    //Consumer: a lone '!'.
    class qor_pp_module_interface(QOR_YAML) c_primary_tag_handle final : public ParserState
    {
    public:
        c_primary_tag_handle(Parser* parser, YamlEnv* env);
        virtual ~c_primary_tag_handle() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGDIRECTIVE_C_PRIMARY_TAG_HANDLE
