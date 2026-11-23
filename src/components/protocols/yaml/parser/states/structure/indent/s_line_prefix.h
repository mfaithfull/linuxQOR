// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_LINE_PREFIX
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_LINE_PREFIX

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/char_run_probe_base.h"
#include "../../base/exact_space_run_base.h"
#include "../context.h"

namespace qor { namespace protocols { namespace yaml {

    //s-line-prefix(n,BLOCK-*) ::= s-block-line-prefix(n) ; (FLOW-*) ::=
    //s-flow-line-prefix(n). Consumer: n spaces, then optional inline white.
    class qor_pp_module_interface(QOR_YAML) s_line_prefix final : public ParserState, public CharRunProbeBase, public ExactSpaceRunBase
    {
    public:
        s_line_prefix(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~s_line_prefix() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_LINE_PREFIX
