// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_DOUBLE_NB_DOUBLE_ONE_LINE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_DOUBLE_NB_DOUBLE_ONE_LINE

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/double_escape_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //nb-double-one-line ::= nb-double-char*
    //Consumer: one greedy double-quoted character run (whitespace included).
    class qor_pp_module_interface(QOR_YAML) nb_double_one_line final : public ParserState, public DoubleEscapeFrameBase
    {
    public:
        nb_double_one_line(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~nb_double_one_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_DOUBLE_NB_DOUBLE_ONE_LINE
