// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_L_TRAIL_COMMENTS
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_L_TRAIL_COMMENTS

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "chomped_empty_tail_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-trail-comments(n) ::= s-indent-less-than(n) c-nb-comment-text
    //                        b-comment l-comment*
    //Consumer: one comment line whose space run is strictly less than n
    //spaces, then every following comment or blank line (l-comment*, any
    //indent) up to the first content line or EOS. Pushed only when the
    //comment line is provable; the condition operand then latches.
    class qor_pp_module_interface(QOR_YAML) l_trail_comments final : public ParserState, public ChompedEmptyTailBase
    {
    public:
        l_trail_comments(Parser* parser, YamlEnv* env, size_t n);
        virtual ~l_trail_comments() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_L_TRAIL_COMMENTS
