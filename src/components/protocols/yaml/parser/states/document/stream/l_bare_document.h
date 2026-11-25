// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/document/stream/l_bare_document.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_BARE_DOCUMENT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_BARE_DOCUMENT

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/indent_shape_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-bare-document ::= s-l+block-node(-1,BLOCK-IN) excluding
    //c-forbidden content
    //Document node: called at a content-line start (after l-document-
    //prefix or the explicit document's s-separate). The absorbed
    //s-l+block-node machine dispatches by bounded lookahead (D2): a
    //marker line or EOS gives the empty node; '-' starts a block sequence
    //frame pinned to its column; the map-entry shape starts a block
    //mapping frame; '|'/ '>' start the block-scalar chain at the line's
     //column; anything else is the flow/properties/plain node. The node
     //attaches to the Document open-container entry the stream pushed;
     //this class owns no open-container entry.
    class qor_pp_module_interface(QOR_YAML) l_bare_document final : public ParserState, public IndentShapeProbeBase
    {
    public:
        l_bare_document(Parser* parser, YamlEnv* env);
        virtual ~l_bare_document() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        bool m_folded{false};
        size_t m_n{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_BARE_DOCUMENT
