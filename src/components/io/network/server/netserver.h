// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/network/server/netserver.md

#ifndef QOR_PP_H_COMPONENTS_NETWORK_SERVER
#define QOR_PP_H_COMPONENTS_NETWORK_SERVER

#include "src/qor/flyers/interception/functioncontext.h"
#include "src/framework/app/workflow/workflow.h"
#include "src/framework/io/network/sockets.h"
#include "src/framework/io/network/socket.h"
#include "src/framework/io/async/service.h"
#include "src/framework/app/application/application.h"
#include "src/qor/flyers/log/debug.h"
#include "src/qor/flyers/error/error.h"
#include "src/framework/parallel/thread/threadpool.h"
#include "src/framework/parallel/task/cancellation/cancellationsource.h"
#include "src/framework/data/pipeline/protocol.h"
#include "src/framework/io/network/tlsconfig.h"
#include <optional>

namespace qor{ namespace io{ namespace network{ namespace components {

    class qor_pp_module_interface_gcc(QOR_NETSERVER) NetworkServer : public Workflow
    {
    public:

        qor_pp_module_interface(QOR_NETSERVER) NetworkServer(unsigned port, ref_of<pipeline::Protocol>::type protocol);

        //When a TlsConfig is supplied, each accepted client socket is wrapped
        //in a SecureSocket and handshaked before it is handed to a session,
        //so the session pipeline sees plaintext over a TLS connection.
        qor_pp_module_interface(QOR_NETSERVER) NetworkServer(unsigned port, ref_of<pipeline::Protocol>::type protocol, const TlsConfig& tlsConfig);
        qor_pp_module_interface(QOR_NETSERVER) void Stop();

    private:

        NetworkServer(unsigned port, ref_of<pipeline::Protocol>::type protocol, std::optional<TlsConfig> tlsConfig);

        static void ServeClient(qor::Ref<qor::io::network::Socket> ClientSocket, ref_of<pipeline::Protocol>::type protocol);

        //The 3 states of a network server workflow
        ref_of<workflow::State>::type bind;
        ref_of<workflow::State>::type listen;
        ref_of<workflow::State>::type accept;

        //Subsystems and features needed
        ref_of<network::Sockets>::type m_sockets;
        ref_of<thread::ThreadPool>::type m_threadPool;
        ref_of<async::Context::Session>::type m_ioSession;

        //Port and socket for the server to listen on
        unsigned m_port;
        ref_of<network::Socket>::type m_serverSocket;

        //Empty for a plain server; set to serve TLS on every accepted socket.
        std::optional<TlsConfig> m_tlsConfig;

        CancellationSource m_acceptCancel;
    };

}}}}//qor::io::network::components

#endif//QOR_PP_H_COMPONENTS_NETWORK_SERVER
