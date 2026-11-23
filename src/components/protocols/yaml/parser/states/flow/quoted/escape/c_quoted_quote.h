// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_ESCAPE_C_QUOTED_QUOTE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_ESCAPE_C_QUOTED_QUOTE

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/text_accumulator_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-quoted-quote ::= "''"
    //Consumer: the doubled single quote; appends one quote character (line 782).
    class qor_pp_module_interface(QOR_YAML) c_quoted_quote final : public ParserState, public TextAccumulatorBase
    {
    public:
        c_quoted_quote(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~c_quoted_quote() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_ESCAPE_C_QUOTED_QUOTE
