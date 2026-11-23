// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_INDENT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_INDENT

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/exact_space_run_base.h"

namespace qor { namespace protocols { namespace yaml {

    //s-indent(0) ::= <empty> ; s-indent(n+1) ::= s-space s-indent(n).
    //Consumer: commits exactly n spaces; a short match is a violation (D7).
    class qor_pp_module_interface(QOR_YAML) s_indent final : public ParserState, public ExactSpaceRunBase
    {
    public:
        s_indent(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_indent() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_INDENT
