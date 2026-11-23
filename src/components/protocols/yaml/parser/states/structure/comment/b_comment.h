// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_B_COMMENT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_B_COMMENT

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //b-comment ::= b-non-content | <end-of-input>
    //Consumer: one line break; at EOS consumes nothing.
    class qor_pp_module_interface(QOR_YAML) b_comment final : public ParserState
    {
    public:
        b_comment(Parser* parser, YamlEnv* env);
        virtual ~b_comment() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_B_COMMENT
