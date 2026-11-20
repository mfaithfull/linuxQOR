// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "deserializersink.h"
#include "src/framework/data/pipeline/source.h"
#include "src/qor/flyers/error/error.h"

namespace qor{ namespace pipeline{ namespace components{

    BaseDeserializerSink::BaseDeserializerSink() :
        m_context(new_ref<qor::components::serial::Context>()), m_deserializer(m_context)
    {
    }

    pipeline::FlowState BaseDeserializerSink::Write(size_t& unitsWritten, size_t unitsToWrite)
    {
        pipeline::FlowState flowResult = pipeline::FlowState::Empty;
        if(unitsToWrite > 0)
        {
            flowResult = Pull(unitsWritten, unitsToWrite);
            if(IsProgress(flowResult))
            {
                flowResult = Push(unitsWritten, unitsWritten);
            }
        }
        else
        {
            log::debug("Nothing to Write!");
        }
        return flowResult;
    }

    pipeline::FlowState BaseDeserializerSink::Pull(size_t& unitsWritten, size_t unitsToWrite)
    {
        pipeline::FlowState flowResult = FlowMode::Pull ? (ActualSource()->Read(unitsWritten, unitsToWrite)) : FlowState::Ok;
        return flowResult;
    }

    pipeline::FlowState BaseDeserializerSink::Push(size_t& unitsWritten, size_t unitsToWrite)
    {
        pipeline::FlowState flowResult = FlowState::Empty;
        if(unitsToWrite > 0)
        {
            pipeline::Buffer* buffer = GetBuffer();
            if(buffer)
            {
                byte* data = buffer->ReadRequest(unitsToWrite);
                size_t bytesParsed = Read(data, buffer->GetUnitSize() * unitsToWrite);

                if(bytesParsed == 0 && buffer->GetEOS())
                {
                    flowResult = pipeline::FlowState::EndOfStream;
                }
                else if(bytesParsed > 0)
                {
                    unitsWritten = bytesParsed / buffer->GetUnitSize();
                    buffer->ReadAcknowledge(unitsWritten);
                    OnWriteSuccess(unitsWritten);
                    flowResult = pipeline::FlowState::Ok;
                }
                else
                {
                    flowResult = pipeline::FlowState::Error;
                }
            }
            else
            {
                serious("No buffer on Deserializer Sink.");
                flowResult = pipeline::FlowState::Error;
            }
        }
        return flowResult;
    }

}}}//qor::pipeline::components
