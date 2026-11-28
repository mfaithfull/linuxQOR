// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/pipeline/connectors/socketconnector/securesocketconnector.md

#include "src/configuration/configuration.h"

#include "securesocketconnector.h"
#include "src/framework/parallel/task/syncwait.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/informative.h"

namespace qor{ namespace io { namespace network{ namespace components{

    SecureSocketConnector::SecureSocketConnector(const TlsConfig& config, const Role role)
        : SocketConnector(), m_tlsConfig(config), m_role(role)
    {
    }

    SecureSocketConnector::SecureSocketConnector(
        ref_of<qor::io::network::Socket>::type connectedSocket,
        ref_of<qor::io::async::Context::Session>::type session,
        const TlsConfig& config,
        const Role role
        ) : SocketConnector(connectedSocket, session), m_tlsConfig(config), m_role(role)
    {
    }

    SecureSocketConnector::~SecureSocketConnector() noexcept = default;

    //The BIO mode is fixed by first use, so the handshake must run in the mode
    //the pipeline will use: async when a session is attached, blocking if not.
    int32_t SecureSocketConnector::SecureAndHandshake()
    {
        if(m_secureSocket.IsNotNull())
        {
            return m_secureSocket->IsHandshaked() ? 0 : -1;
        }
        if(m_Socket.IsNull())
        {
            return -1;
        }
        m_secureSocket = new_ref<qor::io::network::SecureSocket>(m_Socket, m_tlsConfig, m_role);
        m_Socket = m_secureSocket.AsRef<qor::io::network::Socket>();
        int32_t result = m_Session.IsNotNull()
            ? sync_wait(m_secureSocket->HandshakeAsync(*m_Session))
            : m_secureSocket->Handshake();
        if(result != 0)
        {
            serious("SecureSocketConnector: TLS handshake failed: {0}", result);
            Disconnect();
        }
        return result;
    }

    //The accepted end is always the accepting side, so it is wrapped in the
    //server role whatever the connector was configured with.
    ref_of<qor::io::network::Socket>::type SecureSocketConnector::SecureAccepted(ref_of<qor::io::network::Socket>::type innerSocket, const async::Interface* ioContext)
    {
        if(innerSocket.IsNull())
        {
            return innerSocket;
        }
        auto secureSocket = new_ref<qor::io::network::SecureSocket>(innerSocket, m_tlsConfig, Role::Server);
        int32_t result = ioContext
            ? sync_wait(secureSocket->HandshakeAsync(*ioContext))
            : secureSocket->Handshake();
        if(result != 0)
        {
            log::inform("SecureSocketConnector: TLS handshake failed on accepted socket: {0}", result);
            innerSocket->Shutdown(sockets::eShutdown::ShutdownReadWrite);
            ref_of<qor::io::network::Socket>::type nullref;
            return nullref;
        }
        return secureSocket.AsRef<qor::io::network::Socket>();
    }

    bool SecureSocketConnector::Connect()
    {
        if(!SocketConnector::Connect())
        {
            return false;
        }
        return SecureAndHandshake() == 0;
    }

    int32_t SecureSocketConnector::Connect(const qor::io::network::Address& Address)
    {
        int32_t result = SocketConnector::Connect(Address);
        return result != 0 ? result : SecureAndHandshake();
    }

    ref_of<qor::io::network::Socket>::type SecureSocketConnector::Accept(qor::io::network::Address& Address)
    {
        return SecureAccepted(SocketConnector::Accept(Address), nullptr);
    }

    ref_of<qor::io::network::Socket>::type SecureSocketConnector::Accept(const async::Interface& ioContext, qor::io::network::Address& Address)
    {
        return SecureAccepted(SocketConnector::Accept(ioContext, Address), &ioContext);
    }

    //The SecureSocket in m_Socket sends close_notify before the raw shutdown,
    //which is what NetworkSession::disconnect relies on for a clean TLS close.
    int32_t SecureSocketConnector::Shutdown(qor::io::network::sockets::eShutdown how)
    {
        return m_Socket->Shutdown(how);
    }

    void SecureSocketConnector::Disconnect()
    {
        SocketConnector::Disconnect();
        m_secureSocket.Dispose();
    }

    //The idle timeout belongs to the raw socket; the SecureSocket forwards it.
    bool SecureSocketConnector::SetRecvTimeout(time_t readTimeoutSec, time_t readTimeoutuSec)
    {
        return !m_Socket.IsNull() && m_Socket->SetRecvTimeout(readTimeoutSec, readTimeoutuSec);
    }

}}}}//qor::io::network::components
