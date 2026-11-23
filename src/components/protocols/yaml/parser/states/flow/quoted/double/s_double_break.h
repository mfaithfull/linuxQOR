// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_DOUBLE_S_DOUBLE_BREAK
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_DOUBLE_S_DOUBLE_BREAK

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/text_accumulator_base.h"
#include "../../../base/flow_line_fold_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //s-double-break(n) ::= s-double-escaped(n) | s-flow-folded(n)
    //Consumer: one of the two break productions, chosen by lookahead.
    class qor_pp_module_interface(QOR_YAML) s_double_break final : public ParserState, public TextAccumulatorBase, public FlowLineFoldProbeBase
    {
    public:
        s_double_break(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~s_double_break() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        int m_branch{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_DOUBLE_S_DOUBLE_BREAK
