// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "stdoutsink.h"
#include "src/framework/data/pipeline/source.h"

namespace qor{ namespace io{ namespace components{

    StdOutSink::StdOutSink() = default;

    StdOutSink::StdOutSink(const StdOutSink& src) : pipeline::Sink(src){ }

    StdOutSink& StdOutSink::operator = (const StdOutSink& src)
    {
        pipeline::Sink::operator=(src);
        return *this;
    }

    StdOutSink::~StdOutSink()
    {
        fflush(stdout);
    }

    //push the requested amount of data out of stdout
    pipeline::FlowState StdOutSink::Push(size_t& unitsWritten, size_t unitsToWrite)
    {
        pipeline::Buffer* buffer = GetBuffer();
        if(buffer)
        {
            byte* pData = reinterpret_cast<byte*>(buffer->ReadRequest(unitsToWrite));
            size_t unitSize = buffer->GetUnitSize();
            unitsWritten = fwrite(pData, unitSize, unitsToWrite, stdout);
            buffer->ReadAcknowledge(unitsWritten);
            if( unitsWritten == unitsToWrite )
            {
                OnWriteSuccess(unitsWritten);
                return pipeline::FlowState::Ok;
            }
            else
            {
                OnWriteError(errno, unitsWritten);
                return pipeline::FlowState::Error;
            }
        }
        return pipeline::FlowState::Error;
    }

}}}//qor::io::components
