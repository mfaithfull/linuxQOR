// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/quoted/scalar/c_double_quoted.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SCALAR_C_DOUBLE_QUOTED
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SCALAR_C_DOUBLE_QUOTED

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../quoted_scalar_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-double-quoted(n,c) ::= c-double-quote nb-double-text(n,c) c-double-quote
    //Consumer: the open quote, the body (one-line for the key contexts,
    //multi-line otherwise), the closing quote. At finish the accumulated
     //text becomes a string model value applied through the env (pending
     //anchor/tag) onto the innermost open container; the container is not
     //popped (D4).
    //An unclosed scalar at EOS latches a grammar error (D7).
    class qor_pp_module_interface(QOR_YAML) c_double_quoted final : public ParserState, public QuotedScalarBase
    {
    public:
        c_double_quoted(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_double_quoted() noexcept;

    private:
        void Run();
        void BuildBodyChild(Parser* parser) override;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SCALAR_C_DOUBLE_QUOTED
