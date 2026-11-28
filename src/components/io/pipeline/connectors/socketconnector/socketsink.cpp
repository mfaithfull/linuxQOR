// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/pipeline/connectors/socketconnector/socketsink.md

#include "src/configuration/configuration.h"

#include "socketsink.h"
#include "src/framework/data/pipeline/source.h"
#include "src/framework/io/network/securesocket.h"
#include "src/qor/flyers/error/error.h"

namespace qor{ namespace io { namespace network{ namespace components{ 

    SocketSink::SocketSink() = default;

    SocketSink::~SocketSink() = default;

    size_t SocketSink::WriteBytes(byte* data, size_t bytesToWrite)
    {
        int32_t result = 0;
        if(m_Connector && m_Connector->IsConnected())
        {
            result = m_Connector->Send((const char*)data, (int32_t)bytesToWrite);
        }
        else
        {
            continuable("Attempting to write to disconnected socket.");
        }
        //A SecureSocket reports TLS failures in their own positive code space;
        //they must not be mistaken for a byte count, and they are reported
        //apart from ordinary socket I/O errors.
        if(IsTlsErrorCode(result))
        {
            serious("TLS write error {0} on socket {1}.", result, m_Connector->ID());
            return 0;
        }
        if(result < 0)
        {
            continuable("Socket write error {0} on socket {1}.", result, m_Connector->ID());
            return 0;
        }
        return static_cast<size_t>(result);
    }

}}}}//qor::io::network::components
