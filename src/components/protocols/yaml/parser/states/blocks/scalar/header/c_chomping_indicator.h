// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_HEADER_C_CHOMPING_INDICATOR
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_HEADER_C_CHOMPING_INDICATOR

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "echomp.h"

namespace qor { namespace protocols { namespace yaml {

    //c-chomping-indicator(STRIP) ::= '-' ; c-chomping-indicator(KEEP) ::= '+'
    //c-chomping-indicator(CLIP) ::= "" (D1 collapse.) Consumer: the mode's
    //indicator character, recording the mode in m_blockScalar.m_chomp; the CLIP
    //instance matches empty and consumes nothing.
    class qor_pp_module_interface(QOR_YAML) c_chomping_indicator final : public ParserState
    {
    public:
        c_chomping_indicator(Parser* parser, YamlEnv* env, EChomp mode);
        virtual ~c_chomping_indicator() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EChomp m_mode;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_HEADER_C_CHOMPING_INDICATOR
