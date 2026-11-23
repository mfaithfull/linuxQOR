// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_SPACED_B_L_SPACED
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_SPACED_B_L_SPACED

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/text_accumulator_base.h"
#include "../../../base/block_blank_line_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //b-l-spaced(n) ::= b-as-line-feed l-empty(n,BLOCK-IN)*
    //Consumer: the one break ending a spaced line plus every following
    //complete blank line; pushed only when another spaced line follows
    //provably. The break and each blank line contribute one line feed each
    //to the text (computed by the pusher).
    class qor_pp_module_interface(QOR_YAML) b_l_spaced final : public ParserState, public TextAccumulatorBase, public BlockBlankLineProbeBase
    {
    public:
        b_l_spaced(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~b_l_spaced() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_SPACED_B_L_SPACED
