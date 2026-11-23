// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_L_STRIP_EMPTY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_L_STRIP_EMPTY

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "chomped_empty_tail_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-strip-empty(n) ::= (s-indent-less-or-equal(n) b-non-content)*
    //                     l-trail-comments(n)?
    //Consumer: every following blank line whose space run is at most n
    //spaces and which ends in one break (the s-indent-less-or-equal operand
    //is the consuming up-to-n space run; a tab or EOS after the spaces
    //ends the star); then optionally one trailing comment line at indent
    //less than n (l-trail-comments). Breaks contribute nothing to the text.
    class qor_pp_module_interface(QOR_YAML) l_strip_empty final : public ParserState, public ChompedEmptyTailBase
    {
    public:
        l_strip_empty(Parser* parser, YamlEnv* env, size_t n);
        virtual ~l_strip_empty() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_L_STRIP_EMPTY
