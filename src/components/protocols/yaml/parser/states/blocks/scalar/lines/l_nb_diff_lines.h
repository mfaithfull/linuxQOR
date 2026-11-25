// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/lines/l_nb_diff_lines.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LINES_L_NB_DIFF_LINES
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LINES_L_NB_DIFF_LINES

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/text_accumulator_base.h"
#include "../../../base/block_blank_line_probe_base.h"
#include "../../../base/block_scalar_line_shape_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-nb-diff-lines(n) ::= l-nb-same-lines(n)
    //                       (b-as-line-feed l-nb-same-lines(n))*
    //Frame: one same-lines group, then every following join provably
    //reaching another group (the same-lines groups must differ in their
    //first line's shape or the star cannot re-enter); each join break
    //contributes one line feed.
    class qor_pp_module_interface(QOR_YAML) l_nb_diff_lines final : public ParserState, public TextAccumulatorBase, public BlockScalarLineShapeBase
    {
    public:
        l_nb_diff_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~l_nb_diff_lines() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LINES_L_NB_DIFF_LINES
