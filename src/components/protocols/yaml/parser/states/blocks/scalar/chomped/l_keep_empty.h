// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_L_KEEP_EMPTY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_L_KEEP_EMPTY

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "chomped_empty_tail_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-keep-empty(n) ::= l-empty(n,BLOCK-IN)* l-trail-comments(n)?
    //Consumer: every following blank line of the l-empty(n,BLOCK-IN) shape
    //up to n leading spaces then one break, each contributing one line feed
    //to the accumulated text (KEEP keeps every trailing break); then
    //optionally the same trailing-comment tail as l-strip-empty.
    class qor_pp_module_interface(QOR_YAML) l_keep_empty final : public ParserState, public ChompedEmptyTailBase
    {
    public:
        l_keep_empty(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~l_keep_empty() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_L_KEEP_EMPTY
