// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdio.h>
#include "generatorsource.h"
#include "src/framework/data/pipeline/sink.h"
#include "src/qor/flyers/error/error.h"

namespace qor{ namespace pipeline{ namespace components{

    BaseGeneratorSource::BaseGeneratorSource(){ }

    BaseGeneratorSource::~BaseGeneratorSource() = default;

    pipeline::FlowState BaseGeneratorSource::Pull(size_t& unitsRead, size_t unitsToRead)
    {
        pipeline::Buffer* buffer = GetBuffer();
        pipeline::FlowState flowResult = pipeline::FlowState::Error;
        if(buffer)
        {
            byte* space = buffer->WriteRequest(unitsToRead);
            if(!space)
            {
                continuable("Pipeline stall. No space in source buffer.");
                flowResult = pipeline::FlowState::Stalled;
            }
            else
            {
                size_t charsRead = ReadBytes(space, (buffer->GetUnitSize() * unitsToRead) );
                if(charsRead > 0)
                {
                    unitsRead = (charsRead * sizeof(char)) / buffer->GetUnitSize();
                    buffer->WriteAcknowledge(unitsRead);
                    OnReadSuccess(unitsRead);
                    flowResult = pipeline::FlowState::Ok;
                }
                else
                {
                    OnEndOfData();
                    flowResult = pipeline::FlowState::EndOfStream;
                }
            }
        }
        return flowResult;
    }

}}}//qor::pipeline::components
