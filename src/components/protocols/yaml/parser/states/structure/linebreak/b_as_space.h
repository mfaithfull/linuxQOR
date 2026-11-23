// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_B_AS_SPACE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_B_AS_SPACE

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //b-as-space ::= b-break. Consumer: exactly one line break (CRLF as one).
    class qor_pp_module_interface(QOR_YAML) b_as_space final : public ParserState
    {
    public:
        b_as_space(Parser* parser, YamlEnv* env);
        virtual ~b_as_space() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_B_AS_SPACE
