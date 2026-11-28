// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/platform/platform.h"
#include "sdk/app.h"

#include "src/components/protocols/http/response/response.h"
#include "src/components/protocols/http/server/responsegenerator/responsegenerator.h"
#include "src/components/protocols/http/server/responsegenerator/state.h"
#include "src/components/protocols/http/server/responsegenerator/context.h"
#include "src/qor/flyers/error/handler.h"

#include <string>
#include <vector>

qor_pp_module_requires(ICurrentThread)

using namespace qor;
using namespace qor::app;
using namespace qor::platform;
using namespace qor::components::protocols;
using namespace qor::components::protocols::http;

struct HTTPResponseGenSuite{};

//Unresolved warnings escalate to serious issues and throw, so tests that
//deliberately raise them install a scoped handler that resolves them.
class ResolveWarning : public IssueHandler<Warning>
{
public:
    virtual bool Handle(const Warning&) override { return true; }
};

class ResolveSerious : public IssueHandler<Serious>
{
public:
    virtual bool Handle(const Serious&) override { return true; }
};

//Drive the generator to completion, refilling the output space whenever it
//fills, and return the whole stream so the tests can compare it as text.
static std::string GenerateResponse(const ref_of<HTTPResponse>::type& resp, size_t bufferSize)
{
    std::string output;
    auto context = new_ref<responsegenerator::Context>();
    auto generator = new_ref<responsegenerator::HTTPResponseGenerator>(context);
    generator->SetResponse(resp);
    std::vector<byte> buffer(bufferSize);
    do
    {
        context->SetSpace(buffer.data(), bufferSize);
        generator->Run();
        output.append(reinterpret_cast<const char*>(buffer.data()), context->GetPosition());
    } while(!generator->IsComplete());
    return output;
}

static std::string GenerateResponse(const ref_of<HTTPResponse>::type& resp)
{
    return GenerateResponse(resp, 4096);
}

static void SetFixedDate(const ref_of<HTTPResponse>::type& resp)
{
    resp->AddHeader("Date", "Tue, 15 Nov 1994 08:12:31 GMT");
}

qor_pp_test_suite_case(HTTPResponseGenSuite, generatesStatusLineHeadersAndBody)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(200);
    SetFixedDate(resp);
    resp->SetBody("Hello, World!");

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out == "HTTP/1.1 200 OK\r\nContent-Length: 13\r\nDate: Tue, 15 Nov 1994 08:12:31 GMT\r\n\r\nHello, World!").isTrue();
}

qor_pp_test_suite_case(HTTPResponseGenSuite, generatesHTTP10StatusLine)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetVersion(HTTPVersion{1, 0});
    resp->SetStatus(200);
    SetFixedDate(resp);
    resp->SetBody("Hello, World!");

    std::string out = GenerateResponse(resp);

    //A persistent 1.0 response must announce keep-alive: RFC 9112 section
    //9.6.1.1 makes closing the 1.0 default.
    qor_pp_assert_that(out == "HTTP/1.0 200 OK\r\nConnection: keep-alive\r\nContent-Length: 13\r\nDate: Tue, 15 Nov 1994 08:12:31 GMT\r\n\r\nHello, World!").isTrue();
}

qor_pp_test_suite_case(HTTPResponseGenSuite, usesCustomReasonPhrase)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(200);
    resp->SetReasonPhrase("All Good");
    SetFixedDate(resp);

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out == "HTTP/1.1 200 All Good\r\nDate: Tue, 15 Nov 1994 08:12:31 GMT\r\n\r\n").isTrue();
}

//RFC 9112 section 4.1: an unknown status code has no default phrase and the SP
//before the reason phrase may be omitted.
qor_pp_test_suite_case(HTTPResponseGenSuite, omitsReasonPhraseForExtensionCode)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(599);

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out == "HTTP/1.1 599\r\n\r\n").isTrue();
}

//RFC 9110 section 6.6.1: an origin server with a clock must date 2xx, 3xx and
//4xx responses it leaves undated, in IMF-fixdate form.
qor_pp_test_suite_case(HTTPResponseGenSuite, addsDateWhenAbsent)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(404);

    std::string out = GenerateResponse(resp);
    auto firstDate = out.find("Date: ");

    qor_pp_assert_that(out.starts_with("HTTP/1.1 404 Not Found\r\nDate: ")).isTrue();
    qor_pp_assert_that(out.ends_with(" GMT\r\n\r\n")).isTrue();
    qor_pp_assert_that(out.find("Date: ", firstDate + 1) == std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPResponseGenSuite, addsContentLengthForBody)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(200);
    SetFixedDate(resp);
    resp->SetBody("hello world");

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out == "HTTP/1.1 200 OK\r\nContent-Length: 11\r\nDate: Tue, 15 Nov 1994 08:12:31 GMT\r\n\r\nhello world").isTrue();
}

qor_pp_test_suite_case(HTTPResponseGenSuite, noContentLengthWithoutBody)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(200);
    SetFixedDate(resp);

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out.find("Content-Length") == std::string::npos).isTrue();
}

//RFC 9110 section 6.4.1 and RFC 9112 section 6.3: 1xx, 204 and 304 responses
//are closed by the empty line, whatever the caller attached to them.
qor_pp_test_suite_case(HTTPResponseGenSuite, writesNoContentForNoContent)
{
    ResolveWarning warningHandler;
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(204);
    SetFixedDate(resp);
    resp->SetBody("ignored");

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out == "HTTP/1.1 204 No Content\r\nDate: Tue, 15 Nov 1994 08:12:31 GMT\r\n\r\n").isTrue();
}

