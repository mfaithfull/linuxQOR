// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_INDENT_LESS_OR_EQUAL
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_INDENT_LESS_OR_EQUAL

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //s-indent-less-or-equal(0) ::= <empty> ; (n+1) ::= s-space
    //(n) <empty>. Condition: current column <= n; no commit, latches fail.
    class qor_pp_module_interface(QOR_YAML) s_indent_less_or_equal final : public ParserState
    {
    public:
        s_indent_less_or_equal(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_indent_less_or_equal() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_INDENT_LESS_OR_EQUAL
