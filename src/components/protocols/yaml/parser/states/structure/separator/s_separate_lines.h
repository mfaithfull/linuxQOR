// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_SEPARATOR_S_SEPARATE_LINES
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_SEPARATOR_S_SEPARATE_LINES

#include "../../../tokens.h"
#include "../../../env.h"
#include "separator_lines_phase_base.h"

namespace qor { namespace protocols { namespace yaml {

    //s-separate-lines(n) ::= (s-l-comments s-flow-line-prefix(n))
    //| s-separate-in-line. Consumer: cross-line separator with n-indent prefix.
    class qor_pp_module_interface(QOR_YAML) s_separate_lines final : public ParserState, public SeparatorLinesPhaseBase
    {
    public:
        s_separate_lines(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_separate_lines() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_SEPARATOR_S_SEPARATE_LINES
