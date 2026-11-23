// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_INDENTED_NODE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_INDENTED_NODE_BASE

#include "../../env.h"
#include "block_shape_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the absorbed s-l+block-indented /
    //s-l+block-node probe machinery of the block entry classes.
    class qor_pp_module_interface(QOR_YAML) BlockIndentedNodeBase : public BlockShapeProbeBase
    {
    protected:
        BlockIndentedNodeBase() = default;
        ~BlockIndentedNodeBase() = default;

        //Same-line probe kinds: what the content after the entry indicator
        //and its inline s-indent run is.
        enum ESameKind
        {
            K_END = 0,      //line end / EOS / comment: no same-line content
            K_SEQ = 1,      //compact sequence start ('-' + white/EOL)
            K_MAP = 2,      //compact mapping start (a c-mapping-value follows
                            //the implicit key on the rest of the line)
            K_LITERAL = 3,  //'|'
            K_FOLDED = 4,   //'>'
            K_FLOW = 5,     //flow/properties/plain content (s-l+flow-in-block)
            K_PROPS = 6     //c-ns-properties and nothing else on the line
        };

        //Next-line probe kinds: what the content line at the front position is.
        enum ENextKind
        {
            N_EOS = 0,      //end of stream (position already at line start)
            N_SEQ = 1,      //sequence entry shape at the line's indent
            N_MAP = 2,      //map entry shape (explicit '?' or key + ':')
            N_LITERAL = 3,  //'|' at the line's indent
            N_FOLDED = 4,   //'>' at the line's indent
            N_PROP = 5,     //c-ns-properties start at the line's indent
            N_FLOW = 6      //anything else (the flow/plain node branch)
        };

        //Probe result carried across a commit boundary: kind, the inline
        //s-indent run before the branch content, folded vs literal.
        int m_kind{0};
        size_t m_sp{0};
        bool m_folded{false};

        //Classify the same-line content at the view front: the kind with
        //the inline space-run length in sp, K_END for a line end, comment
        //or EOS. -1 = more data. Nothing consumed.
        static int SameLineProbe(YamlEnv& e, size_t& sp);

        //Classify the content line at the view front (callers run
        //s-l-comments first): kind with the line's indent in ind; a
        //document-marker line reports N_FLOW and needs the caller's
        //AtDocMarker check. -1 = more data. Nothing consumed.
        static int NextLineProbe(YamlEnv& e, size_t& ind);

        //1 = c-ns-properties starts at the view front ('!' tag or '&' anchor).
        static int PropertyStartAt(YamlEnv& e);

        //After c-ns-properties: 0 = the line carries nothing but
        //s-white/comment/line-break/EOS; 1 = node content follows on the
        //same line, ws = the leading s-white run. -1 = more data.
        static int PropsLineEnds(YamlEnv& e, size_t& ws);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_INDENTED_NODE_BASE
