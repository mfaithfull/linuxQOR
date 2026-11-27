// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/platform/platform.h"
#include "sdk/app.h"

#include "src/framework/data/pipeline/podbuffer.h"
#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/context.h"
#include "src/components/protocols/http/request/request.h"
#include "src/components/protocols/http/server/requestparser/requesttoken.h"
#include "src/components/protocols/http/server/requestparser/nodes/requestnode.h"

#include <string>
#include <iostream>
#include <exception>

qor_pp_module_requires(ICurrentThread)

using namespace qor;
using namespace qor::app;
using namespace qor::platform;
using namespace qor::components::protocols::http;

struct HTTPRequestParseSuite{};

//Feed the raw request text to the parser as code points and return the
//HTTPRequest the parser produced, or a null ref if parsing failed.
static ref_of<HTTPRequest>::type ParseRequest(const std::string& text)
{
    pipeline::PODBuffer<uint32_t> sourceBuffer(8192);
    size_t itemCount = text.size();
    uint32_t* write = reinterpret_cast<uint32_t*>(sourceBuffer.WriteRequest(itemCount));
    for(size_t i = 0; i < itemCount; ++i)
    {
        write[i] = static_cast<uint32_t>(static_cast<unsigned char>(text[i]));
    }
    sourceBuffer.WriteAcknowledge(itemCount);
    sourceBuffer.SetEOS(true);

    pipeline::BufferContext<uint32_t> sourceContext(&sourceBuffer);
    data::Parser parser(&sourceContext);
    ref_of<request>::type requestState = new_ref<request>(&parser);
    parser.SetInitialStep(requestState);
    try
    {
        parser.FinalParse();
    }
    catch(const std::exception&)
    {
        return ref_of<HTTPRequest>::type();
    }

    if(parser.IsInError() || !parser.IsComplete())
    {
        return ref_of<HTTPRequest>::type();
    }

    auto firstNode = parser.PopNode();
    if(firstNode.IsNull())
    {
        return ref_of<HTTPRequest>::type();
    }
    auto requestNode = firstNode.template AsRef<RequestNode>();
    if(requestNode.IsNull())
    {
        return ref_of<HTTPRequest>::type();
    }
    return requestNode->GetObject();
}

qor_pp_test_suite_case(HTTPRequestParseSuite, parsesOriginFormGetWithQueryAndHeaders)
{
    auto request = ParseRequest("GET /index.html?a=1&b=2 HTTP/1.1\r\n"
        "Host: www.example.com\r\n"
        "Accept: text/html\r\n"
        "\r\n");

    qor_pp_assert_that(request.IsNotNull()).isTrue();
    if(request.IsNull()) return;

    qor_pp_assert_that(request->GetMethod() == "GET").isTrue();
    qor_pp_assert_that(request->GetVersion().major == 1 && request->GetVersion().minor == 1).isTrue();
    qor_pp_assert_that(request->GetTargetForm() == RequestTargetForm::OriginForm).isTrue();
    qor_pp_assert_that(request->GetPath() == "/index.html").isTrue();
    qor_pp_assert_that(request->GetQuery() == "a=1&b=2").isTrue();
    qor_pp_assert_that(request->GetHeaderValue("Host") == "www.example.com").isTrue();
    qor_pp_assert_that(request->GetHeaderValue("Accept") == "text/html").isTrue();
}

qor_pp_test_suite_case(HTTPRequestParseSuite, parsesHttp10Version)
{
    auto request = ParseRequest("GET / HTTP/1.0\r\n"
        "Host: www.example.com\r\n"
        "\r\n");

    qor_pp_assert_that(request.IsNotNull()).isTrue();
    if(request.IsNull()) return;

    qor_pp_assert_that(request->GetVersion().major == 1 && request->GetVersion().minor == 0).isTrue();
}

qor_pp_test_suite_case(HTTPRequestParseSuite, parsesAsteriskFormTarget)
{
    auto request = ParseRequest("OPTIONS * HTTP/1.1\r\n"
        "\r\n");

    qor_pp_assert_that(request.IsNotNull()).isTrue();
    if(request.IsNull()) return;

    qor_pp_assert_that(request->GetMethod() == "OPTIONS").isTrue();
    qor_pp_assert_that(request->GetTargetForm() == RequestTargetForm::AsteriskForm).isTrue();
}

qor_pp_test_suite_case(HTTPRequestParseSuite, parsesAuthorityFormTarget)
{
    auto request = ParseRequest("CONNECT www.example.com:8080 HTTP/1.1\r\n"
        "\r\n");

    qor_pp_assert_that(request.IsNotNull()).isTrue();
    if(request.IsNull()) return;

    qor_pp_assert_that(request->GetMethod() == "CONNECT").isTrue();
    qor_pp_assert_that(request->GetTargetForm() == RequestTargetForm::AuthorityForm).isTrue();
    qor_pp_assert_that(request->GetURI().GetHost() == "www.example.com").isTrue();
    qor_pp_assert_that(request->GetURI().GetPort() == 8080).isTrue();
}

qor_pp_test_suite_case(HTTPRequestParseSuite, parsesAbsoluteFormTarget)
{
    auto request = ParseRequest("GET http://www.example.com:8080/index.html HTTP/1.1\r\n"
        "\r\n");

    qor_pp_assert_that(request.IsNotNull()).isTrue();
    if(request.IsNull()) return;

    qor_pp_assert_that(request->GetTargetForm() == RequestTargetForm::AbsoluteForm).isTrue();
    qor_pp_assert_that(request->GetURI().GetScheme() == "http").isTrue();
    qor_pp_assert_that(request->GetURI().GetHost() == "www.example.com").isTrue();
    qor_pp_assert_that(request->GetURI().GetPort() == 8080).isTrue();
    qor_pp_assert_that(request->GetPath() == "/index.html").isTrue();
}

qor_pp_test_suite_case(HTTPRequestParseSuite, collectsRepeatedHeaderNames)
{
    auto request = ParseRequest("GET / HTTP/1.1\r\n"
        "Host: www.example.com\r\n"
        "X-Test: one\r\n"
        "X-Test: two\r\n"
        "\r\n");

    qor_pp_assert_that(request.IsNotNull()).isTrue();
    if(request.IsNull()) return;

    qor_pp_assert_that(request->GetHeaderValueCount("X-Test") == 2).isTrue();
    qor_pp_assert_that(request->GetHeaderValue("X-Test", "", 0) == "one").isTrue();
    qor_pp_assert_that(request->GetHeaderValue("X-Test", "", 1) == "two").isTrue();
}

int main(int argc, const char** argv, char** env)
{
	return AppBuilder().Build<Application>("Test HTTP Request Parse")(qor_unlocked).SetRole<app::Role>().
        Run([argv, argc]()->int
            {
                return qor::test::Factory::Instance().main(argc, argv);
            });
}

qor_pp_export_non_msvc qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Test HTTP Request Parse Module", qor_pp_module_ver_string );
	return QORModule;
}
