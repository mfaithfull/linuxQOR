// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/document/stream/l_yaml_stream.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_YAML_STREAM
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_YAML_STREAM

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/document_marker_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-yaml-stream ::= l-document-prefix* l-any-document?
    //   ( ( l-document-suffix+ l-document-prefix* l-any-document? )
    //   | c-byte-order-mark | l-comment | l-explicit-document )*
    //Stream frame (the root's own production): prefix, document (pushing
    //one Document open-container entry per document, popping it and
    //emitting its DocumentNode when the document completes), then the
    //suffix/prefix/document tail loop. A content line that starts no legal
    //tail production latches (D7: no second bare document without '...').
    //Ends at EOS having emitted one DocumentNode per document (the root
    //value state adds the null-document node when the stream is empty).
    class qor_pp_module_interface(QOR_YAML) l_yaml_stream : public ParserState, public DocumentMarkerProbeBase
    {
    public:
        l_yaml_stream(Parser* parser, YamlEnv* env);
        virtual ~l_yaml_stream() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        bool m_suffixed{false};
        //True while a document child pushed by this frame is running: only
        //the completion of that child pops its Document open-container
        //entry and emits its DocumentNode (phase 2 also resumes after the
        //suffix loop, which must not pop or emit).
        bool m_docPending{false};
        //The Document currently open for the pending document child.
        ref_of<model::yaml::Document>::type m_doc;
        ref_of<ParserState>::type m_child;
    };

}}}//qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_YAML_STREAM
