// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/pipeline/connectors/socketconnector/socketsource.md

#include "src/configuration/configuration.h"

#include "socketsource.h"
#include "src/framework/data/pipeline/sink.h"
#include "src/framework/io/network/securesocket.h"
#include "src/qor/flyers/error/error.h"

namespace qor{ namespace io{ namespace network{ namespace components{ 

    SocketSource::SocketSource() = default;

    SocketSource::~SocketSource() = default;

    size_t SocketSource::ReadBytes(byte* space, size_t bytesToRead)
    {
        int32_t result = 0;
        if(m_Connector && m_Connector->IsConnected())
        {
            result = m_Connector->Receive((char*)space, (int32_t)bytesToRead, 0);
        }
        else
        {
            continuable("Attempting to read from disconnected socket.");
        }
        if(result == -1)
        {
            return 0;
        }
        //A SecureSocket reports TLS failures in their own positive code space;
        //they must not be mistaken for a byte count, and they are reported
        //apart from ordinary socket I/O errors.
        if(IsTlsErrorCode(result))
        {
            serious("TLS read error {0} on socket {1}.", result, m_Connector->ID());
            return 0;
        }
        if(result < 0)
        {
            continuable("Socket read error {0} on socket {1}.", result, m_Connector->ID());
            return 0;
        }
        return result;
    }

    task<int32_t> SocketSource::ReadBytesAsync(byte* space, size_t bytesToRead)
    {
        if(m_Connector && m_Connector->IsConnected())
        {
            int32_t result = co_await m_Connector->AsyncReceive(*m_Connector->GetSession(), (char*)space, (int32_t)bytesToRead);
            if(IsTlsErrorCode(result))
            {
                serious("TLS async read error {0} on socket {1}.", result, m_Connector->ID());
                co_return 0;
            }
            if(result < 0)
            {
                continuable("Socket async read error {0} on socket {1}.", result, m_Connector->ID());
                co_return 0;
            }
            co_return result;
        }
        continuable("Attempting to async read from disconnected socket.");
        co_return 0;
    }

}}}}//qor::io::network::components
