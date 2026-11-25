// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/document/stream/l_yaml_stream.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "l_yaml_stream.h"
#include "../../wire.h"
#include "../affix/l_document_prefix.h"
#include "../affix/l_document_suffix.h"
#include "l_any_document.h"
#include "l_explicit_document.h"
#include "../../../nodes/document.h"

//Document stream productions (grammar section 9, lines 1491-1574). The
//stream frame drives prefix/document/suffix per the production; each
//document gets one Document open-container entry (pushed here, popped here
//when the document child completes). On completion the stream stamps the
//document-scoped %YAML version on the root node and emits one DocumentNode
//per document onto the parser's node stack (MakeDocumentNode), so every
//document in the stream reaches the reader, not just the last. Every
//handler is phase-based and idempotent (D3); the document marker lookahead
//is strict (D7): '---'/'...' match only as whole marker lines, and the
//bare document's content never crosses one. The s-l+block-node(-1,BLOCK-IN)
//dispatcher is absorbed into l_bare_document on the landed class set (see
//its header).

namespace qor { namespace protocols { namespace yaml {

namespace
{
    //Push one Document open-container entry (the node the document produces
    //lands in that Document's root). Anchors are scoped to their document
    //(YAML 1.2 section 6.10.2: "anchor names are unique inside a single
    //document... two documents may use the same anchor name independently"),
    //so each new document starts with an empty anchor table; an alias in a
    //later document may not resolve an anchor defined in an earlier one.
    //Directive state is scoped the same way (YAML 1.2 section 6.8: "the
    //scope of a directive is a single document... after the end of that
    //document, the directives... are no longer in scope"), so the version
    //frame and the document-scope frame (%TAG handles, anchors) are reset
    //per document (the reset runs before the document's own directives are
    //parsed): a shorthand tag in a later document may not resolve a handle
    //declared in an earlier one, its %TAG duplicate check starts fresh, and
    //the version-directive state does not carry over.
    ref_of<model::yaml::Document>::type PushDocument(YamlEnv& e, bool explicitStart)
    {
        e.m_docScope.Reset();
        e.m_version.Reset();
        auto doc = new_ref<model::yaml::Document>();
        doc->m_explicitStart = explicitStart;
        e.PushOpen(doc);
        return doc;
    }
}

l_yaml_stream::l_yaml_stream(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &l_yaml_stream::Run);
}

l_yaml_stream::~l_yaml_stream() noexcept = default;

void l_yaml_stream::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<l_document_prefix>(GetParser(), m_env);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //l-any-document? (after l-document-prefix*): EOS ends the stream
        //without a document; the Document open-container entry captures the
        //root node.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                m_result.code = Result::SUCCESS;
                Workflow()->PopStep();
                return;
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        bool explicitStart = false;
        if(e.At(0) == '%' /*c-directive*/)
        {
            e.Ensure(2);
            if(e.ViewSize() < 2)
            {
                if(!e.AtEnd())
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
            }
            else if(!(YamlEnv::IsSpace(e.At(1)) || YamlEnv::IsEol(e.At(1))))
            {
                explicitStart = true;
            }
        }
        else
        {
            const int marker = e.AtDocMarker();
            if(marker < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(marker == 1)
            {
                explicitStart = true;
            }
        }
        m_doc = PushDocument(e, explicitStart);
        m_docPending = true;
        m_child = new_ref<l_any_document>(GetParser(), m_env);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        //Document child done (the ONLY phase 2 entry with m_docPending:
        //the suffix-loop and chrome re-entries below re-enter phase 2
        //without a pending document): decide the document suffix first,
        //then pop its Document open-container entry and emit its
        //DocumentNode before the next document open resets the
        //directive frame. Then the stream tail: l-document-suffix+ loops
        //here, then prefix*/any-document? may start another document;
        //the bare tail alternatives are the explicit document (a marker
        //line) and mid-stream BOM/comment chrome. Anything else at
        //content latches (D7).
        const int dots = DotsMarkerAt(e);
        if(dots < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(m_docPending)
        {
            m_docPending = false;
            e.PopOpen();
            if(m_doc.IsNotNull())
            {
                m_doc->m_explicitEnd = (dots == 1);
            }
            MakeDocumentNode(GetParser(), e, m_doc);
            m_doc = ref_of<model::yaml::Document>::type();
        }
        if(dots == 1)
        {
            m_suffixed = true;
            m_child = new_ref<l_document_suffix>(GetParser(), m_env);
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(m_suffixed)
        {
            //l-document-suffix+ done: the prefix* l-any-document? tail of
            //the same star iteration (a bare document after '...' is
            //legal; phase 1 handles EOS). A BOM here is inside the
            //stream: c-forbidden (D7).
            e.Ensure(1);
            if(e.ViewSize() > 0 && e.At(0) == 0xFEFF /*c-byte-order-mark*/)
            {
                throw Serious("yaml grammar: c-forbidden byte-order mark inside the stream");
            }
            m_suffixed = false;
            m_child = new_ref<l_document_prefix>(GetParser(), m_env);
            m_phase = 1;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                m_result.code = Result::SUCCESS;
                Workflow()->PopStep();
                return;
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == 0xFEFF /*c-byte-order-mark*/)
        {
            //Only the stream-start prefix may carry a BOM; after the
            //first document it is c-forbidden content (D7).
            throw Serious("yaml grammar: c-forbidden byte-order mark inside the stream");
        }
        const int marker = e.AtDocMarker();
        if(marker < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(marker == 1)
        {
            m_doc = PushDocument(e, true);
            m_docPending = true;
            m_child = new_ref<l_explicit_document>(GetParser(), m_env);
            m_phase = 2;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.AtCommentStart())
        {
            m_child = new_ref<l_document_prefix>(GetParser(), m_env);
            m_phase = 1;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        throw Serious("yaml grammar: l-yaml-stream document without '...' before further content");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
