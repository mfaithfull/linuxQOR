// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/lines/l_nb_same_lines.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LINES_L_NB_SAME_LINES
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LINES_L_NB_SAME_LINES

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/text_accumulator_base.h"
#include "../../../base/block_blank_line_probe_base.h"
#include "../../../base/block_scalar_line_shape_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-nb-same-lines(n) ::= l-empty(n,BLOCK-IN)*
    //                       (l-nb-folded-lines | l-nb-spaced-lines)
    //Frame: consumes each leading blank line (one line feed each), then
    //the run type chosen by the first following text line: s-white at
    //column n selects the spaced run, otherwise the folded run.
    class qor_pp_module_interface(QOR_YAML) l_nb_same_lines final : public ParserState, public TextAccumulatorBase, public BlockScalarLineShapeBase
    {
    public:
        l_nb_same_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~l_nb_same_lines() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LINES_L_NB_SAME_LINES
