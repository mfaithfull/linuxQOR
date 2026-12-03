// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/pipeline/connectors/pipeconnector/pipesink.md

#include "src/configuration/configuration.h"

#include <system_error>
#include "pipesink.h"
#include "src/framework/data/pipeline/source.h"

namespace qor{ namespace io{ namespace components{

    PipeSink::PipeSink() = default;

    PipeSink::~PipeSink() = default;

    size_t PipeSink::WriteBytes(byte* data, size_t bytesToWrite)
    {
        size_t result = 0;
        if(m_Connector && m_Connector->IsConnected())
        {
            if(m_Connector->GetSession().IsNotNull())
            {
                try
                {
                    result = static_cast<size_t>(sync_wait(m_Connector->AsyncWrite(*m_Connector->GetSession(), data, bytesToWrite, 0)));
                }
                catch(const std::system_error&)
                {
                    OnWriteError(0,0);
                }
                catch(const std::exception&)
                {
                    OnWriteError(0,0);
                }
            }
            else
            {
                result = static_cast<size_t>(m_Connector->Write(data, bytesToWrite));
            }
        }
        else
        {
            OnWriteError(0,0);
        }
        return result;
    }

}}}//qor::io::components
