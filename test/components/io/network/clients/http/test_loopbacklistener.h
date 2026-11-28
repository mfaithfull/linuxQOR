// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_TEST_HTTPCLIENT_LOOPBACKLISTENER
#define QOR_TEST_HTTPCLIENT_LOOPBACKLISTENER

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "src/qor/memory/reference/newref.h"
#include "src/framework/io/network/sockets.h"
#include "src/framework/io/network/socket.h"

namespace qortest
{
    //Loopback canned-response listener: bind 127.0.0.1 on a test port, accept
    //connections on a background thread, capture each complete request
    //headers plus body per Content-Length, then write a canned response.
    //Serves several requests per connection (keep-alive) and several
    //sequential connections; also serves the error-path tests.
    class LoopbackListener
    {
    public:

        explicit LoopbackListener(const std::string& cannedResponse);
        ~LoopbackListener();

        bool Start();
        void Stop();
        //Close the connection after each canned response (error-path tests).
        void CloseAfterSend();
        //Capture requests but never respond (silent-server timeout test).
        void SendNothing();
        int GetPort() const;
        bool WaitForRequest(int expectedCount, int timeoutMs);
        std::string CapturedRequest() const;
        std::vector<std::string> CapturedRequests() const;
        int AcceptedConnections() const;

    private:

        void ServeLoop();

        std::string m_canned;
        bool m_closeAfterSend{false};
        bool m_sendNothing{false};
        qor::ref_of<qor::io::network::Sockets>::type m_subsystem;
        qor::ref_of<qor::io::network::Socket>::type m_listener;
        int m_port{0};
        std::thread m_thread;
        std::atomic<bool> m_running{false};
        int m_servedCount{0};
        int m_acceptCount{0};
        mutable std::mutex m_mutex;
        std::condition_variable m_cv;
        std::vector<std::string> m_capturedRequests;
        qor::ref_of<qor::io::network::Socket>::type m_activeConnection;
    };

}//qortest

#endif//QOR_TEST_HTTPCLIENT_LOOPBACKLISTENER
