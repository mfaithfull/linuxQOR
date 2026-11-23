// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_FOLDED_S_NB_FOLDED_TEXT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_FOLDED_S_NB_FOLDED_TEXT

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/scalar_line_text_base.h"

namespace qor { namespace protocols { namespace yaml {

    //s-nb-folded-text(n) ::= s-indent(n) ns-char nb-char*
    //Consumer: one folded text line: exactly n leading spaces, one ns-char,
    //then the rest of the line (spaces included) up to but not including
    //the break.
    class qor_pp_module_interface(QOR_YAML) s_nb_folded_text final : public ParserState, public ScalarLineTextBase
    {
    public:
        s_nb_folded_text(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~s_nb_folded_text() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_FOLDED_S_NB_FOLDED_TEXT
