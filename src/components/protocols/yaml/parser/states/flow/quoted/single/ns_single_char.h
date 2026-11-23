// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_NS_SINGLE_CHAR
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_NS_SINGLE_CHAR

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "single_quoted_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-single-char ::= nb-single-char - s-white
    //Consumer: exactly one non-whitespace single-quoted character.
    class qor_pp_module_interface(QOR_YAML) ns_single_char final : public ParserState, public SingleQuotedFrameBase
    {
    public:
        ns_single_char(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~ns_single_char() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_NS_SINGLE_CHAR
