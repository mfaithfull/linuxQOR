// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_B_L_FOLDED
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_B_L_FOLDED

#include "../../../tokens.h"
#include "../../../env.h"
#include "../context.h"
#include "blank_line_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //b-l-folded(n,c) ::= b-l-trimmed(n,c) | b-as-space. Consumer: one break,
    //then blank lines greedily; nothing past them is touched.
    class qor_pp_module_interface(QOR_YAML) b_l_folded final : public ParserState, public BlankLineProbeBase
    {
    public:
        b_l_folded(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~b_l_folded() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        size_t m_blanks{0};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_B_L_FOLDED
