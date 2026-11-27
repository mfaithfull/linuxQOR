// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/platform/platform.h"
#include "sdk/app.h"

#include "src/components/protocols/uri/uribuilder.h"
#include "src/components/protocols/http/request/request.h"
#include "src/components/protocols/http/client/requestgenerator/requestgenerator.h"
#include "src/components/protocols/http/client/requestgenerator/state.h"
#include "src/components/protocols/http/client/requestgenerator/context.h"

#include <string>
#include <vector>

qor_pp_module_requires(ICurrentThread)

using namespace qor;
using namespace qor::app;
using namespace qor::platform;
using namespace qor::components::protocols;
using namespace qor::components::protocols::http;

struct HTTPRequestGenSuite{};

//Drive the generator to completion, refilling the output space whenever it
//fills, and return the whole stream so the tests can compare it as text.
static std::string GenerateRequest(const ref_of<HTTPRequest>::type& request, size_t bufferSize)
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

static std::string GenerateRequest(const ref_of<HTTPRequest>::type& request)
{
    return GenerateRequest(request, 4096);
}

//A scheme-less URI is relative, so HTTPRequest selects origin-form; an
//absolute URI selects absolute-form unless the test overrides the form.
static URI MakeURI(const char* host, int port, const char* path, bool absolute)
{
    URIBuilder builder;
    if(absolute)
    {
        builder.SetScheme("http");
    }
    builder.SetHost(host);
    if(port != -1)
    {
        builder.SetPort(port);
    }
    builder.SetPath(path);
    return builder.Build();
}

qor_pp_test_suite_case(HTTPRequestGenSuite, generatesOriginFormGetWithHostAndAccept)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("GET");
    request->SetURI(MakeURI("www.example.com", -1, "/index.html", false));
    request->AddHeader("Accept", "text/html");

    std::string out = GenerateRequest(request);

    qor_pp_assert_that(out == "GET /index.html HTTP/1.1\r\nHost: www.example.com\r\nAccept: text/html\r\n\r\n").isTrue();
}

qor_pp_test_suite_case(HTTPRequestGenSuite, omitsDefaultPortInHostHeader)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("GET");
    request->SetURI(MakeURI("www.example.com", 80, "/", true));
    request->SetTargetForm(RequestTargetForm::OriginForm);

    std::string out = GenerateRequest(request);

    qor_pp_assert_that(out == "GET / HTTP/1.1\r\nHost: www.example.com\r\n\r\n").isTrue();
}

qor_pp_test_suite_case(HTTPRequestGenSuite, includesNonDefaultPortInHostHeader)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("GET");
    request->SetURI(MakeURI("www.example.com", 8080, "/", true));
    request->SetTargetForm(RequestTargetForm::OriginForm);

    std::string out = GenerateRequest(request);

    qor_pp_assert_that(out == "GET / HTTP/1.1\r\nHost: www.example.com:8080\r\n\r\n").isTrue();
}

qor_pp_test_suite_case(HTTPRequestGenSuite, preservesUserHostHeader)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("GET");
    request->SetURI(MakeURI("www.example.com", -1, "/", false));
    request->AddHeader("Host", "custom.example.org");

    std::string out = GenerateRequest(request);

    qor_pp_assert_that(out == "GET / HTTP/1.1\r\nHost: custom.example.org\r\n\r\n").isTrue();
}

qor_pp_test_suite_case(HTTPRequestGenSuite, generatesAsteriskFormTarget)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("OPTIONS");
    request->SetURI(MakeURI("www.example.com", -1, "/", false));
    request->SetTargetForm(RequestTargetForm::AsteriskForm);

    std::string out = GenerateRequest(request);

    qor_pp_assert_that(out == "OPTIONS * HTTP/1.1\r\nHost: www.example.com\r\n\r\n").isTrue();
}

qor_pp_test_suite_case(HTTPRequestGenSuite, generatesAuthorityFormTarget)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("CONNECT");
    request->SetURI(MakeURI("www.example.com", 8080, "/", true));
    request->SetTargetForm(RequestTargetForm::AuthorityForm);

    std::string out = GenerateRequest(request);

    qor_pp_assert_that(out == "CONNECT www.example.com:8080 HTTP/1.1\r\nHost: www.example.com:8080\r\n\r\n").isTrue();
}

