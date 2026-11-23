// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_HEADER_C_INDENTATION_INDICATOR
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_HEADER_C_INDENTATION_INDICATOR

#include "../../../../tokens.h"
#include "../../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //c-indentation-indicator ::= [x31-x39]
    //Consumer: exactly one indentation digit '1'-'9'; records it in
    //m_blockScalar.m_explicitDigit. Any other front item latches (strict, D7).
    class qor_pp_module_interface(QOR_YAML) c_indentation_indicator final : public ParserState
    {
    public:
        c_indentation_indicator(Parser* parser, YamlEnv* env);
        virtual ~c_indentation_indicator() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_HEADER_C_INDENTATION_INDICATOR
