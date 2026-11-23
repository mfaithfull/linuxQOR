// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_B_L_TRIMMED
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_B_L_TRIMMED

#include "../../../tokens.h"
#include "../../../env.h"
#include "../context.h"
#include "blank_line_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //b-l-trimmed(n,c) ::= b-non-content l-empty(n,c)+
    //Consumer: one line break then one or more blank lines, greedily.
    class qor_pp_module_interface(QOR_YAML) b_l_trimmed final : public ParserState, public BlankLineProbeBase
    {
    public:
        b_l_trimmed(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~b_l_trimmed() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        size_t m_blanks{0};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_B_L_TRIMMED
