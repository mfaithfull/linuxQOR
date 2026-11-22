// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <cstdio>

#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/debug.h"

#include "value.h"
#include "../../nodes/value.h"

//Streaming root per D6/D7: one l-yaml-stream (grammar section 9) over the
//shared YamlEnv consumes the whole code point buffer. The stream completes
//only at true end-of-stream (YamlEnv::AtEnd), the workflow re-enters this
//state only after the stream has popped itself (D5), and grammar errors
//latch through Serious thrown anywhere in the cluster (D7). The last
//document's node is wrapped in a ValueNode for the reader's one-node
//contract.

namespace qor { namespace protocols { namespace yaml {

    value::value(Parser* parser) :
        ParserState(parser, static_cast<uint64_t>(yamlToken::value))
    {
        Enter = [this]()
        {
            Run();
        };
        Resume = [this]()
        {
            Run();
        };
    }

    value::~value() noexcept = default;

    void value::Prepare()
    {
        //Nodes are created whole in Finish(); nothing to push up front.
    }

    void value::Emit()
    {
        log::debug("Emiting a Value:");
    }

    void value::Fail()
    {
        //Grammar failures latch at the parser through the thrown Serious;
        //there is nothing prepared here to undo.
    }

    void value::Run()
    {
        if(m_finished)
        {
            m_result.code = Result::SUCCESS;
            return;
        }
        if(!m_started)
        {
            m_env.Init(static_cast<pipeline::BufferContext<uint32_t>*>(GetParser()->GetContext()));
            m_started = true;
        }
        if(!m_childPending)
        {
            m_child = new_ref<l_yaml_stream>(GetParser(), &m_env);
            m_childPending = true;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        //Re-entry with the child pending: the stream has completed and
        //popped itself, which it only does at true end-of-stream.
        Finish();
    }

    void value::Finish()
    {
        if(m_finished)
        {
            return;
        }
        m_finished = true;
        auto document = m_env.m_lastDoc;
        if(document.IsNull())
        {
            document = m_env.MakeNull();
        }
        auto valueNode = new_ref<ValueNode>();
        //The node contract copies the model, but the document node's own
        //tag and anchor live on the Value wrapper: carry them across too,
        //otherwise a root-level tagged/anchored node loses them at the
        //reader boundary (D8).
        valueNode->GetObject()->SetValue(document->GetValue());
        if(!document->GetTag().empty())
        {
            valueNode->GetObject()->SetTag(document->GetTag());
        }
        if(!document->GetAnchor().empty())
        {
            valueNode->GetObject()->SetAnchor(document->GetAnchor());
        }
        //The %YAML version the last document declared (1.x minor != 2 was
        //tolerated with a warning) is preserved on the exported document
        //root, so the object model carries the declared version through
        //the reader boundary.
        if(m_env.m_version.m_seen)
        {
            valueNode->GetObject()->SetYamlVersion(m_env.m_version.m_major, m_env.m_version.m_minor);
        }
        GetParser()->PushNode(valueNode);
        m_result.code = Result::SUCCESS;
        m_result.token = m_token;
        m_result.length = m_env.ConsumedTotal();
        Workflow()->PopStep();
    }

}}} //qor::protocols::yaml
