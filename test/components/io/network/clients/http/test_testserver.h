// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_TEST_HTTPCLIENT_TESTSERVER
#define QOR_TEST_HTTPCLIENT_TESTSERVER

#include <thread>

#include "src/qor/memory/reference/reference.h"
#include "src/framework/app/role/role.h"
#include "src/framework/parallel/thread/threadpool.h"
#include "src/framework/io/async/service.h"
#include "src/components/io/network/server/netserver.h"

namespace qortest
{
    //Role providing the features NetworkServer's bind state resolves from the
    //Application Role: a ThreadPool for client sessions and an async::Service
    //for IO sessions.
    class HTTPTestRole : public qor::app::Role
    {
    public:

        void Setup() override;
    };

    //In-process built-in HTTP server (NetworkServer + HTTPProtocol) on a fixed
    //loopback port, run on a detached thread: accept has no quit path, so
    //process exit ends it. The constructor returns once the port is listening;
    //the destructor is a no-op.
    class TestHttpServer
    {
    public:

        explicit TestHttpServer(unsigned port);
        ~TestHttpServer();
        TestHttpServer(const TestHttpServer&) = delete;
        TestHttpServer& operator = (const TestHttpServer&) = delete;

        unsigned Port() const;

    private:

        bool WaitUntilListening() const;

        qor::ref_of<qor::io::network::components::NetworkServer>::type m_server;
        unsigned m_port;
    };

}//qortest

#endif//QOR_TEST_HTTPCLIENT_TESTSERVER
