// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/pipeline/connectors/socketconnector/securesocketconnector.md

#ifndef QOR_PP_H_COMPONENTS_PIPELINE_CONNECTIONS_SECURESOCKET
#define QOR_PP_H_COMPONENTS_PIPELINE_CONNECTIONS_SECURESOCKET

#include "socketconnector.h"
#include "src/framework/io/network/securesocket.h"
#include "src/framework/io/network/tlsconfig.h"

namespace qor{ namespace io{ namespace network { namespace components{

    //Decorator of SocketConnector that replaces the connector's socket with a
    //SecureSocket, so the pipeline Sink and Source only ever see plaintext.
    class qor_pp_module_interface_gcc(QOR_SOCKETCONNECTOR) SecureSocketConnector : public SocketConnector
    {
    public:

        qor_pp_module_interface(QOR_SOCKETCONNECTOR) SecureSocketConnector(const TlsConfig& config, const Role role = Role::Client);
        qor_pp_module_interface(QOR_SOCKETCONNECTOR) SecureSocketConnector(ref_of<qor::io::network::Socket>::type connectedSocket, ref_of<qor::io::async::Context::Session>::type session, const TlsConfig& config, const Role role);
        qor_pp_module_interface(QOR_SOCKETCONNECTOR) virtual ~SecureSocketConnector() noexcept;

        //Plug interface: base TCP connect, then TLS upgrade and handshake.
        qor_pp_module_interface(QOR_SOCKETCONNECTOR) virtual bool Connect() override;

        //ISocket overrides that keep the connection TLS from here on.
        qor_pp_module_interface(QOR_SOCKETCONNECTOR) virtual int32_t Connect(const qor::io::network::Address& Address) override;
        qor_pp_module_interface(QOR_SOCKETCONNECTOR) virtual ref_of<qor::io::network::Socket>::type Accept(qor::io::network::Address& Address) override;
        qor_pp_module_interface(QOR_SOCKETCONNECTOR) ref_of<qor::io::network::Socket>::type Accept(const async::Interface& ioContext, qor::io::network::Address& Address);
        qor_pp_module_interface(QOR_SOCKETCONNECTOR) virtual int32_t Shutdown(qor::io::network::sockets::eShutdown how) override;
        qor_pp_module_interface(QOR_SOCKETCONNECTOR) virtual void Disconnect() override;
        qor_pp_module_interface(QOR_SOCKETCONNECTOR) bool SetRecvTimeout(time_t readTimeoutSec, time_t readTimeoutuSec);

    protected:

        TlsConfig m_tlsConfig;
        Role m_role;
        ref_of<qor::io::network::SecureSocket>::type m_secureSocket;

    private:

        int32_t SecureAndHandshake();
        ref_of<qor::io::network::Socket>::type SecureAccepted(ref_of<qor::io::network::Socket>::type innerSocket, const async::Interface* ioContext);
    };

}}}}//qor::io::network::components

#endif//QOR_PP_H_COMPONENTS_PIPELINE_CONNECTIONS_SECURESOCKET
