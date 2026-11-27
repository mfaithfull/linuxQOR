// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responsesink/sink.md

#include "src/configuration/configuration.h"
#include "sink.h"
#include "src/framework/data/pipeline/source.h"
#include "../responseparser/responsenode.h"

namespace qor { namespace components { namespace protocols { namespace http {

    HTTPSink::HTTPSink() : m_context(new_ref<pipeline::BufferContext<uint32_t>>(nullptr))
    {
        m_parser.SetInitialStep(new_ref<response>(&m_parser));
    }

    ref_of<HTTPResponse>::type HTTPSink::GetResponse()
    {
        return m_response;
    }

    pipeline::FlowState HTTPSink::Write(size_t& unitsWritten, size_t unitsToWrite)
    {
        pipeline::FlowState flowResult = pipeline::FlowState::Empty;
        if(unitsToWrite != 0)
        {
            flowResult = Pull(unitsWritten, unitsToWrite);

            if(flowResult == pipeline::FlowState::Ok)
            {
                flowResult = Push(unitsWritten, unitsWritten);
            }
        }
        return flowResult;
    }

    pipeline::FlowState HTTPSink::Pull(size_t& unitsWritten, size_t unitsToWrite)
    {
        return GetFlowMode() == FlowMode::Pull ? ActualSource()->Read(unitsWritten, unitsToWrite) : pipeline::FlowState::Ok;
    }

    pipeline::FlowState HTTPSink::Push(size_t& unitsWritten, size_t unitsToWrite)
    {
        pipeline::FlowState flowResult = pipeline::FlowState::Empty;
        if(unitsToWrite > 0)
        {
            pipeline::Buffer* buffer = GetBuffer();
            if(buffer)
            {
                byte* data = buffer->ReadRequest(unitsToWrite);
                size_t bytesWritten = Write(data, buffer->GetUnitSize() * unitsToWrite);
                if(bytesWritten == 0)
                {
                    if(buffer->GetEOS())
                    {
                        flowResult = pipeline::FlowState::EndOfStream;
                    }
                    else
                    {
                        flowResult = pipeline::FlowState::Stalled;
                    }
                }
                else
                {
                    unitsWritten = bytesWritten / buffer->GetUnitSize();
                    buffer->ReadAcknowledge(unitsWritten);
                    OnWriteSuccess(unitsWritten);
                    flowResult = pipeline::FlowState::Ok;
                }
            }
            else
            {
                flowResult = pipeline::FlowState::Error;
            }
        }
        return flowResult;
    }

    size_t HTTPSink::Write(byte* data, size_t bytesToWrite)
    {
        //m_context->SetData(data, bytesToWrite);
        m_parser.Parse();
        if(m_parser.IsComplete())
        {
            auto responseNode = m_parser.PopNode().template AsRef<ResponseNode>();
            m_response = responseNode->GetObject();
        }
        return m_context->GetPosition();
    }

}}}}//qor::components::protocols::http
