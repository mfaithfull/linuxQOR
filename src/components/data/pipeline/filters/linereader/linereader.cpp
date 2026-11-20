// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "linereader.h"

namespace qor{ namespace pipeline { namespace components{

    LineReader::LineReader() = default;
    LineReader::~LineReader() = default;
    LineReader& LineReader::operator = (const LineReader&) = default;

    pipeline::FlowState LineReader::ReadFilter(size_t& unitsProcessed, size_t unitsToProcess)
    {
        return ReadUpToLineEnd(unitsProcessed, unitsToProcess);
    }

    pipeline::FlowState LineReader::WriteFilter(size_t& unitsProcessed, size_t unitsToProcess)
    {
        return ReadUpToLineEnd(unitsProcessed, unitsToProcess);
    }

    pipeline::FlowState LineReader::ReadUpToLineEnd(size_t& unitsProcessed, size_t unitsToProcess)
    {
        pipeline::FlowState flowResult = pipeline::FlowState::Empty;
        if(unitsToProcess == 0)
        {
            unitsProcessed = 0;
            return flowResult;
        }
        auto sourceBuffer = ActualSource()->GetBuffer();
        auto sinkBuffer = ActualSink()->GetBuffer();
        unitsProcessed = 0;

        if(sourceBuffer && sinkBuffer)
        {
            byte* data = sourceBuffer->ReadRequest(unitsToProcess);

            if(unitsToProcess > 0)
            {
                byte* scan = data;
                while(scan < (data + unitsToProcess - 1) && *scan != 0x0D && *scan != 0x0A)
                {
                    scan++;
                }

                size_t output_space = (scan - data);

                if(output_space > 0)
                {
                    if(*scan == 0x0D)
                    {
                        scan++; //skip the CR
                    }

                    if(*scan == 0x0A)
                    {
                        scan++; //skip the LF
                    }

                    size_t input_count = (scan - data);
                    byte* space = sinkBuffer->WriteRequest(output_space);
                    memcpy(space, data, output_space);
                    sinkBuffer->WriteAcknowledge(output_space);
                    sourceBuffer->ReadAcknowledge(input_count);
                    unitsProcessed = output_space;
                }

                if(unitsProcessed > 0)
                {
                    flowResult = pipeline::FlowState::Ok;
                }
                else
                {
                    flowResult = pipeline::FlowState::Stalled;
                }
            }
            else
            {
                if(sourceBuffer->GetEOS())
                {
                    flowResult = pipeline::FlowState::EndOfStream;
                }
                else
                {
                    flowResult = pipeline::FlowState::Stalled;
                }
            }
        }
        else
        {
            flowResult = pipeline::FlowState::Error;
        }
        return flowResult;
    }

}}}//qor::pipeline::components