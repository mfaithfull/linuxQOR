// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/platform/platform.h"
#include "src/framework/io/network/sockets.h"
#include "src/framework/io/filesystem/filesystem.h"
#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/qor/flyers/log/defaultloghandler.h"
#include "src/components/qor/logaggregator/logaggregator.h"
#include "sdk/app.h"

#include "src/components/io/network/clients/http/httpbaseurl.h"
#include "src/components/io/network/clients/http/httpclient.h"
#include "src/components/protocols/uri/uribuilder.h"
#include "src/components/protocols/http/request/request.h"
#include "src/components/protocols/http/client/requestgenerator/requestgenerator.h"
#include "src/components/protocols/http/client/requestgenerator/state.h"
#include "src/components/protocols/http/client/requestgenerator/context.h"

#include "test_loopbacklistener.h"
#include "test_testserver.h"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

qor_pp_module_requires(ICurrentThread)
qor_pp_module_requires(Sockets)
qor_pp_module_requires(AsyncIOService)
qor_pp_module_requires(IFileSystem)
qor_pp_module_requires(LogAggregatorService)

using namespace qor;
using namespace qor::app;
using namespace qor::platform;
using namespace qor::components::protocols;
using namespace qor::components::protocols::http;
using namespace qor::io::network::clients;

struct HTTPBaseUrlSuite{};

qor_pp_test_suite_case(HTTPBaseUrlSuite, parsesWithExplicitPort)
{
    auto base = HTTPBaseUrl::Parse("http://example.com:8080");

    qor_pp_assert_that(base.IsValid()).isTrue();
    qor_pp_assert_that(base.GetScheme() == "http").isTrue();
    qor_pp_assert_that(base.GetHost() == "example.com").isTrue();
    qor_pp_assert_that(base.GetPort() == 8080).isTrue();
    qor_pp_assert_that(base.GetPathPrefix().empty()).isTrue();
    qor_pp_assert_that(!base.IsHttps()).isTrue();
}

qor_pp_test_suite_case(HTTPBaseUrlSuite, appliesDefaultPorts)
{
    auto http = HTTPBaseUrl::Parse("http://example.com");
    auto https = HTTPBaseUrl::Parse("https://example.com");

    qor_pp_assert_that(http.IsValid() && http.GetPort() == 80 && !http.IsHttps()).isTrue();
    qor_pp_assert_that(https.IsValid() && https.GetPort() == 443 && https.IsHttps()).isTrue();
}

qor_pp_test_suite_case(HTTPBaseUrlSuite, parsesPathPrefix)
{
    auto base = HTTPBaseUrl::Parse("http://example.com:8080/api/v1");

    qor_pp_assert_that(base.IsValid()).isTrue();
    qor_pp_assert_that(base.GetHost() == "example.com").isTrue();
    qor_pp_assert_that(base.GetPort() == 8080).isTrue();
    qor_pp_assert_that(base.GetPathPrefix() == "/api/v1").isTrue();
}

qor_pp_test_suite_case(HTTPBaseUrlSuite, rejectsEmptyHost)
{
    qor_pp_assert_that(!HTTPBaseUrl::Parse("http://").IsValid()).isTrue();
    qor_pp_assert_that(!HTTPBaseUrl::Parse("http://:8080").IsValid()).isTrue();
    qor_pp_assert_that(!HTTPBaseUrl::Parse("http:///path").IsValid()).isTrue();
}

qor_pp_test_suite_case(HTTPBaseUrlSuite, rejectsBadPort)
{
    qor_pp_assert_that(!HTTPBaseUrl::Parse("http://example.com:").IsValid()).isTrue();
    qor_pp_assert_that(!HTTPBaseUrl::Parse("http://example.com:abc").IsValid()).isTrue();
    qor_pp_assert_that(!HTTPBaseUrl::Parse("http://example.com:99999").IsValid()).isTrue();
}

