// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LITERAL_L_NB_LITERAL_TEXT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LITERAL_L_NB_LITERAL_TEXT

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/scalar_line_text_base.h"
#include "../../../base/block_blank_line_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-nb-literal-text(n) ::= l-empty(n,BLOCK-IN)* s-indent(n) nb-char+
    //Consumer: every leading blank line at at most n spaces then a break
    //(each contributing one line feed to the accumulated text), then one
    //line of exactly n leading spaces followed by one or more nb-chars
    //(extra spaces are text). The class ends after the last nb-char: the
    //following break is consumed by b-nb-literal-next or b-chomped-last.
    class qor_pp_module_interface(QOR_YAML) l_nb_literal_text final : public ParserState, public ScalarLineTextBase, public BlockBlankLineProbeBase
    {
    public:
        l_nb_literal_text(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~l_nb_literal_text() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LITERAL_L_NB_LITERAL_TEXT
