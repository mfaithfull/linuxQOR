// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/platform/platform.h"
#include "sdk/app.h"

#include "src/components/protocols/http/server/httpservicefilter.h"

#include <cstring>
#include <string>

qor_pp_module_requires(ICurrentThread)

using namespace qor;
using namespace qor::app;
using namespace qor::platform;
using namespace qor::components::protocols::http;

struct HTTPFilterSuite{};

//Drive the filter the way the pipeline does: write the request bytes into
//the filter's source side, acknowledge them (which parses and generates the
//responses), then read whatever the filter placed in its sink side.
static std::string RunFilter(HTTPFilter& filter, const std::string& input)
{
    size_t itemCount = input.size();
    byte* write = filter.WriteRequest(itemCount);
    if(write != nullptr && itemCount > 0)
    {
        std::memcpy(write, input.data(), itemCount);
    }
    filter.WriteAcknowledge(itemCount);

    std::string out;
    size_t readCount = itemCount;
    if(readCount > 0)
    {
        byte* read = filter.ReadRequest(readCount);
        if(read != nullptr && readCount > 0)
        {
            out.assign(reinterpret_cast<char*>(read), readCount);
        }
        filter.ReadAcknowledge(readCount);
    }
    return out;
}

static size_t CountOccurrences(const std::string& haystack, const std::string& needle)
{
    size_t count = 0;
    size_t pos = haystack.find(needle);
    while(pos != std::string::npos)
    {
        ++count;
        pos = haystack.find(needle, pos + needle.size());
    }
    return count;
}

qor_pp_test_suite_case(HTTPFilterSuite, getRootServesHelloWorld)
{
    auto filter = new_ref<HTTPFilter>();
    auto out = RunFilter(*filter, "GET / HTTP/1.1\r\nHost: www.example.com\r\n\r\n");

    qor_pp_assert_that(CountOccurrences(out, "HTTP/1.1") == 1).isTrue();
    qor_pp_assert_that(out.find("200 OK") != std::string::npos).isTrue();
    qor_pp_assert_that(out.find("Hello, World!") != std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPFilterSuite, contentLengthBodyIsConsumedBeforeNextRequest)
{
    auto filter = new_ref<HTTPFilter>();
    auto out = RunFilter(*filter,
        "POST /upload HTTP/1.1\r\n"
        "Host: www.example.com\r\n"
        "Content-Length: 11\r\n"
        "\r\n"
        "hello world"
        "GET / HTTP/1.1\r\n"
        "Host: www.example.com\r\n"
        "\r\n");

    //Both requests answered: the POST body was framed, so the stream sat at
    //the second request line instead of parsing "hello world" as one.
    qor_pp_assert_that(CountOccurrences(out, "HTTP/1.1") == 2).isTrue();
    qor_pp_assert_that(out.find("405") != std::string::npos).isTrue();
    qor_pp_assert_that(out.find("Hello, World!") != std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPFilterSuite, chunkedBodyIsDecodedBeforeNextRequest)
{
    auto filter = new_ref<HTTPFilter>();
    auto out = RunFilter(*filter,
        "POST /upload HTTP/1.1\r\n"
        "Host: www.example.com\r\n"
        "Transfer-Encoding: chunked\r\n"
        "\r\n"
        "5\r\n"
        "hello\r\n"
        "6\r\n"
        " world\r\n"
        "0\r\n"
        "\r\n"
        "GET / HTTP/1.1\r\n"
        "Host: www.example.com\r\n"
        "\r\n");

    qor_pp_assert_that(CountOccurrences(out, "HTTP/1.1") == 2).isTrue();
    qor_pp_assert_that(out.find("405") != std::string::npos).isTrue();
    qor_pp_assert_that(out.find("Hello, World!") != std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPFilterSuite, twoPipelinedGetRequestsProduceTwoResponses)
{
    auto filter = new_ref<HTTPFilter>();
    auto out = RunFilter(*filter,
        "GET / HTTP/1.1\r\n"
        "Host: www.example.com\r\n"
        "\r\n"
        "GET / HTTP/1.1\r\n"
        "Host: www.example.com\r\n"
        "\r\n");

    qor_pp_assert_that(CountOccurrences(out, "HTTP/1.1") == 2).isTrue();
    qor_pp_assert_that(CountOccurrences(out, "Hello, World!") == 2).isTrue();
}

qor_pp_test_suite_case(HTTPFilterSuite, requestBodySplitAcrossTwoFilterCalls)
{
    auto filter = new_ref<HTTPFilter>();

    auto first = RunFilter(*filter,
        "POST /upload HTTP/1.1\r\n"
        "Host: www.example.com\r\n"
        "Content-Length: 11\r\n"
        "\r\n"
        "hello");

    //Body incomplete: no response may be generated yet.
    qor_pp_assert_that(first.empty()).isTrue();

    auto second = RunFilter(*filter, " world");

    qor_pp_assert_that(CountOccurrences(second, "HTTP/1.1") == 1).isTrue();
    qor_pp_assert_that(second.find("405") != std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPFilterSuite, http11DefaultKeepsConnectionAlive)
{
    auto filter = new_ref<HTTPFilter>();
    auto out = RunFilter(*filter, "GET / HTTP/1.1\r\nHost: www.example.com\r\n\r\n");

    qor_pp_assert_that(filter->KeepAlive()).isTrue();
    //RFC 9112 section 9.6.1.1: persistence is the 1.1 default, no field needed.
    qor_pp_assert_that(out.find("Connection:") == std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPFilterSuite, http11ConnectionCloseEndsKeepAlive)
{
    auto filter = new_ref<HTTPFilter>();
    auto out = RunFilter(*filter,
        "GET / HTTP/1.1\r\n"
        "Host: www.example.com\r\n"
        "Connection: close\r\n"
        "\r\n");

    qor_pp_assert_that(filter->KeepAlive()).isFalse();
    qor_pp_assert_that(out.find("Connection: close") != std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPFilterSuite, http10DefaultEndsKeepAlive)
{
    auto filter = new_ref<HTTPFilter>();
    auto out = RunFilter(*filter, "GET / HTTP/1.0\r\nHost: www.example.com\r\n\r\n");

    qor_pp_assert_that(filter->KeepAlive()).isFalse();
    qor_pp_assert_that(out.find("HTTP/1.0 200") != std::string::npos).isTrue();
    qor_pp_assert_that(out.find("Connection: close") != std::string::npos).isTrue();
}

qor_pp_test_suite_case(HTTPFilterSuite, http10KeepAliveRequestPersists)
{
    auto filter = new_ref<HTTPFilter>();
    auto out = RunFilter(*filter,
        "GET / HTTP/1.0\r\n"
        "Host: www.example.com\r\n"
        "Connection: keep-alive\r\n"
        "\r\n");

    qor_pp_assert_that(filter->KeepAlive()).isTrue();
    qor_pp_assert_that(out.find("Connection: keep-alive") != std::string::npos).isTrue();
}

int main(int argc, const char** argv, char** env)
{
	return AppBuilder().Build<Application>("Test HTTP Filter")(qor_unlocked).SetRole<app::Role>().
        Run([argv, argc]()->int
            {
                return qor::test::Factory::Instance().main(argc, argv);
            });
}

qor_pp_export_non_msvc qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Test HTTP Filter Module", qor_pp_module_ver_string );
	return QORModule;
}
