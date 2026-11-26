// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/data/resources/image/imagesink.md

#ifndef QOR_PP_H_FRAMEWORK_RESOURCES_IMAGE_CONNECTOR
#define QOR_PP_H_FRAMEWORK_RESOURCES_IMAGE_CONNECTOR

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/reference/newref.h"
#include "src/framework/data/pipeline/connection.h"
#include "src/framework/data/pipeline/source.h"
#include "src/framework/data/pipeline/iosink.h"
#include "src/framework/data/pipeline/iosource.h"
#include "image.h"

namespace qor{ namespace framework{

    class qor_pp_module_interface(QOR_IMAGE) ImageSink : public pipeline::Sink
    {
    public:

        ImageSink(Image<PackedPixel<8, 8, 8>>& image) : m_image(image){}
        virtual ~ImageSink() = default;

        pipeline::FlowState Write(size_t& unitsWritten, size_t unitsToWrite) override
        {
            pipeline::FlowState flowResult = pipeline::FlowState::Empty;
            if(unitsToWrite > 0)
            {
                flowResult = Pull(unitsWritten, unitsToWrite);
                if(flowResult == pipeline::FlowState::Ok)
                {
                    flowResult = Push(unitsWritten, unitsToWrite);
                }
            }
            return flowResult;
        }

        //pull the requested amount of data from the source to the buffer
        pipeline::FlowState Pull(size_t& unitsWritten, size_t unitsToWrite) override
        {
            return GetFlowMode() == FlowMode::Pull ? ActualSource()->Read(unitsWritten, unitsToWrite) : pipeline::FlowState::Ok;
        }

        //push the requested amount of data from the buffer to the sink
        pipeline::FlowState Push(size_t& unitsWritten, size_t unitsToWrite) override
        {
            pipeline::FlowState flowResult = pipeline::FlowState::Empty;
            if(unitsToWrite > 0)
            {
                pipeline::Buffer* buffer = GetBuffer();
                if(buffer)
                {
                    byte* data = buffer->ReadRequest(unitsToWrite);
                    size_t bytesWritten = WriteBytes(data, buffer->GetUnitSize() * unitsToWrite);
                    if(bytesWritten > 0)
                    {
                        unitsWritten = bytesWritten / buffer->GetUnitSize();
                        buffer->ReadAcknowledge(unitsWritten);
                        OnWriteSuccess(unitsWritten);
                        flowResult = pipeline::FlowState::Ok;
                    }
                    else
                    {
                        flowResult = buffer->GetEOS() ? pipeline::FlowState::EndOfStream : pipeline::FlowState::Stalled;//Nothing was written, the sink should have raised an error if that's a problem
                    }
                }
                else
                {
                    flowResult =  pipeline::FlowState::Error;
                    //TODO: Raise no source buffer error
                }
            }
            return flowResult;
        }

        size_t WriteBytes(byte* data, size_t bytesToWrite) override
        {
            size_t result = 0;
            memcpy(m_image[m_index], data, bytesToWrite);
            result = bytesToWrite;
            m_index+= result;
            return result;
        }

    protected:

        Image<PackedPixel<8, 8, 8>>& m_image;
        size_t m_index{0};
    };

}}//qor::framework

#endif//QOR_PP_H_FRAMEWORK_RESOURCES_IMAGE_CONNECTOR
