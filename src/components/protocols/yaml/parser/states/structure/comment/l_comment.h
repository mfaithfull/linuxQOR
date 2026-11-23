// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_L_COMMENT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_L_COMMENT

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/comment_line_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-comment ::= s-separate-in-line c-nb-comment-text? b-comment. Consumer:
    //one full comment or blank line, to the break/EOS inclusive.
    class qor_pp_module_interface(QOR_YAML) l_comment final : public ParserState, public CommentLineProbeBase
    {
    public:
        l_comment(Parser* parser, YamlEnv* env);
        virtual ~l_comment() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_L_COMMENT
