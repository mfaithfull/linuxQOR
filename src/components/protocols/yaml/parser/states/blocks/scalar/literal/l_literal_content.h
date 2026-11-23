// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LITERAL_L_LITERAL_CONTENT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LITERAL_L_LITERAL_CONTENT

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/block_scalar_content_frame_base.h"
#include "../../../base/block_scalar_line_shape_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-literal-content(n,t) ::= (l-nb-literal-text(n) b-nb-literal-next(n)*
    //                            b-chomped-last(t))? l-chomped-empty(n,t)
    //Content frame: chains the text group when provable, then the chomped
    //tail, accumulating into its own text; on completion attaches the
    //finished string node (block scalars are always strings).
    class qor_pp_module_interface(QOR_YAML) l_literal_content final : public ParserState, public BlockScalarContentFrameBase, public BlockScalarLineShapeBase
    {
    public:
        l_literal_content(Parser* parser, YamlEnv* env, size_t n);
        virtual ~l_literal_content() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LITERAL_L_LITERAL_CONTENT
