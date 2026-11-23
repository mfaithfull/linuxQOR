// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_NB_SINGLE_CHAR
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_NB_SINGLE_CHAR

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "single_quoted_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //nb-single-char ::= c-quoted-quote | (nb-json - c-single-quote)
    //Consumer: exactly one single-quoted character, whitespace included.
    class qor_pp_module_interface(QOR_YAML) nb_single_char final : public ParserState, public SingleQuotedFrameBase
    {
    public:
        nb_single_char(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~nb_single_char() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_NB_SINGLE_CHAR
