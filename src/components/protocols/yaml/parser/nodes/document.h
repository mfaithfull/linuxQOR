// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/nodes/document.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_NODES_DOCUMENT
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_NODES_DOCUMENT

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/components/data/parser/node.h"
#include "../tokens.h"
#include "../env.h"
#include "../../model/document.h"

namespace qor { namespace protocols { namespace yaml {

    //One node per completed document in the stream (l-yaml-stream emits it
    //when the document's open-container entry pops). The node owns the
    //reference to the model::yaml::Document: the document root, tag/anchor
    //properties, and per-document %YAML version live on that model, so the
    //node carries the whole document across the reader boundary without
    //copying the model (aliases inside the document keep their identity).
    class DocumentNode final : public NodeAdapter< model::yaml::Document >
    {
    public:

        DocumentNode(const ref_of< model::yaml::Document >::type& document)
            : NodeAdapter< model::yaml::Document >(document, static_cast<uint64_t>(yamlToken::document)){ }
        virtual ~DocumentNode() noexcept = default;
    };

    //Emit one document node for the document that just completed: stamp the
    //document-scoped %YAML version onto the Document (before the next
    //document open resets the directive frame), add it to the stream, and push
    //it onto the parser's node stack. Shared by the stream production
    //(parser/states/document/stream/l_yaml_stream.cpp) and the root value
    //state's empty-stream fallback (states/value.cpp).
    inline ref_of<DocumentNode>::type MakeDocumentNode(Parser* parser, YamlEnv& e, const ref_of<model::yaml::Document>::type& document)
    {
        ref_of<model::yaml::Document>::type doc = document;
        if(doc.IsNull())
        {
            doc = new_ref<model::yaml::Document>();
        }
        if(e.m_version.m_seen)
        {
            doc->SetYamlVersion(e.m_version.m_major, e.m_version.m_minor);
        }
        e.m_stream.AddDocument(doc);
        auto node = new_ref<DocumentNode>(doc);
        parser->PushNode(node);
        return node;
    }

}}}//qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_NODES_DOCUMENT