qor_pp_test_suite_case(HTTPBaseUrlSuite, rejectsMissingOrUnknownScheme)
{
    qor_pp_assert_that(!HTTPBaseUrl::Parse("example.com").IsValid()).isTrue();
    qor_pp_assert_that(!HTTPBaseUrl::Parse("://example.com").IsValid()).isTrue();
    qor_pp_assert_that(!HTTPBaseUrl::Parse("ftp://example.com").IsValid()).isTrue();
}

qor_pp_test_suite_case(HTTPBaseUrlSuite, resolveMergesPrefixPathAndQuery)
{
    auto base = HTTPBaseUrl::Parse("http://example.com:8080/api");
    auto uri = base.Resolve("/things?q=1");

    qor_pp_assert_that(uri.IsAbsoluteUri()).isTrue();
    qor_pp_assert_that(uri.GetScheme() == "http").isTrue();
    qor_pp_assert_that(uri.GetHost() == "example.com").isTrue();
    qor_pp_assert_that(uri.GetPort() == 8080).isTrue();
    qor_pp_assert_that(uri.GetPath() == "/api/things").isTrue();
    qor_pp_assert_that(uri.GetQuery() == "q=1").isTrue();
}

qor_pp_test_suite_case(HTTPBaseUrlSuite, resolveCollapsesJoiningSlash)
{
    auto base = HTTPBaseUrl::Parse("http://example.com/api/");
    auto uri = base.Resolve("/things");

    qor_pp_assert_that(uri.GetPath() == "/api/things").isTrue();
}

qor_pp_test_suite_case(HTTPBaseUrlSuite, resolveRelativePathAgainstPrefixDirectory)
{
    auto base = HTTPBaseUrl::Parse("http://example.com/api/v1");
    auto uri = base.Resolve("things");

    qor_pp_assert_that(uri.GetPath() == "/api/things").isTrue();
}

qor_pp_test_suite_case(HTTPBaseUrlSuite, resolveEmptyPathYieldsRoot)
{
    auto base = HTTPBaseUrl::Parse("http://example.com");
    auto uri = base.Resolve("");

    qor_pp_assert_that(uri.GetPath() == "/").isTrue();
    qor_pp_assert_that(uri.GetQuery().empty()).isTrue();
}

//Drive the generator to completion, refilling the output space whenever it
//fills, and return the whole stream so the tests can compare it as text.
static std::string GenerateRequest(const ref_of<HTTPRequest>::type& request, size_t bufferSize = 4096)
{
    std::string output;
    auto context = new_ref<Context>();
    auto generator = new_ref<HTTPRequestGenerator>(context);
    generator->SetRequest(request);
    std::vector<byte> buffer(bufferSize);
    do
    {
        context->SetSpace(buffer.data(), bufferSize);
        generator->Run();
        output.append(reinterpret_cast<const char*>(buffer.data()), context->GetPosition());
    } while(!generator->IsComplete());
    return output;
}

//The facade sets the merged absolute URI but forces origin-form, so the wire
//target carries the merged path while Host comes from the base authority.
qor_pp_test_suite_case(HTTPBaseUrlSuite, mergedUriGeneratesOriginFormTargetWithBaseHost)
{
    auto base = HTTPBaseUrl::Parse("http://example.com:8080/api");
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("GET");
    request->SetURI(base.Resolve("/things?q=1"));
    request->SetTargetForm(RequestTargetForm::OriginForm);

    std::string out = GenerateRequest(request);

    qor_pp_assert_that(out == "GET /api/things?q=1 HTTP/1.1\r\nHost: example.com:8080\r\n\r\n").isTrue();
}

struct HTTPClientVerbSuite{};

static std::string BaseUrlFor(const qortest::LoopbackListener& listener)
{
    return "http://127.0.0.1:" + std::to_string(listener.GetPort());
}

static bool StartsWith(const std::string& text, const std::string& prefix)
{
    return text.rfind(prefix, 0) == 0;
}

