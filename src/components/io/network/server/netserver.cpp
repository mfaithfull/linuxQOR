// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/network/server/netserver.md

#include "src/configuration/configuration.h"

#include <string>
#include <format>

#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/qor/flyers/log/defaultloghandler.h"
#include "src/framework/app/application/builder.h"
#include "netserver.h"
#include "netsession.h"
#include "src/components/io/pipeline/connectors/socketconnector/socketconnector.h"
#include "src/framework/io/network/securesocket.h"
#include "src/components/qor/logaggregator/logaggregator.h"
#include "src/framework/parallel/thread/threadpool.h"

using namespace qor;
using namespace qor::pipeline;

namespace qor{ namespace io{ namespace network{ namespace components{

    NetworkServer::NetworkServer(unsigned port, ref_of<Protocol>::type protocol) :
        NetworkServer(port, protocol, std::optional<TlsConfig>())
    {
    }

    NetworkServer::NetworkServer(unsigned port, ref_of<Protocol>::type protocol, const TlsConfig& tlsConfig) :
        NetworkServer(port, protocol, std::optional<TlsConfig>(tlsConfig))
    {
    }

    NetworkServer::NetworkServer(unsigned port, ref_of<Protocol>::type protocol, std::optional<TlsConfig> tlsConfig) :
        bind(new_ref<workflow::State>(this)),
        listen(new_ref<workflow::State>(this)),
        accept(new_ref<workflow::State>(this)),
        m_port(port),
        m_tlsConfig(std::move(tlsConfig))
    {
        qor_pp_ofcontext;

        bind->Enter = [this, protocol]()->void
        {
            qor_pp_ofcontext;

            m_sockets = ThePlatform()(qor_shared).GetSubsystem<Sockets>();
            //Get the required features from the Application Role
            auto role = AppBuilder().TheApplication()(qor_shared).GetRole();
            m_threadPool = role(qor_shared).GetFeature<thread::ThreadPool>();
            m_ioSession = role(qor_shared).GetFeature<async::Service>()->GetSession();//Get a session for async IO

            //Create the socket for server connection
            m_serverSocket = m_sockets->CreateSocket(
                protocol->GetAddressFamily(),
                protocol->FramingType(),
                protocol->ProtocolType(), m_ioSession);

            //Bind Server socket
            Address serverAddress;
            serverAddress.sa_family = static_cast<unsigned short>(protocol->GetAddressFamily());
            serverAddress.SetPort(static_cast<unsigned short>(m_port));
            auto result = m_serverSocket->Bind(serverAddress);
            if( result < 0 )
            {
                serious("Can't bind socket to port {0}: {1}", m_port, strerror(result));
                SetComplete(EXIT_FAILURE);
            }
            else
            {
                log::debug("Bound server socket {0} to port {1}", m_serverSocket->m_fd, m_port);
                SetState(listen);
            }
        };

        listen->Enter = [this]()->void
        {
            qor_pp_ofcontext;
            //Listen on connection port
            auto result = m_serverSocket->Listen(2);//TODO: Make the backlog parameter configurable

            if( result < 0)
            {
                std::string s(strerror(result));
                serious("Can't listen on socket {0}: {1}", m_serverSocket->m_fd ,s);
                SetComplete(EXIT_FAILURE);
            }
            else
            {
                qor::log::debug("Listening on server socket: {0}...", m_serverSocket->m_fd);
                SetState(accept);
            }
        };

        accept->Enter = [this, protocol]()->void
        {
            qor_pp_ofcontext;
            Address ClientAddress;
            ref_of<Socket>::type ClientSocket;

            if(m_serverSocket->GetAddressFamily() == sockets::eAddressFamily::AF_Bth)
            {
                //AcceptEx is defined for the IP address families only, so a
                //Bluetooth RFCOMM listener accepts synchronously. The blocking
                //accept cannot observe the cancellation token: Stop() requests
                //cancellation and the workflow completes when the next accept
                //fails or a client arrives.
                ClientSocket = m_serverSocket->Accept(ClientAddress);
                if(m_acceptCancel.is_cancellation_requested())
                {
                    SetComplete(EXIT_SUCCESS);
                    return;
                }
                if(ClientSocket.IsNull())
                {
                    serious("Failed to accept a Bluetooth client connection.");
                    SetComplete(EXIT_FAILURE);
                    return;
                }
                //The session pipeline issues its socket IO through the IO
                //session, so the accepted socket must be enrolled with the
                //completion port exactly as the async accept path enrols it
                //inside Socket::Accept.
                m_ioSession->Enroll(*ClientSocket);
            }
            else
            {
                ClientSocket = m_serverSocket->Accept(m_ioSession, ClientAddress, m_acceptCancel.token()); //Accept connections
                if(m_acceptCancel.is_cancellation_requested())
                {
                    SetComplete(EXIT_SUCCESS);
                    return;
                }
            }
            if(!ClientSocket->IsAlive())
            {
                log::inform("Client connection {0} failed the alive check; discarding.", ClientSocket->m_fd);
            }
            else
            {
                //A Bluetooth client has no IPv4 address, so log its device address instead
                const std::string clientAddressText =
                    ClientAddress.sa_family == static_cast<unsigned short>(sockets::eAddressFamily::AF_Bth)
                    ? std::format("0x{:X}", ClientAddress.GetBluetoothAddress())
                    : ClientAddress.GetIPV4Address();
                log::debug("Accepted client connection: {0}:{1}", ClientSocket->m_fd, clientAddressText);

                //A TLS server wraps the accepted socket and completes the
                //handshake before the session sees it. The session pipeline
                //drives the socket synchronously, so the handshake must use
                //the sync socket-BIO path that fixes the connection's BIO mode.
                ref_of<Socket>::type sessionSocket = ClientSocket;
                bool serveClient = true;
                if(m_tlsConfig.has_value())
                {
                    auto secureSocket = new_ref<SecureSocket>(ClientSocket, *m_tlsConfig, Role::Server);
                    int32_t tlsResult = secureSocket->Handshake();
                    if(tlsResult != 0)
                    {
                        log::inform("TLS handshake failed for client socket {0}: {1}", ClientSocket->m_fd, tlsResult);
                        ClientSocket->Shutdown(sockets::eShutdown::ShutdownReadWrite);
                        serveClient = false;
                    }
                    else
                    {
                        log::debug("TLS established with client {0}: ALPN {1}", ClientSocket->m_fd, secureSocket->GetNegotiatedProtocol());
                        sessionSocket = secureSocket.AsRef<Socket>();
                    }
                }

                if(serveClient)
                {
                    //Handle the connected client in it's own task on a pool thread
                    m_threadPool->PostTask(
                        [sessionSocket, protocol]()
                        {
                            NetworkServer::ServeClient(sessionSocket, protocol);
                        }
                    );
                }
            }
        };

        SetInitialState(bind);
    }

