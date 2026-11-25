// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/base/block_node_chain_base.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_NODE_CHAIN_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_NODE_CHAIN_BASE

#include "../../tokens.h"
#include "../../env.h"
#include "../structure/context.h"
#include "block_indented_node_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the absorbed s-l+block-indented /
    //s-l+block-node node chain (phases 1-9) of the four block entry states.
    class qor_pp_module_interface(QOR_YAML) BlockNodeChainBase : public BlockIndentedNodeBase
    {
    protected:
        //ctx is the s-l+block-indented context (BLOCK-OUT allows a following
        //sequence at column n); allowCompact enables the same-line compact
        //branches; label names the production in the properties throws.
        BlockNodeChainBase(YamlEnv* env, size_t n, EContext ctx, int allowCompact, const char* label);
        ~BlockNodeChainBase() = default;

        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;

        //Advance phases 1-9. true = resume later (a child was pushed or the
        //view is short); false = the node completed (caller pops).
        bool RunNodeChain(Parser* parser, Fastflow* wf);

    private:
        const EContext m_ctx;
        const int m_allowCompact;
        const char* m_label;

        //Following content at column ind can host the node: deeper than n
        //always, at n only for a sequence in the BLOCK-OUT context.
        bool AtColumnLegal(int kind, size_t ind) const;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_NODE_CHAIN_BASE