qor_pp_test_suite_case(HTTPResponseGenSuite, writesNoContentForNotModified)
{
    ResolveWarning warningHandler;
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(304);
    SetFixedDate(resp);
    resp->SetBody("ignored");

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out == "HTTP/1.1 304 Not Modified\r\nDate: Tue, 15 Nov 1994 08:12:31 GMT\r\n\r\n").isTrue();
}

qor_pp_test_suite_case(HTTPResponseGenSuite, writesNoContentForInformational)
{
    ResolveWarning warningHandler;
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(100);
    resp->SetBody("ignored");

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out == "HTTP/1.1 100 Continue\r\n\r\n").isTrue();
}

//RFC 9112 section 6.1: a server must not use a chunked coding on a response
//that cannot carry content, so stored trailers are not written either.
qor_pp_test_suite_case(HTTPResponseGenSuite, noChunkedFramingForNoContent)
{
    ResolveWarning warningHandler;
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(204);
    SetFixedDate(resp);
    resp->AddTrailer("X-Checksum", "abc");
    resp->SetBody("ignored");

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out == "HTTP/1.1 204 No Content\r\nDate: Tue, 15 Nov 1994 08:12:31 GMT\r\n\r\n").isTrue();
    qor_pp_assert_that(out.find("Transfer-Encoding") == std::string::npos).isTrue();
    qor_pp_assert_that(out.find("X-Checksum") == std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPResponseGenSuite, writesChunkedBodyWithTrailers)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(200);
    resp->AddHeader("Transfer-Encoding", "chunked");
    resp->AddTrailer("X-Checksum", "abc");
    resp->SetBody("data");

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out.starts_with("HTTP/1.1 200 OK\r\nDate: ")).isTrue();
    qor_pp_assert_that(out.ends_with("\r\nTransfer-Encoding: chunked\r\n\r\n4\r\ndata\r\n0\r\nX-Checksum: abc\r\n\r\n")).isTrue();
}

qor_pp_test_suite_case(HTTPResponseGenSuite, trailersForceChunkedFraming)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(200);
    resp->AddTrailer("X-Checksum", "abc");
    resp->SetBody("hello");

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out.starts_with("HTTP/1.1 200 OK\r\nDate: ")).isTrue();
    qor_pp_assert_that(out.ends_with("\r\nTransfer-Encoding: chunked\r\n\r\n5\r\nhello\r\n0\r\nX-Checksum: abc\r\n\r\n")).isTrue();
    qor_pp_assert_that(out.find("Content-Length") == std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPResponseGenSuite, emptyChunkedBodyWritesLastChunkOnly)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(200);
    resp->AddHeader("Transfer-Encoding", "chunked");

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out.starts_with("HTTP/1.1 200 OK\r\nDate: ")).isTrue();
    qor_pp_assert_that(out.ends_with("\r\nTransfer-Encoding: chunked\r\n\r\n0\r\n\r\n")).isTrue();
}

//A buffer smaller than the stream forces the generator to stop and be
//restarted; the concatenated pieces must match the single-run stream.
qor_pp_test_suite_case(HTTPResponseGenSuite, resumesAcrossSmallBuffers)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(200);
    SetFixedDate(resp);
    resp->SetBody("Hello, World!");

    std::string full = GenerateResponse(resp);
    std::string split = GenerateResponse(resp, 7);

    qor_pp_assert_that(split == full).isTrue();
    qor_pp_assert_that(full == "HTTP/1.1 200 OK\r\nContent-Length: 13\r\nDate: Tue, 15 Nov 1994 08:12:31 GMT\r\n\r\nHello, World!").isTrue();
}

qor_pp_test_suite_case(HTTPResponseGenSuite, refusesResponseWithoutStatus)
{
    ResolveSerious seriousHandler;
    auto resp = new_ref<HTTPResponse>();
    auto context = new_ref<responsegenerator::Context>();
    auto generator = new_ref<responsegenerator::HTTPResponseGenerator>(context);
    generator->SetResponse(resp);
    std::vector<byte> buffer(4096);
    context->SetSpace(buffer.data(), buffer.size());

    qor_pp_assert_that(generator->Run() == -1).isTrue();
    qor_pp_assert_that(generator->IsComplete() == false).isTrue();
}

qor_pp_test_suite_case(HTTPResponseGenSuite, announcesConnectionCloseWhenNotKeepAlive)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(200);
    SetFixedDate(resp);
    resp->SetBody("Hello, World!");
    resp->SetKeepAlive(false);

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out.find("Connection: close") != std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPResponseGenSuite, omitsConnectionForPersistentHTTP11)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(200);
    SetFixedDate(resp);
    resp->SetBody("Hello, World!");

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out.find("Connection:") == std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPResponseGenSuite, keepsCallerConnectionHeader)
{
    auto resp = new_ref<HTTPResponse>();
    resp->SetStatus(200);
    SetFixedDate(resp);
    resp->SetBody("Hello, World!");
    resp->SetKeepAlive(false);
    resp->AddHeader("Connection", "keep-alive");

    std::string out = GenerateResponse(resp);

    qor_pp_assert_that(out.find("Connection: keep-alive") != std::string::npos).isTrue();
    qor_pp_assert_that(out.find("Connection: close") == std::string::npos).isTrue();
}

int main(int argc, const char** argv, char** env)
{
	return AppBuilder().Build<Application>("Test HTTP Response Gen")(qor_unlocked).SetRole<app::Role>().
        Run([argv, argc]()->int
            {
                return qor::test::Factory::Instance().main(argc, argv);
            });
}

qor_pp_export_non_msvc qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Test HTTP Response Gen Module", qor_pp_module_ver_string );
	return QORModule;
}