qor_pp_test_suite_case(HTTPClientVerbSuite, getAgainstLoopbackCarriesOriginFormTargetAndHost)
{
    //Referencing ImplementsSockets forces the winqor_sockets import so its
    //module registers the platform Sockets implementation in the factory.
    qor_pp_assert_that(qor::ImplementsSockets()).isTrue();

    qortest::LoopbackListener listener("HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\nhi");
    qor_pp_assert_that(listener.Start()).isTrue();

    HTTPClient client(BaseUrlFor(listener));
    auto result = client.Get("/things?q=1");

    qor_pp_assert_that(listener.WaitForRequest(1, 5000)).isTrue();
    std::string wire = listener.CapturedRequest();
    qor_pp_assert_that(StartsWith(wire, "GET /things?q=1 HTTP/1.1\r\n")).isTrue();
    qor_pp_assert_that(wire.find("Host: 127.0.0.1:" + std::to_string(listener.GetPort()) + "\r\n") != std::string::npos).isTrue();
    qor_pp_assert_that(result.IsOk()).isTrue();
    qor_pp_assert_that(result.response->GetStatus()).isEqualTo(200u);
    qor_pp_assert_that(result.response->GetBody()).isEqualTo(std::string("hi"));
}

qor_pp_test_suite_case(HTTPClientVerbSuite, postCarriesBodyContentTypeAndAutoContentLength)
{
    qortest::LoopbackListener listener("HTTP/1.1 201 Created\r\nContent-Length: 0\r\n\r\n");
    qor_pp_assert_that(listener.Start()).isTrue();

    HTTPClient client(BaseUrlFor(listener));
    auto result = client.Post("/submit", Headers(), "hello", "text/plain");

    qor_pp_assert_that(listener.WaitForRequest(1, 5000)).isTrue();
    std::string wire = listener.CapturedRequest();
    qor_pp_assert_that(StartsWith(wire, "POST /submit HTTP/1.1\r\n")).isTrue();
    qor_pp_assert_that(wire.find("Content-Length: 5\r\n") != std::string::npos).isTrue();
    qor_pp_assert_that(wire.find("Content-Type: text/plain\r\n") != std::string::npos).isTrue();
    qor_pp_assert_that(wire.size() >= 5 && wire.compare(wire.size() - 5, 5, "hello") == 0).isTrue();
    qor_pp_assert_that(result.IsOk()).isTrue();
    qor_pp_assert_that(result.response->GetStatus()).isEqualTo(201u);
}

qor_pp_test_suite_case(HTTPClientVerbSuite, putCarriesBody)
{
    qortest::LoopbackListener listener("HTTP/1.1 204 No Content\r\nContent-Length: 0\r\n\r\n");
    qor_pp_assert_that(listener.Start()).isTrue();

    HTTPClient client(BaseUrlFor(listener));
    auto result = client.Put("/thing/1", Headers(), "payload", "application/json");

    qor_pp_assert_that(listener.WaitForRequest(1, 5000)).isTrue();
    std::string wire = listener.CapturedRequest();
    qor_pp_assert_that(StartsWith(wire, "PUT /thing/1 HTTP/1.1\r\n")).isTrue();
    qor_pp_assert_that(wire.find("Content-Length: 7\r\n") != std::string::npos).isTrue();
    qor_pp_assert_that(wire.compare(wire.size() - 7, 7, "payload") == 0).isTrue();
    qor_pp_assert_that(result.IsOk()).isTrue();
    qor_pp_assert_that(result.response->GetStatus()).isEqualTo(204u);
}

qor_pp_test_suite_case(HTTPClientVerbSuite, deleteWithBodyAndPatchVerb)
{
    qortest::LoopbackListener listener("HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\nok");
    qor_pp_assert_that(listener.Start()).isTrue();

    HTTPClient client(BaseUrlFor(listener));
    auto result = client.Delete("/gone", Headers(), "bye", "text/plain");

    qor_pp_assert_that(listener.WaitForRequest(1, 5000)).isTrue();
    std::string wire = listener.CapturedRequest();
    qor_pp_assert_that(StartsWith(wire, "DELETE /gone HTTP/1.1\r\n")).isTrue();
    qor_pp_assert_that(wire.compare(wire.size() - 3, 3, "bye") == 0).isTrue();
    qor_pp_assert_that(result.IsOk()).isTrue();
    qor_pp_assert_that(result.response->GetStatus()).isEqualTo(200u);
}

