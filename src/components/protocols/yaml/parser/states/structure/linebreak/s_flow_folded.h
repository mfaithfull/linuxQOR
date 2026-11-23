// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_S_FLOW_FOLDED
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_S_FLOW_FOLDED

#include "../../../tokens.h"
#include "../../../env.h"
#include "../context.h"
#include "../../base/char_run_probe_base.h"
#include "../../base/exact_space_run_base.h"
#include "blank_line_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //s-flow-folded(n) ::= s-separate-in-line? b-l-folded(n,FLOW-IN)
    //s-flow-line-prefix(n). Consumer: inline white to a break, the fold, prefix.
    class qor_pp_module_interface(QOR_YAML) s_flow_folded final : public ParserState, public CharRunProbeBase, public BlankLineProbeBase, public ExactSpaceRunBase
    {
    public:
        s_flow_folded(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_flow_folded() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        size_t m_blanks{0};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_S_FLOW_FOLDED
