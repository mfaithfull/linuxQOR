// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SCALAR_C_SINGLE_QUOTED
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SCALAR_C_SINGLE_QUOTED

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"

namespace qor { namespace protocols { namespace yaml {

    //c-single-quoted(n,c) ::= c-single-quote nb-single-text(n,c) c-single-quote
    //Consumer: the open quote, the body (one-line for the key contexts,
    //multi-line otherwise), the closing quote; the accumulated text becomes
    //a string value applied through the env (D8) onto the parent-pushed
    //slot, which is not popped (D4). Unclosed at EOS latches an error (D7).
    class qor_pp_module_interface(QOR_YAML) c_single_quoted final : public ParserState
    {
    public:
        c_single_quoted(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_single_quoted() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        std::string m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SCALAR_C_SINGLE_QUOTED