qor_pp_test_suite_case(HTTPClientVerbSuite, headSendsNoBodyNoContentLength)
{
    qortest::LoopbackListener listener("HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n");
    qor_pp_assert_that(listener.Start()).isTrue();

    HTTPClient client(BaseUrlFor(listener));
    client.Head("/x");

    qor_pp_assert_that(listener.WaitForRequest(1, 5000)).isTrue();
    std::string wire = listener.CapturedRequest();
    qor_pp_assert_that(StartsWith(wire, "HEAD /x HTTP/1.1\r\n")).isTrue();
    qor_pp_assert_that(wire.find("Content-Length") == std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPClientVerbSuite, optionsVerbLine)
{
    qortest::LoopbackListener listener("HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n");
    qor_pp_assert_that(listener.Start()).isTrue();

    HTTPClient client(BaseUrlFor(listener));
    client.Options("/x");

    qor_pp_assert_that(listener.WaitForRequest(1, 5000)).isTrue();
    std::string wire = listener.CapturedRequest();
    qor_pp_assert_that(StartsWith(wire, "OPTIONS /x HTTP/1.1\r\n")).isTrue();
}

qor_pp_test_suite_case(HTTPClientVerbSuite, paramsOverloadAppendsQueryToTarget)
{
    qortest::LoopbackListener listener("HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n");
    qor_pp_assert_that(listener.Start()).isTrue();

    HTTPClient client(BaseUrlFor(listener));
    Params params;
    params.emplace("q", "1");
    client.Post("/search", params, Headers());

    qor_pp_assert_that(listener.WaitForRequest(1, 5000)).isTrue();
    std::string wire = listener.CapturedRequest();
    qor_pp_assert_that(StartsWith(wire, "POST /search?q=1 HTTP/1.1\r\n")).isTrue();
}

qor_pp_test_suite_case(HTTPClientVerbSuite, twoGetsShareOneKeptAliveConnection)
{
    qortest::LoopbackListener listener("HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\nhi");
    qor_pp_assert_that(listener.Start()).isTrue();

    HTTPClient client(BaseUrlFor(listener));
    auto first = client.Get("/one");
    qor_pp_assert_that(listener.WaitForRequest(1, 5000)).isTrue();
    qor_pp_assert_that(first.IsOk()).isTrue();
    qor_pp_assert_that(first.response->GetStatus()).isEqualTo(200u);

    auto second = client.Get("/two");
    qor_pp_assert_that(listener.WaitForRequest(2, 5000)).isTrue();
    qor_pp_assert_that(second.IsOk()).isTrue();
    qor_pp_assert_that(second.response->GetStatus()).isEqualTo(200u);
    qor_pp_assert_that(second.response->GetBody()).isEqualTo(std::string("hi"));

    auto requests = listener.CapturedRequests();
    qor_pp_assert_that(requests.size()).isEqualTo(2u);
    if(requests.size() == 2)
    {
        qor_pp_assert_that(StartsWith(requests[0], "GET /one HTTP/1.1\r\n")).isTrue();
        qor_pp_assert_that(StartsWith(requests[1], "GET /two HTTP/1.1\r\n")).isTrue();
    }
    qor_pp_assert_that(listener.AcceptedConnections()).isEqualTo(1);
}

qor_pp_test_suite_case(HTTPClientVerbSuite, invalidBaseReportsInvalidBaseUrl)
{
    HTTPClient client("not-a-url");
    auto result = client.Get("/");

    qor_pp_assert_that(result.error == Error::InvalidBaseUrl).isTrue();
    qor_pp_assert_that(result.response.IsNull()).isTrue();
}

qor_pp_test_suite_case(HTTPClientVerbSuite, httpsBaseReportsUnsupportedScheme)
{
    HTTPClient client("https://example.com");
    auto result = client.Get("/");

    qor_pp_assert_that(result.error == Error::UnsupportedScheme).isTrue();
    qor_pp_assert_that(result.response.IsNull()).isTrue();
}

qor_pp_test_suite_case(HTTPClientVerbSuite, closedPortReportsConnectionRefused)
{
    qortest::LoopbackListener listener("HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n");
    qor_pp_assert_that(listener.Start()).isTrue();
    int port = listener.GetPort();
    listener.Stop();

    HTTPClient client("http://127.0.0.1:" + std::to_string(port));
    auto result = client.Get("/");

    qor_pp_assert_that(result.error == Error::ConnectionRefused).isTrue();
    qor_pp_assert_that(result.response.IsNull()).isTrue();
}

qor_pp_test_suite_case(HTTPClientVerbSuite, partialResponseThenCloseReportsConnectionClosed)
{
    //Content-Length promises 10 octets but only 2 arrive before the peer
    //hangs up: the framing is never satisfied.
    qortest::LoopbackListener listener("HTTP/1.1 200 OK\r\nContent-Length: 10\r\n\r\nab");
    listener.CloseAfterSend();
    qor_pp_assert_that(listener.Start()).isTrue();

    HTTPClient client(BaseUrlFor(listener));
    auto result = client.Get("/partial");

    qor_pp_assert_that(!result.IsOk()).isTrue();
    qor_pp_assert_that(result.error == Error::ConnectionClosed).isTrue();
    qor_pp_assert_that(result.response.IsNull()).isTrue();
}

qor_pp_test_suite_case(HTTPClientVerbSuite, silentServerHitsReadTimeout)
{
    qortest::LoopbackListener listener("HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n");
    listener.SendNothing();
    qor_pp_assert_that(listener.Start()).isTrue();

    HTTPClient client(BaseUrlFor(listener));
    client.SetReadTimeout(1);

    auto start = std::chrono::steady_clock::now();
    auto result = client.Get("/slow");
    auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - start).count();

    qor_pp_assert_that(result.error == Error::TimedOut).isTrue();
    qor_pp_assert_that(result.response.IsNull()).isTrue();
    qor_pp_assert_that(elapsedMs >= 900 && elapsedMs < 5000).isTrue();
}