    void NetworkServer::Stop()
    {
        m_acceptCancel.request_cancellation();
    }

    //Serve a client on a pool thread. The only state is the client socket and protocol references transfered from main server thread
    void NetworkServer::ServeClient(qor::Ref<qor::io::network::Socket> ClientSocket, ref_of<pipeline::Protocol>::type protocol)
    {
#ifndef NDEBUG
        //Rename the thread for debugging to indicate which client session it's servicing
        CurrentThread::GetCurrent().SetName(std::format("Client {0}", ClientSocket->m_fd));
#endif//DEBUG

        //Establish a base function context as if this was a new thread
        qor_pp_fcontext;

        //Configure the client session with it's own error and log handlers
        DefaultErrorHandler defaultErrorHandler;
        DefaultLogHandler defaultLogHandler(log::Level::Debug);
#ifndef NDEBUG
        defaultLogHandler.WriteToStandardOutput();
#endif//DEBUG
        auto logAggregator = AppBuilder().TheApplication(qor_shared)->GetRole(qor_shared)->GetFeature<qor::components::LogAggregatorService>();
        if(logAggregator.IsNotNull())
        {
            connect(defaultLogHandler, defaultLogHandler.GetForwardSignal(),
                logAggregator(qor_shared).Receiver(), &qor::components::LogReceiver::ReceiveLog,
                ConnectionKind::QueuedConnection);
        }

        //Run a client session workflow
        [[maybe_unused]] int notionalClientResult = new_ref<NetworkSession>(ClientSocket, protocol)->Run();
    }

}}}}//qor::io::network::components
