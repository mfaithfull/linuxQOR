// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_C_FLOW_JSON_CONTENT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_C_FLOW_JSON_CONTENT

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"

namespace qor { namespace protocols { namespace yaml {

    //c-flow-json-content(n,c) ::= c-flow-sequence(n,c) | c-flow-mapping(n,c)
    //                         | c-single-quoted(n,c) | c-double-quoted(n,c)
    //Dispatcher: one code-point lookahead selects the branch; anything else
    //latches (D7).
    class qor_pp_module_interface(QOR_YAML) c_flow_json_content final : public ParserState
    {
    public:
        c_flow_json_content(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_flow_json_content() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_NODE_C_FLOW_JSON_CONTENT
