// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_FLOW_LINE_PREFIX
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_FLOW_LINE_PREFIX

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/char_run_probe_base.h"
#include "../../base/exact_space_run_base.h"

namespace qor { namespace protocols { namespace yaml {

    //s-flow-line-prefix(n) ::= s-indent(n) s-separate-in-line?. Consumer:
    //exactly n spaces then an optional greedy s-white run.
    class qor_pp_module_interface(QOR_YAML) s_flow_line_prefix final : public ParserState, public CharRunProbeBase, public ExactSpaceRunBase
    {
    public:
        s_flow_line_prefix(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_flow_line_prefix() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_FLOW_LINE_PREFIX
