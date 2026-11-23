// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_NODES_DOCUMENT
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_NODES_DOCUMENT

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/components/data/parser/node.h"
#include "../tokens.h"
#include "../env.h"
#include "../../model/value.h"

namespace qor { namespace protocols { namespace yaml {

    //One node per completed document in the stream (l-yaml-stream emits it
    //when the document's RootDoc slot pops). The node owns the reference to
    //the document root's model::yaml::Value: the tag/anchor properties and
    //the per-document %YAML version already live on that wrapper, so the
    //node carries the whole document across the reader boundary without
    //copying the model (aliases inside the document keep their identity).
    class DocumentNode final : public NodeAdapter< model::yaml::Value >
    {
    public:

        DocumentNode(const ref_of< model::yaml::Value >::type& document)
            : NodeAdapter< model::yaml::Value >(document, static_cast<uint64_t>(yamlToken::document)){ }
        virtual ~DocumentNode() noexcept = default;
    };

    //Emit one document node for the document that just completed through
    //the RootDoc slot: stamp the document-scoped %YAML version onto the
    //root node (before the next PushDocSlot resets the directive frame)
    //and push it onto the parser's node stack. Shared by the stream
    //production (parser/states/document/stream/l_yaml_stream.cpp) and the root value state's
    //empty-stream fallback (states/value.cpp).
    inline ref_of<DocumentNode>::type MakeDocumentNode(Parser* parser, YamlEnv& e)
    {
        ref_of<model::yaml::Value>::type document = e.m_lastDoc;
        if(document.IsNull())
        {
            document = e.MakeNull();
        }
        if(e.m_version.m_seen)
        {
            document->SetYamlVersion(e.m_version.m_major, e.m_version.m_minor);
        }
        auto node = new_ref<DocumentNode>(document);
        parser->PushNode(node);
        ++e.m_docCount;
        return node;
    }

}}}//qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_NODES_DOCUMENT
