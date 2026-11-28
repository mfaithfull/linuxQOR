// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/framework/io/async/service.h"

#include "src/components/io/network/clients/http/httpclient.h"

#include "test_testserver.h"

#include <string>

using namespace qor;
using namespace qor::components::protocols::http;
using namespace qor::io::network::clients;

struct HTTPClientIntegrationSuite{};

//One built-in server for the whole suite: NetworkServer's accept has no quit
//path and the async::Service session pool is a process singleton, so a server
//per case would exhaust sessions and pile up detached accept threads. This
//server lives for the process; process exit ends its accept loop.
static qortest::TestHttpServer& SharedServer()
{
    static qortest::TestHttpServer server(18100);
    return server;
}

static std::string BaseUrlFor(const qortest::TestHttpServer& server)
{
    return "http://127.0.0.1:" + std::to_string(server.Port());
}

qor_pp_test_suite_case(HTTPClientIntegrationSuite, getAgainstBuiltinServerReturnsHelloWorld)
{
    auto& server = SharedServer();
    HTTPClient client(BaseUrlFor(server));
    auto result = client.Get("/");

    qor_pp_assert_that(result.IsOk()).isTrue();
    qor_pp_assert_that(result.response.IsNotNull()).isTrue();
    if(result.response.IsNotNull())
    {
        qor_pp_assert_that(result.response->GetStatus()).isEqualTo(200u);
        qor_pp_assert_that(result.response->GetBody()).isEqualTo(std::string("Hello, World!"));
        qor_pp_assert_that(result.response->GetHeaderValue("Content-Type") == "text/plain").isTrue();
    }
}

qor_pp_test_suite_case(HTTPClientIntegrationSuite, nonGetVerbsReachFilterAndParseStatus)
{
    //The built-in filter answers every non-GET with 405; the facade must
    //parse that like any other status, not treat it as a client error.
    auto& server = SharedServer();
    HTTPClient client(BaseUrlFor(server));

    auto post = client.Post("/thing", Headers(), "payload", "text/plain");
    qor_pp_assert_that(post.IsOk()).isTrue();
    qor_pp_assert_that(post.response.IsNotNull()).isTrue();
    if(post.response.IsNotNull())
    {
        qor_pp_assert_that(post.response->GetStatus()).isEqualTo(405u);
    }

    auto put = client.Put("/thing", Headers(), "payload", "text/plain");
    qor_pp_assert_that(put.IsOk()).isTrue();
    qor_pp_assert_that(put.response.IsNotNull()).isTrue();
    if(put.response.IsNotNull())
    {
        qor_pp_assert_that(put.response->GetStatus()).isEqualTo(405u);
    }

    auto del = client.Delete("/thing");
    qor_pp_assert_that(del.IsOk()).isTrue();
    qor_pp_assert_that(del.response.IsNotNull()).isTrue();
    if(del.response.IsNotNull())
    {
        qor_pp_assert_that(del.response->GetStatus()).isEqualTo(405u);
    }
}

qor_pp_test_suite_case(HTTPClientIntegrationSuite, secondGetOnSameClientSharesConnection)
{
    auto& server = SharedServer();
    HTTPClient client(BaseUrlFor(server));

    auto first = client.Get("/one");
    qor_pp_assert_that(first.IsOk()).isTrue();
    qor_pp_assert_that(first.response.IsNotNull()).isTrue();
    if(first.response.IsNotNull())
    {
        qor_pp_assert_that(first.response->GetStatus()).isEqualTo(200u);
        qor_pp_assert_that(first.response->KeepAlive()).isTrue();
    }

    auto second = client.Get("/two");
    qor_pp_assert_that(second.IsOk()).isTrue();
    qor_pp_assert_that(second.response.IsNotNull()).isTrue();
    if(second.response.IsNotNull())
    {
        qor_pp_assert_that(second.response->GetStatus()).isEqualTo(200u);
        qor_pp_assert_that(second.response->GetBody()).isEqualTo(std::string("Hello, World!"));
    }
}

qor_pp_test_suite_case(HTTPClientIntegrationSuite, connectionCloseHeaderReconnectsOnNextCall)
{
    auto& server = SharedServer();
    HTTPClient client(BaseUrlFor(server));

    Headers headers;
    headers.emplace("Connection", "close");
    auto closing = client.Get("/close", headers);
    qor_pp_assert_that(closing.IsOk()).isTrue();
    qor_pp_assert_that(closing.response.IsNotNull()).isTrue();
    if(closing.response.IsNotNull())
    {
        qor_pp_assert_that(closing.response->GetStatus()).isEqualTo(200u);
        //The filter decided non-persistence, so the facade drops the socket.
        qor_pp_assert_that(!closing.response->KeepAlive()).isTrue();
    }

    //The next call must find a fresh connection and still succeed.
    auto next = client.Get("/again");
    qor_pp_assert_that(next.IsOk()).isTrue();
    qor_pp_assert_that(next.response.IsNotNull()).isTrue();
    if(next.response.IsNotNull())
    {
        qor_pp_assert_that(next.response->GetStatus()).isEqualTo(200u);
    }
}