qor_pp_test_suite_case(HTTPRequestGenSuite, generatesAbsoluteFormTarget)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("GET");
    request->SetURI(MakeURI("www.example.com", 8080, "/index.html", true));

    std::string out = GenerateRequest(request);

    qor_pp_assert_that(out == "GET http://www.example.com:8080/index.html HTTP/1.1\r\nHost: www.example.com:8080\r\n\r\n").isTrue();
}

qor_pp_test_suite_case(HTTPRequestGenSuite, addsContentLengthForBody)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("POST");
    request->SetURI(MakeURI("www.example.com", -1, "/submit", false));
    request->SetBody("hello world");

    std::string out = GenerateRequest(request);

    qor_pp_assert_that(out == "POST /submit HTTP/1.1\r\nHost: www.example.com\r\nContent-Length: 11\r\n\r\nhello world").isTrue();
}

qor_pp_test_suite_case(HTTPRequestGenSuite, noContentLengthWithoutBody)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("GET");
    request->SetURI(MakeURI("www.example.com", -1, "/", false));

    std::string out = GenerateRequest(request);

    qor_pp_assert_that(out.find("Content-Length") == std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPRequestGenSuite, writesChunkedBodyWithTrailers)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("POST");
    request->SetURI(MakeURI("www.example.com", -1, "/upload", false));
    request->AddHeader("Transfer-Encoding", "chunked");
    request->AddTrailer("X-Checksum", "abc");
    request->SetBody("data");

    std::string out = GenerateRequest(request);

    qor_pp_assert_that(out == "POST /upload HTTP/1.1\r\nHost: www.example.com\r\nTransfer-Encoding: chunked\r\n\r\n4\r\ndata\r\n0\r\nX-Checksum: abc\r\n\r\n").isTrue();
}

qor_pp_test_suite_case(HTTPRequestGenSuite, trailersForceChunkedFraming)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("POST");
    request->SetURI(MakeURI("www.example.com", -1, "/upload", false));
    request->AddTrailer("X-Checksum", "abc");
    request->SetBody("hello");

    std::string out = GenerateRequest(request);

    qor_pp_assert_that(out == "POST /upload HTTP/1.1\r\nHost: www.example.com\r\nTransfer-Encoding: chunked\r\n\r\n5\r\nhello\r\n0\r\nX-Checksum: abc\r\n\r\n").isTrue();
}

qor_pp_test_suite_case(HTTPRequestGenSuite, emptyChunkedBodyWritesLastChunkOnly)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("POST");
    request->SetURI(MakeURI("www.example.com", -1, "/upload", false));
    request->AddHeader("Transfer-Encoding", "chunked");

    std::string out = GenerateRequest(request);

    qor_pp_assert_that(out == "POST /upload HTTP/1.1\r\nHost: www.example.com\r\nTransfer-Encoding: chunked\r\n\r\n0\r\n\r\n").isTrue();
}

//A buffer smaller than the stream forces the generator to stop and be
//restarted; the concatenated pieces must match the single-run stream.
qor_pp_test_suite_case(HTTPRequestGenSuite, resumesAcrossSmallBuffers)
{
    auto request = new_ref<HTTPRequest>();
    request->SetMethod("POST");
    request->SetURI(MakeURI("www.example.com", -1, "/submit", false));
    request->AddHeader("Accept", "*/*");
    request->SetBody("hello world");

    std::string full = GenerateRequest(request);
    std::string split = GenerateRequest(request, 7);

    qor_pp_assert_that(split == full).isTrue();
    qor_pp_assert_that(full == "POST /submit HTTP/1.1\r\nHost: www.example.com\r\nContent-Length: 11\r\nAccept: */*\r\n\r\nhello world").isTrue();
}

int main(int argc, const char** argv, char** env)
{
	return AppBuilder().Build<Application>("Test HTTP Requst Gen")(qor_unlocked).SetRole<app::Role>().
        Run([argv, argc]()->int
            {
                return qor::test::Factory::Instance().main(argc, argv);
            });
}

qor_pp_export_non_msvc qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Test HTTP Request Gen Module", qor_pp_module_ver_string );
	return QORModule;
}
