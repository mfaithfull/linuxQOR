// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/value.md

#include "src/configuration/configuration.h"

#include <cstdio>

#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/debug.h"

#include "value.h"
#include "wire.h"
#include "document/stream/l_yaml_stream.h"
#include "../nodes/document.h"

//Streaming root per D6/D7: one l-yaml-stream (grammar section 9) over the
//shared YamlEnv consumes the whole code point buffer. The stream completes
//only at true end-of-stream (YamlEnv::AtEnd), the workflow re-enters this
//state only after the stream has popped itself (D5), and grammar errors
//latch through Serious thrown anywhere in the cluster (D7). The stream
//emits one DocumentNode per completed document onto the framework node
//stack; this state only supplies the fallback null document node for a
//stream that produced no document (empty or blank-only input).

namespace qor { namespace protocols { namespace yaml {

    value::value(Parser* parser) :
        ParserState(parser, static_cast<uint64_t>(yamlToken::value))
    {
        WireRun(*this, &value::Run);
    }

    value::~value() noexcept = default;

    void value::Prepare()
    {
        //Document nodes are emitted by l_yaml_stream per completed document;
        //this state only supplies the empty-stream fallback in Finish().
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
        //l_yaml_stream emitted one DocumentNode per completed document
        //(collected in YamlEnv::m_stream). A stream that produced no
        //document (empty or blank-only input) still gets one null document
        //node, matching the old empty-stream behavior and the reader's
        //document contract.
        if(m_env.m_stream.IsEmpty())
        {
            auto doc = new_ref<model::yaml::Document>();
            doc->Append(m_env.MakeNull());
            MakeDocumentNode(GetParser(), m_env, doc);
        }
        m_result.code = Result::SUCCESS;
        m_result.token = m_token;
        m_result.length = m_env.ConsumedTotal();
        Workflow()->PopStep();
    }

}}} //qor::protocols::yaml
