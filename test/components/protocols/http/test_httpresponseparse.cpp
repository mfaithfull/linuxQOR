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
#include "src/components/protocols/http/response/response.h"
#include "src/components/protocols/http/client/responseparser/responsetoken.h"
#include "src/components/protocols/http/client/responseparser/responsenode.h"

#include <string>
#include <iostream>
#include <exception>

qor_pp_module_requires(ICurrentThread)

using namespace qor;
using namespace qor::app;
using namespace qor::platform;
using namespace qor::components::protocols::http;

struct HTTPResponseParseSuite{};

//Feed the raw response text to the parser as code points and return the
//HTTPResponse the parser produced, or a null ref if parsing failed.
static ref_of<HTTPResponse>::type ParseResponse(const std::string& text)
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
    ref_of<response>::type responseState = new_ref<response>(&parser);
    parser.SetInitialStep(responseState);
    try
    {
        parser.FinalParse();
    }
    catch(const std::exception&)
    {
        return ref_of<HTTPResponse>::type();
    }

    if(parser.IsInError() || !parser.IsComplete())
    {
        return ref_of<HTTPResponse>::type();
    }

    auto firstNode = parser.PopNode();
    if(firstNode.IsNull())
    {
        return ref_of<HTTPResponse>::type();
    }
    auto responseNode = firstNode.template AsRef<ResponseNode>();
    if(responseNode.IsNull())
    {
        return ref_of<HTTPResponse>::type();
    }
    return responseNode->GetObject();
}

qor_pp_test_suite_case(HTTPResponseParseSuite, parsesOkResponseWithHeaders)
{
    auto response = ParseResponse("HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: 12\r\n"
        "\r\n"
        "Hello, World");

    qor_pp_assert_that(response.IsNotNull()).isTrue();
    if(response.IsNull()) return;

    qor_pp_assert_that(response->IsStatusSet()).isTrue();
    qor_pp_assert_that(response->GetStatus() == 200).isTrue();
    qor_pp_assert_that(response->GetVersion().major == 1 && response->GetVersion().minor == 1).isTrue();
    qor_pp_assert_that(response->GetReasonPhrase() == "OK").isTrue();
    qor_pp_assert_that(response->GetHeaderValue("Content-Type") == "text/html").isTrue();
    qor_pp_assert_that(response->GetHeaderValue("Content-Length") == "12").isTrue();
    qor_pp_assert_that(response->GetBody() == "Hello, World").isTrue();
}

qor_pp_test_suite_case(HTTPResponseParseSuite, parsesReasonPhraseWithSpaces)
{
    auto response = ParseResponse("HTTP/1.1 404 Not Found\r\n"
        "\r\n");

    qor_pp_assert_that(response.IsNotNull()).isTrue();
    if(response.IsNull()) return;

    qor_pp_assert_that(response->GetStatus() == 404).isTrue();
    qor_pp_assert_that(response->GetReasonPhrase() == "Not Found").isTrue();
}

qor_pp_test_suite_case(HTTPResponseParseSuite, parsesHttp10WithRepeatedHeaders)
{
    auto response = ParseResponse("HTTP/1.0 500 Internal Server Error\r\n"
        "X-Test: one\r\n"
        "X-Test: two\r\n"
        "\r\n");

    qor_pp_assert_that(response.IsNotNull()).isTrue();
    if(response.IsNull()) return;

    qor_pp_assert_that(response->GetVersion().major == 1 && response->GetVersion().minor == 0).isTrue();
    qor_pp_assert_that(response->GetStatus() == 500).isTrue();
    qor_pp_assert_that(response->GetReasonPhrase() == "Internal Server Error").isTrue();
    qor_pp_assert_that(response->GetHeaderValueCount("X-Test") == 2).isTrue();
    qor_pp_assert_that(response->GetHeaderValue("X-Test", "", 0) == "one").isTrue();
    qor_pp_assert_that(response->GetHeaderValue("X-Test", "", 1) == "two").isTrue();
}

qor_pp_test_suite_case(HTTPResponseParseSuite, parsesEmptyReasonPhrase)
{
    auto response = ParseResponse("HTTP/1.1 204 \r\n"
        "\r\n");

    qor_pp_assert_that(response.IsNotNull()).isTrue();
    if(response.IsNull()) return;

    qor_pp_assert_that(response->GetStatus() == 204).isTrue();
    qor_pp_assert_that(response->GetReasonPhrase().empty()).isTrue();
    qor_pp_assert_that(response->CanHaveBody()).isFalse();
    qor_pp_assert_that(response->GetBody().empty()).isTrue();
}

qor_pp_test_suite_case(HTTPResponseParseSuite, parsesInformationalResponse)
{
    auto response = ParseResponse("HTTP/1.1 100 Continue\r\n"
        "\r\n");

    qor_pp_assert_that(response.IsNotNull()).isTrue();
    if(response.IsNull()) return;

    qor_pp_assert_that(response->GetStatus() == 100).isTrue();
    qor_pp_assert_that(response->IsInformational()).isTrue();
    qor_pp_assert_that(response->CanHaveBody()).isFalse();
}

qor_pp_test_suite_case(HTTPResponseParseSuite, parsesChunkedBody)
{
    auto response = ParseResponse("HTTP/1.1 200 OK\r\n"
        "Transfer-Encoding: chunked\r\n"
        "\r\n"
        "5\r\nHello\r\n"
        "6\r\n World\r\n"
        "0\r\n\r\n");

    qor_pp_assert_that(response.IsNotNull()).isTrue();
    if(response.IsNull()) return;

    qor_pp_assert_that(response->GetStatus() == 200).isTrue();
    qor_pp_assert_that(response->GetBody() == "Hello World").isTrue();
}

qor_pp_test_suite_case(HTTPResponseParseSuite, parsesBodyUntilEndOfStream)
{
    auto response = ParseResponse("HTTP/1.1 200 OK\r\n"
        "\r\n"
        "raw body data");

    qor_pp_assert_that(response.IsNotNull()).isTrue();
    if(response.IsNull()) return;

    qor_pp_assert_that(response->GetStatus() == 200).isTrue();
    qor_pp_assert_that(response->GetBody() == "raw body data").isTrue();
}

qor_pp_test_suite_case(HTTPResponseParseSuite, failsOnTruncatedContentLength)
{
    auto response = ParseResponse("HTTP/1.1 200 OK\r\n"
        "Content-Length: 12\r\n"
        "\r\n"
        "abc");

    qor_pp_assert_that(response.IsNull()).isTrue();
}

int main(int argc, const char** argv, char** env)
{
	return AppBuilder().Build<Application>("Test HTTP Response Parse")(qor_unlocked).SetRole<app::Role>().
        Run([argv, argc]()->int
            {
                return qor::test::Factory::Instance().main(argc, argv);
            });
}

qor_pp_export_non_msvc qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Test HTTP Response Parse Module", qor_pp_module_ver_string );
	return QORModule;
}
