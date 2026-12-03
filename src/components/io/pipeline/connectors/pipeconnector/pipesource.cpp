// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/pipeline/connectors/pipeconnector/pipesource.md

#include "src/configuration/configuration.h"

#include <system_error>
#include "pipesource.h"
#include "src/framework/parallel/task/syncwait.h"
#include "src/qor/flyers/error/error.h"

namespace qor{ namespace io{ namespace components{

    PipeSource::PipeSource() = default;

    PipeSource::~PipeSource() = default;

    size_t PipeSource::ReadBytes(byte* space, size_t bytesToRead)
    {
        size_t result = 0;
        if(m_Connector && m_Connector->IsConnected())
        {
            if(m_Connector->GetSession().IsNotNull())
            {
                //The handle is enrolled on an IO completion port: a pending
                //synchronous ReadFile never returns (its completion goes to
                //the port), so the blocking read must ride the async seam.
                result = static_cast<size_t>(sync_wait(ReadBytesAsync(space, bytesToRead)));
            }
            else
            {
                result = static_cast<size_t>(m_Connector->Read(space, bytesToRead, -1));
            }

            if(result == 0)
            {
                OnEndOfData();
            }
        }
        else
        {
            continuable("Attempting to read from closed pipe.");
        }
        return result;
    }

    task<int32_t> PipeSource::ReadBytesAsync(byte* space, size_t bytesToRead)
    {
        if(m_Connector && m_Connector->IsConnected())
        {
            int32_t result = co_await m_Connector->AsyncRead(*m_Connector->GetSession(), space, bytesToRead, 0);
            if(result == 0)
            {
                OnEndOfData();
            }
            if(result < 0)
            {
                continuable("Pipe async read error {0}.", result);
                co_return 0;
            }
            co_return result;
        }
        continuable("Attempting to async read from closed pipe.");
        co_return 0;
    }

}}}//qor::io::components
