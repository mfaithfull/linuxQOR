// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_SEPARATOR_S_SEPARATE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_SEPARATOR_S_SEPARATE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../context.h"
#include "separator_lines_phase_base.h"

namespace qor { namespace protocols { namespace yaml {

    //s-separate(n,BLOCK-OUT|BLOCK-IN|FLOW-OUT|FLOW-IN) ::= s-separate-lines(n);
    //key contexts ::= s-separate-in-line (D1 collapse). Consumer per context.
    class qor_pp_module_interface(QOR_YAML) s_separate final : public ParserState, public SeparatorLinesPhaseBase
    {
    public:
        s_separate(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~s_separate() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_SEPARATOR_S_SEPARATE
