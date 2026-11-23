// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_ESCAPE_NS_DOUBLE_CHAR
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_ESCAPE_NS_DOUBLE_CHAR

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/double_escape_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-double-char ::= nb-double-char - s-white
    //Consumer: exactly one non-whitespace double-quoted character.
    class qor_pp_module_interface(QOR_YAML) ns_double_char final : public ParserState, public DoubleEscapeFrameBase
    {
    public:
        ns_double_char(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~ns_double_char() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_ESCAPE_NS_DOUBLE_CHAR
