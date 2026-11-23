// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_C_NB_COMMENT_TEXT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_C_NB_COMMENT_TEXT

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //c-nb-comment-text ::= c-comment nb-char*. Consumer: '#' then every
    //nb-char up to (not including) the line break.
    class qor_pp_module_interface(QOR_YAML) c_nb_comment_text final : public ParserState
    {
    public:
        c_nb_comment_text(Parser* parser, YamlEnv* env);
        virtual ~c_nb_comment_text() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_C_NB_COMMENT_TEXT
