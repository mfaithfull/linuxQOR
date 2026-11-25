// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/spaced/l_nb_spaced_lines.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_SPACED_L_NB_SPACED_LINES
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_SPACED_L_NB_SPACED_LINES

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/text_accumulator_base.h"
#include "../../../base/block_blank_line_probe_base.h"
#include "../../../base/block_scalar_line_shape_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-nb-spaced-lines(n) ::= s-nb-spaced-text(n)
    //                         (b-l-spaced(n) s-nb-spaced-text(n))*
    //Consumer: the first spaced line, then every following break provably
    //joined to another spaced line; each such join contributes line feeds
    //as in b-l-spaced.
    class qor_pp_module_interface(QOR_YAML) l_nb_spaced_lines final : public ParserState, public TextAccumulatorBase, public BlockScalarLineShapeBase
    {
    public:
        l_nb_spaced_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~l_nb_spaced_lines() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_SPACED_L_NB_SPACED_LINES
