// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_INDENT_LESS_THAN
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_LESS_THAN

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //s-indent-less-than(1) ::= <empty> ; (n+1) ::= s-space s-indent-less-than(n)
    //<empty>. Condition: current column < n; no commit, latches on failure.
    class qor_pp_module_interface(QOR_YAML) s_indent_less_than final : public ParserState
    {
    public:
        s_indent_less_than(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_indent_less_than() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_INDENT_LESS_THAN
