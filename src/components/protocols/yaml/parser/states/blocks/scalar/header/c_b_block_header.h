// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_HEADER_C_B_BLOCK_HEADER
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_HEADER_C_B_BLOCK_HEADER

#include "../../../../tokens.h"
#include "../../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //c-b-block-header(t) ::= (c-indentation-indicator c-chomping-indicator(t)
    //                        | c-chomping-indicator(t) c-indentation-indicator)
    //                        s-b-comment
    //Consumer: at most one indentation digit and at most one chomp
    //indicator, in either order, both optional (CLIP mode and auto indent
    //when neither is present); the constructor records the parent block
    //indentation n in m_blockScalar.m_parentIndent and resets the header
    //result, then the chain runs s-b-comment. A second indicator character
    //is left unconsumed for s-b-comment to reject (strict, D7).
    class qor_pp_module_interface(QOR_YAML) c_b_block_header final : public ParserState
    {
    public:
        c_b_block_header(Parser* parser, YamlEnv* env, size_t n);
        virtual ~c_b_block_header() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_HEADER_C_B_BLOCK_HEADER
