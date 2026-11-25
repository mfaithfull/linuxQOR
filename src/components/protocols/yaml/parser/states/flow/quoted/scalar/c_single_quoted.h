// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/quoted/scalar/c_single_quoted.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SCALAR_C_SINGLE_QUOTED
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SCALAR_C_SINGLE_QUOTED

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../quoted_scalar_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-single-quoted(n,c) ::= c-single-quote nb-single-text(n,c) c-single-quote
    //Consumer: the open quote, the body (one-line for the key contexts,
     //multi-line otherwise), the closing quote; the accumulated text becomes
     //a string value applied through the env (D8) onto the innermost open
     //container, which is not popped (D4). Unclosed at EOS latches an
     //error (D7).
    class qor_pp_module_interface(QOR_YAML) c_single_quoted final : public ParserState, public QuotedScalarBase
    {
    public:
        c_single_quoted(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_single_quoted() noexcept;

    private:
        void Run();
        void BuildBodyChild(Parser* parser) override;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SCALAR_C_SINGLE_QUOTED
