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
#include "src/framework/data/pipeline/source.h"
#include "src/components/protocols/http/response/response.h"
#include "src/components/protocols/http/client/responsesink/sink.h"

#include <algorithm>
#include <string>
#include <exception>

qor_pp_module_requires(ICurrentThread)

using namespace qor;
using namespace qor::app;
using namespace qor::platform;
using namespace qor::components::protocols::http;

struct HTTPResponseSinkSuite{};

class TestSource : public pipeline::Source
{
public:

    TestSource(const std::string& data) : m_data(data), m_position(0)
    {
    }

protected:

    size_t ReadBytes(byte* space, size_t bytesToRead) override
    {
        if(m_position >= m_data.size())
        {
            return 0;
        }
        size_t count = std::min(bytesToRead, m_data.size() - m_position);
        for(size_t i = 0; i < count; ++i)
        {
            space[i] = static_cast<byte>(static_cast<unsigned char>(m_data[m_position + i]));
        }
        m_position += count;
        return count;
    }

private:

    std::string m_data;
    size_t m_position;
};

//Stream the raw response text through a source/sink pipeline in small
//chunks and return the HTTPResponse the sink produced, or a null ref if
//parsing failed.
static ref_of<HTTPResponse>::type RunSink(const std::string& text)
{
    pipeline::PODBuffer<byte> pipe(8192);
    TestSource source(text);
    HTTPSink sink;
    source.SetBuffer(&pipe);
    sink.SetBuffer(&pipe);
    source.SetSink(&sink);
    sink.SetSource(&source);

    try
    {
        size_t unitsWritten = 0;
        for(int guard = 0; guard < 1000; ++guard)
        {
            pipeline::FlowState state = sink.Write(unitsWritten, 64);
            if(sink.IsComplete() || sink.GetResponse().IsNotNull())
            {
                break;
            }
            if(state == pipeline::FlowState::EndOfStream || state == pipeline::FlowState::Error || state == pipeline::FlowState::Stalled)
            {
                break;
            }
        }
    }
    catch(const std::exception&)
    {
        return ref_of<HTTPResponse>::type();
    }

    return sink.GetResponse();
}

qor_pp_test_suite_case(HTTPResponseSinkSuite, parsesContentLengthResponse)
{
    auto response = RunSink("HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: 12\r\n"
        "\r\n"
        "Hello, World");

    qor_pp_assert_that(response.IsNotNull()).isTrue();
    if(response.IsNull()) return;

    qor_pp_assert_that(response->GetStatus() == 200).isTrue();
    qor_pp_assert_that(response->GetReasonPhrase() == "OK").isTrue();
    qor_pp_assert_that(response->GetHeaderValue("Content-Type") == "text/plain").isTrue();
    qor_pp_assert_that(response->GetBody() == "Hello, World").isTrue();
}

qor_pp_test_suite_case(HTTPResponseSinkSuite, parsesChunkedResponse)
{
    auto response = RunSink("HTTP/1.1 200 OK\r\n"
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

qor_pp_test_suite_case(HTTPResponseSinkSuite, completesOnEndOfStream)
{
    auto response = RunSink("HTTP/1.1 200 OK\r\n"
        "\r\n");

    qor_pp_assert_that(response.IsNotNull()).isTrue();
    if(response.IsNull()) return;

    qor_pp_assert_that(response->GetStatus() == 200).isTrue();
    qor_pp_assert_that(response->GetBody().empty()).isTrue();
}

qor_pp_test_suite_case(HTTPResponseSinkSuite, nullResponseOnTruncatedStream)
{
    auto response = RunSink("HTTP/1.1 200 OK\r\n"
        "Content-Length: 12\r\n"
        "\r\n"
        "abc");

    qor_pp_assert_that(response.IsNull()).isTrue();
}

qor_pp_test_suite_case(HTTPResponseSinkSuite, resetReArmsForSecondResponse)
{
    pipeline::PODBuffer<byte> pipe(8192);
    HTTPSink sink;
    sink.SetBuffer(&pipe);

    TestSource sourceA("HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\nhi");
    sourceA.SetBuffer(&pipe);
    sourceA.SetSink(&sink);
    sink.SetSource(&sourceA);

    for(int guard = 0; guard < 1000 && !sink.IsComplete(); ++guard)
    {
        size_t unitsWritten = 0;
        sink.Write(unitsWritten, 64);
    }
    qor_pp_assert_that(sink.IsComplete()).isTrue();
    auto first = sink.GetResponse();
    qor_pp_assert_that(first.IsNotNull()).isTrue();
    if(first.IsNull()) return;
    qor_pp_assert_that(first->GetStatus() == 200).isTrue();
    qor_pp_assert_that(first->GetBody() == "hi").isTrue();

    sink.Reset();
    qor_pp_assert_that(!sink.IsComplete()).isTrue();

    TestSource sourceB("HTTP/1.1 201 Created\r\nContent-Length: 0\r\n\r\n");
    sourceB.SetBuffer(&pipe);
    sourceB.SetSink(&sink);
    sink.SetSource(&sourceB);

    for(int guard = 0; guard < 1000 && !sink.IsComplete(); ++guard)
    {
        size_t unitsWritten = 0;
        sink.Write(unitsWritten, 64);
    }
    qor_pp_assert_that(sink.IsComplete()).isTrue();
    auto second = sink.GetResponse();
    qor_pp_assert_that(second.IsNotNull()).isTrue();
    if(second.IsNull()) return;
    qor_pp_assert_that(second->GetStatus() == 201).isTrue();
    qor_pp_assert_that(second->GetBody().empty()).isTrue();
}

int main(int argc, const char** argv, char** env)
{
	return AppBuilder().Build<Application>("Test HTTP Response Sink")(qor_unlocked).SetRole<app::Role>().
        Run([argv, argc]()->int
            {
                return qor::test::Factory::Instance().main(argc, argv);
            });
}

qor_pp_export_non_msvc qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Test HTTP Response Sink Module", qor_pp_module_ver_string );
	return QORModule;
}
