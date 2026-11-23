// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_ESCAPE_NB_DOUBLE_CHAR
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_ESCAPE_NB_DOUBLE_CHAR

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/double_escape_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //nb-double-char ::= c-ns-esc-char | (nb-json - c-escape - c-double-quote)
    //Consumer: exactly one double-quoted character, decoded to the accumulator.
    class qor_pp_module_interface(QOR_YAML) nb_double_char final : public ParserState, public DoubleEscapeFrameBase
    {
    public:
        nb_double_char(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~nb_double_char() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_ESCAPE_NB_DOUBLE_CHAR
