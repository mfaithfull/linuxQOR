// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_S_B_COMMENT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_S_B_COMMENT

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/comment_line_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //s-b-comment ::= (s-separate-in-line c-nb-comment-text?)? b-comment
    //Consumer: inline white, an optional comment, then the line break/EOS.
    class qor_pp_module_interface(QOR_YAML) s_b_comment final : public ParserState, public CommentLineProbeBase
    {
    public:
        s_b_comment(Parser* parser, YamlEnv* env);
        virtual ~s_b_comment() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_S_B_COMMENT
