// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "datasource.h"

namespace qor{ namespace pipeline{

    DataSource::DataSource() = default;
    DataSource::~DataSource() = default;

    void DataSource::SetCallback( const Delegate<pipeline::FlowState(size_t&, size_t)>& callback)
    {
        m_callBack = callback;
    }

    void DataSource::SetByteOrder(const arch::Endian byteOrder)
    {
        m_outputByteOrder = byteOrder;
    }

    bool DataSource::Insert(byte* data, size_t byteCount)
    {
        Buffer* buffer = GetBuffer();
        byte* space = nullptr;
        size_t totalWritten = 0;
        size_t unitsPumped = 0;
        size_t realWrite = 0;
        do
        {
            realWrite = byteCount - totalWritten;
            space = buffer->WriteRequest(realWrite);
            totalWritten += realWrite;
            if(space)
            {
                InsertBufferValue(space, realWrite, data, byteCount, totalWritten);
                buffer->WriteAcknowledge(realWrite);
            }

            unitsPumped = 0;
        }while(!pipeline::IsTerminal(m_callBack(unitsPumped, realWrite)) && space && totalWritten < byteCount);
        return totalWritten == byteCount ? true : false;
    }

    pipeline::FlowState DataSource::Pull(size_t& unitsRead, size_t unitsToRead)
    {
        Buffer* buffer = GetBuffer();
        pipeline::FlowState flowResult = pipeline::FlowState::Error;
        if(buffer)
        {
            size_t bufferCapacity = buffer->ReadCapacity();
            unitsRead = std::min(unitsToRead, bufferCapacity);
            if(unitsRead == 0)
            {
                if(!buffer->GetEOS())
                {
                    flowResult = pipeline::FlowState::Stalled;
                }
                else
                {
                    OnEndOfData();
                    flowResult = pipeline::FlowState::EndOfStream;
                }
            }
            else
            {
                flowResult = pipeline::FlowState::Ok;
            }
        }
        return flowResult;
    }

    void DataSource::InsertBufferValue(byte* space, size_t realWrite, byte* data, size_t size, size_t totalWritten)
    {
        if(arch::endian != m_outputByteOrder)
        {
            int index = 0;
            while(index < realWrite)
            {
                space[realWrite - (index + 1)] = data[index + (size - totalWritten)];
                ++index;
            }
        }
        else
        {
            memcpy(space + static_cast<int>(totalWritten - realWrite), data, realWrite);
        }
    }

    void DataSource::SetEOS()
    {
        Buffer* buffer = GetBuffer();
        if(buffer)
        {
            buffer->SetEOS(true);
        }
    }

}}//qor::pipeline