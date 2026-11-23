// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_ESCAPE_S_DOUBLE_ESCAPED
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_ESCAPE_S_DOUBLE_ESCAPED

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/flow_line_fold_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //s-double-escaped(n) ::= s-white* c-escape b-non-content l-empty(n,FLOW-IN)*
    //s-flow-line-prefix(n). Consumer: the escaped line break; appends nothing.
    class qor_pp_module_interface(QOR_YAML) s_double_escaped final : public ParserState, public FlowLineFoldProbeBase
    {
    public:
        s_double_escaped(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_double_escaped() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_ESCAPE_S_DOUBLE_ESCAPED
