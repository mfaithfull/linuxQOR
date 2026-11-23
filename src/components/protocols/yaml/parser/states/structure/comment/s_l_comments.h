// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_S_L_COMMENTS
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_S_L_COMMENTS

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/comment_line_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //s-l-comments ::= (s-b-comment | <start-of-line>) l-comment*. Consumer:
    //one unit then every following comment/blank line to the first content.
    class qor_pp_module_interface(QOR_YAML) s_l_comments final : public ParserState, public CommentLineProbeBase
    {
    public:
        s_l_comments(Parser* parser, YamlEnv* env);
        virtual ~s_l_comments() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_COMMENT_S_L_COMMENTS
