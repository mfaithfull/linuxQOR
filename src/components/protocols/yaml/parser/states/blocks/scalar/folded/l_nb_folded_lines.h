// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/folded/l_nb_folded_lines.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_FOLDED_L_NB_FOLDED_LINES
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_FOLDED_L_NB_FOLDED_LINES

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/text_accumulator_base.h"
#include "../../../base/block_blank_line_probe_base.h"
#include "../../../base/block_scalar_line_shape_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-nb-folded-lines(n) ::= s-nb-folded-text(n)
    //                         (b-l-folded(n,BLOCK-IN) s-nb-folded-text(n))*
    //Consumer: the first folded line, then every following fold provably
    //joined to another folded line (a break plus complete blank lines
    //followed by an n-indented ns-char line). The pusher computes the fold:
    //no blanks contributes one space, k blanks contribute k line feeds.
    class qor_pp_module_interface(QOR_YAML) l_nb_folded_lines final : public ParserState, public TextAccumulatorBase, public BlockScalarLineShapeBase
    {
    public:
        l_nb_folded_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~l_nb_folded_lines() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_FOLDED_L_NB_FOLDED_LINES