int main(int argc, const char** argv, char** env)
{
	qor::DefaultErrorHandler errorHandler;
	//Handle every log level but emit nothing; a filtered log falls through to a
	//stdout dump, and the chatty Debug output slows the timing-sensitive cases.
	qor::DefaultLogHandler logHandler(qor::log::Level::Debug);
	logHandler.Forward(false).WriteToStandardOutput(false);
	//Subsystems the in-process NetworkServer and the LogAggregatorService
	//feature need, registered before the Application (and so the Role) is built.
	ThePlatform(qor_shared)->AddSubsystem<qor::io::network::Sockets>();
	ThePlatform(qor_shared)->AddSubsystem<qor::io::FileSystem>();
	//The test role carries the ThreadPool + async::Service features the
	//in-process NetworkServer resolves from the Application Role.
	return AppBuilder().Build<Application>("Test HTTP Client")(qor_unlocked).SetRole<qortest::HTTPTestRole>().
        Run([argv, argc]()->int
            {
                int rc = qor::test::Factory::Instance().main(argc, argv);
                //The in-process server's accept loop has no quit path, so the
                //async::Service feature throws on Role shutdown and the
                //unresolved flyer escalates to an abort. Results are already
                //flushed per case, so end the process with the test result.
                std::cout.flush();
                std::cerr.flush();
                std::_Exit(rc);
                return rc;
            });
}

qor_pp_export_non_msvc qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Test HTTP Client Module", qor_pp_module_ver_string );
	return QORModule;
}
