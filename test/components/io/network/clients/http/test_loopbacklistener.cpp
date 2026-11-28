// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "test_loopbacklistener.h"

#include "src/platform/platform.h"

#include <cctype>
#include <chrono>
#include <cstdlib>

using namespace qor;
using namespace qor::io::network;
using namespace qor::io::network::sockets;

namespace qortest
{
    static size_t ParseContentLength(const std::string& headers)
    {
        std::string lowered = headers;
        for(char& c : lowered)
        {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        auto pos = lowered.find("content-length:");
        if(pos == std::string::npos)
        {
            return 0;
        }
        return static_cast<size_t>(std::strtoul(lowered.c_str() + pos + 15, nullptr, 10));
    }

    LoopbackListener::LoopbackListener(const std::string& cannedResponse) : m_canned(cannedResponse)
    {
    }

    void LoopbackListener::CloseAfterSend()
    {
        m_closeAfterSend = true;
    }

    void LoopbackListener::SendNothing()
    {
        m_sendNothing = true;
    }

    LoopbackListener::~LoopbackListener()
    {
        Stop();
    }

    bool LoopbackListener::Start()
    {
        //Use the platform's Sockets subsystem (the same one the facade's
        //socket connector resolves); AddSubsystem runs its Setup.
        m_subsystem = ThePlatform(qor_shared)->GetSubsystem<Sockets>();
        if(m_subsystem.IsNull())
        {
            ThePlatform(qor_shared)->AddSubsystem<Sockets>();
            m_subsystem = ThePlatform(qor_shared)->GetSubsystem<Sockets>();
        }
        if(m_subsystem.IsNull())
        {
            return false;
        }

        for(int candidate = 18080; candidate < 18100 && m_port == 0; ++candidate)
        {
            m_listener = m_subsystem->CreateSocket(eAddressFamily::AF_INet, eType::Sock_Stream, eProtocol::IPProto_TCP, ref_of<qor::io::async::Context::Session>::type());
            if(m_listener.IsNull())
            {
                return false;
            }
            Address address;
            address.sa_family = eAddressFamily::AF_INet;
            address.SetIPV4Address(127, 0, 0, 1);
            address.SetPort(static_cast<unsigned short>(candidate));
            if(m_listener->Bind(address) == 0 && m_listener->Listen(4) == 0)
            {
                m_port = candidate;
            }
            else
            {
                m_listener = ref_of<Socket>::type();
            }
        }
        if(m_port == 0)
        {
            return false;
        }

        m_running = true;
        m_thread = std::thread([this](){ ServeLoop(); });
        return true;
    }

    void LoopbackListener::ServeLoop()
    {
        while(m_running)
        {
            Address peer;
            auto connection = m_listener->Accept(peer);
            if(connection.IsNull())
            {
                break;
            }
            if(!m_running)
            {
                break;
            }
            {
                std::lock_guard<std::mutex> guard(m_mutex);
                ++m_acceptCount;
                m_activeConnection = connection;
            }

            //Serve requests until the peer closes this connection.
            while(m_running)
            {
                std::string captured;
                char buffer[1024];
                bool headersDone = false;
                size_t headerEnd = 0;
                size_t contentLength = 0;
                bool peerClosed = false;
                while(true)
                {
                    int32_t count = connection->Receive(buffer, sizeof(buffer), 0);
                    if(count <= 0)
                    {
                        peerClosed = true;
                        break;
                    }
                    captured.append(buffer, static_cast<size_t>(count));
                    if(!headersDone)
                    {
                        auto pos = captured.find("\r\n\r\n");
                        if(pos != std::string::npos)
                        {
                            headersDone = true;
                            headerEnd = pos + 4;
                            contentLength = ParseContentLength(captured.substr(0, pos));
                        }
                    }
                    if(headersDone && captured.size() >= headerEnd + contentLength)
                    {
                        break;
                    }
                }
                if(peerClosed)
                {
                    break;
                }

                {
                    std::lock_guard<std::mutex> guard(m_mutex);
                    m_capturedRequests.push_back(captured);
                    ++m_servedCount;
                }
                m_cv.notify_all();

                if(m_sendNothing)
                {
                    //Silent server: hold the connection open without ever
                    //responding, so the client's read deadline is what ends
                    //the exchange.
                    continue;
                }

                size_t sent = 0;
                while(sent < m_canned.size())
                {
                    int32_t written = connection->Send(m_canned.data() + sent, static_cast<int32_t>(m_canned.size() - sent));
                    if(written <= 0)
                    {
                        break;
                    }
                    sent += static_cast<size_t>(written);
                }
                if(m_closeAfterSend)
                {
                    //End the connection ref's scope so the socket closes and
                    //the client sees the peer hang up.
                    break;
                }
            }

            {
                std::lock_guard<std::mutex> guard(m_mutex);
                m_activeConnection = qor::ref_of<qor::io::network::Socket>::type();
            }
        }
    }

    void LoopbackListener::Stop()
    {
        if(m_running.exchange(false))
        {
            {
                //Unblock a Receive parked on a kept-alive connection.
                std::lock_guard<std::mutex> guard(m_mutex);
                if(m_activeConnection.IsNotNull())
                {
                    m_activeConnection->Shutdown(qor::io::network::sockets::eShutdown::ShutdownReadWrite);
                }
            }
            if(m_port != 0)
            {
                //Wake the blocking Accept; the wake socket closes at scope end,
                //so the served read loop sees a closed connection and exits.
                auto wake = m_subsystem->CreateSocket(eAddressFamily::AF_INet, eType::Sock_Stream, eProtocol::IPProto_TCP, ref_of<qor::io::async::Context::Session>::type());
                if(!wake.IsNull())
                {
                    Address address;
                    address.sa_family = eAddressFamily::AF_INet;
                    address.SetIPV4Address(127, 0, 0, 1);
                    address.SetPort(static_cast<unsigned short>(m_port));
                    wake->Connect(address);
                }
            }
            if(m_thread.joinable())
            {
                m_thread.join();
            }
        }
        m_listener = ref_of<Socket>::type();
        m_subsystem = ref_of<Sockets>::type();
    }

    int LoopbackListener::GetPort() const
    {
        return m_port;
    }

    bool LoopbackListener::WaitForRequest(int expectedCount, int timeoutMs)
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        return m_cv.wait_for(lock, std::chrono::milliseconds(timeoutMs), [this, expectedCount](){ return m_servedCount >= expectedCount; });
    }

    std::string LoopbackListener::CapturedRequest() const
    {
        std::lock_guard<std::mutex> guard(m_mutex);
        return m_capturedRequests.empty() ? std::string() : m_capturedRequests.back();
    }

    std::vector<std::string> LoopbackListener::CapturedRequests() const
    {
        std::lock_guard<std::mutex> guard(m_mutex);
        return m_capturedRequests;
    }

    int LoopbackListener::AcceptedConnections() const
    {
        std::lock_guard<std::mutex> guard(m_mutex);
        return m_acceptCount;
    }

}//qortest
