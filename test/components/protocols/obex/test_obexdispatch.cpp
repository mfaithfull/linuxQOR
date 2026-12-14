// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"

#include <string>
#include <vector>
#include <stdexcept>

#include "src/components/protocols/obex/obexheaders.h"
#include "src/components/protocols/obex/obexhandler.h"
#include "src/components/protocols/obex/obexservicefilter.h"

using namespace qor;
using namespace qor::components::protocols::obex;

struct ObExDispatchSuite{};

//Handlers used by the dispatch cases.

class RecordingHandler : public IOBexHandler
{
public:

    virtual void HandlePut(const ObExRequest& request, ObExResponse& response) override
    {
        m_putRequests.push_back(request);
        response.responseCode = 0xA0;
    }

    virtual void HandleGet(const ObExRequest& request, ObExResponse& response) override
    {
        m_getRequests.push_back(request);
        response.responseCode = 0xA0;
        response.body = m_getBody;
        if(!m_getName.empty())
        {
            ObExHeader header;
            header.hi = obexheader::Name;
            header.encoding = ObExHeader::Encoding::Text;
            header.text = m_getName;
            response.headers.push_back(header);
        }
    }

    std::vector<ObExRequest> m_putRequests;
    std::vector<ObExRequest> m_getRequests;
    std::vector<byte> m_getBody;
    std::wstring m_getName;
};

class ErrorThrowingHandler : public IOBexHandler
{
public:

    virtual void HandlePut(const ObExRequest&, ObExResponse&) override
    {
        throw ObExError(0xCF, "Unsupported media type");
    }
};

class StdThrowingHandler : public IOBexHandler
{
public:

    virtual void HandlePut(const ObExRequest&, ObExResponse&) override
    {
        throw std::runtime_error("boom");
    }
};

//Packet assembly helpers.

static std::vector<byte> MakePacket(unsigned char opcode, const std::vector<byte>& payload)
{
    std::vector<byte> packet;
    size_t total = 3 + payload.size();
    packet.push_back(opcode);
    packet.push_back(static_cast<byte>((total >> 8) & 0xFF));
    packet.push_back(static_cast<byte>(total & 0xFF));
    packet.insert(packet.end(), payload.begin(), payload.end());
    return packet;
}

static void AppendTextHeader(std::vector<byte>& payload, unsigned char hi, const std::wstring& text)
{
    ObExHeader header;
    header.hi = hi;
    header.encoding = ObExHeader::Encoding::Text;
    header.text = text;
    obexheader::AppendHeader(payload, header);
}

static void AppendBytesHeader(std::vector<byte>& payload, unsigned char hi, const std::vector<byte>& bytes)
{
    ObExHeader header;
    header.hi = hi;
    header.encoding = ObExHeader::Encoding::Bytes;
    header.bytes = bytes;
    obexheader::AppendHeader(payload, header);
}

//Drive the filter the way the pipeline does and collect everything it places
//in its sink buffer, draining any streamed remainder.
static std::vector<byte> RunFilter(ObExServiceFilter& filter, const std::vector<byte>& input)
{
    size_t itemCount = input.size();
    byte* space = filter.WriteRequest(itemCount);
    if(space == nullptr)
    {
        return std::vector<byte>();
    }
    memcpy(space, input.data(), itemCount);
    filter.WriteAcknowledge(itemCount);

    std::vector<byte> out;
    for(int guard = 0; guard < 1000; ++guard)
    {
        size_t readCount = filter.ReadCapacity();
        if(readCount > 0)
        {
            byte* read = filter.ReadRequest(readCount);
            if(read != nullptr && readCount > 0)
            {
                out.insert(out.end(), read, read + readCount);
            }
            filter.ReadAcknowledge(readCount);
        }
        if(!filter.HasPendingOutput())
        {
            break;
        }
        filter.ProducePendingOutput();
    }
    return out;
}

struct ParsedPacket
{
    unsigned char opcode{};
    std::vector<ObExHeader> headers;
    std::vector<byte> body;
    bool endOfBody{false};
};

//Walk a response stream back into packets.
static std::vector<ParsedPacket> ParsePackets(const std::vector<byte>& stream)
{
    std::vector<ParsedPacket> packets;
    size_t position = 0;
    while(position + 3 <= stream.size())
    {
        size_t length = (static_cast<size_t>(stream[position + 1]) << 8) | stream[position + 2];
        if(length < 3 || position + length > stream.size())
        {
            break;
        }
        ParsedPacket packet;
        packet.opcode = stream[position];
        size_t payloadPosition = position + 3;
        size_t payloadEnd = position + length;
        while(payloadPosition < payloadEnd)
        {
            std::vector<ObExHeader> parsed;
            size_t consumed = obexheader::ParseHeader(stream.data() + payloadPosition,
                                                      payloadEnd - payloadPosition, parsed);
            if(consumed == 0 || consumed == static_cast<size_t>(-1))
            {
                break;
            }
            for(const auto& header : parsed)
            {
                if(header.hi == obexheader::Body || header.hi == obexheader::EndOfBody)
                {
                    packet.body.insert(packet.body.end(), header.bytes.begin(), header.bytes.end());
                    if(header.hi == obexheader::EndOfBody)
                    {
                        packet.endOfBody = true;
                    }
                }
                else
                {
                    packet.headers.push_back(header);
                }
            }
            payloadPosition += consumed;
        }
        packets.push_back(packet);
        position += length;
    }
    return packets;
}

qor_pp_test_suite_case(ObExDispatchSuite, connectEchoesNegotiatedFixedFields)
{
    ObExServiceFilter filter(16384);

    std::vector<byte> payload = {0x10, 0x00, 0x40, 0x00};
    std::vector<byte> output = RunFilter(filter, MakePacket(0x80, payload));

    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0xA0).isTrue();

    //The fixed fields are raw bytes rather than headers, so check the wire form.
    qor_pp_assert_that(output.size() == 7).isTrue();
    if(output.size() != 7) return;
    qor_pp_assert_that(output[3] == 0x10).isTrue();
    qor_pp_assert_that(output[4] == 0x00).isTrue();
    qor_pp_assert_that(output[5] == 0x40).isTrue();
    qor_pp_assert_that(output[6] == 0x00).isTrue();
    qor_pp_assert_that(filter.KeepAlive()).isTrue();
}

qor_pp_test_suite_case(ObExDispatchSuite, connectWithTruncatedFixedFieldsGivesBadRequest)
{
    ObExServiceFilter filter(16384);

    std::vector<byte> payload = {0x10, 0x00};
    std::vector<byte> output = RunFilter(filter, MakePacket(0x80, payload));

    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0xC0).isTrue();
    qor_pp_assert_that(filter.KeepAlive()).isTrue();
}

qor_pp_test_suite_case(ObExDispatchSuite, putWithFinalHandsReassembledObjectToHandler)
{
    ref_of<RecordingHandler>::type handler = new_ref<RecordingHandler>();
    ObExServiceFilter filter(16384, handler);

    std::vector<byte> payload;
    AppendTextHeader(payload, obexheader::Name, std::wstring(L"note.txt"));
    std::vector<byte> body = {0x41, 0x42, 0x43};
    AppendBytesHeader(payload, obexheader::Body, body);

    std::vector<byte> output = RunFilter(filter, MakePacket(0x82, payload));

    qor_pp_assert_that(handler->m_putRequests.size() == 1).isTrue();
    if(handler->m_putRequests.size() != 1) return;

    const ObExRequest& received = handler->m_putRequests[0];
    qor_pp_assert_that(received.GetName() == std::wstring(L"note.txt")).isTrue();
    qor_pp_assert_that(received.bodyChunk == body).isTrue();

    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0xA0).isTrue();
}

qor_pp_test_suite_case(ObExDispatchSuite, putSplitAcrossPacketsReassembles)
{
    ref_of<RecordingHandler>::type handler = new_ref<RecordingHandler>();
    ObExServiceFilter filter(16384, handler);

    std::vector<byte> firstPayload;
    AppendTextHeader(firstPayload, obexheader::Name, std::wstring(L"note.txt"));
    std::vector<byte> firstChunk = {0x41, 0x42, 0x43};
    AppendBytesHeader(firstPayload, obexheader::Body, firstChunk);
    RunFilter(filter, MakePacket(0x02, firstPayload));

    std::vector<byte> secondPayload;
    std::vector<byte> lastChunk = {0x44, 0x45};
    AppendBytesHeader(secondPayload, obexheader::EndOfBody, lastChunk);
    std::vector<byte> output = RunFilter(filter, MakePacket(0x82, secondPayload));

    qor_pp_assert_that(handler->m_putRequests.size() == 1).isTrue();
    if(handler->m_putRequests.size() != 1) return;

    const ObExRequest& received = handler->m_putRequests[0];
    qor_pp_assert_that(received.GetName() == std::wstring(L"note.txt")).isTrue();
    qor_pp_assert_that(received.bodyChunk.size() == 5).isTrue();
    if(received.bodyChunk.size() != 5) return;
    qor_pp_assert_that(received.bodyChunk[0] == 0x41).isTrue();
    qor_pp_assert_that(received.bodyChunk[4] == 0x45).isTrue();

    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0xA0).isTrue();
}

qor_pp_test_suite_case(ObExDispatchSuite, putNonFinalAcknowledgesWithContinueAndWaits)
{
    ref_of<RecordingHandler>::type handler = new_ref<RecordingHandler>();
    ObExServiceFilter filter(16384, handler);

    std::vector<byte> payload;
    std::vector<byte> chunk = {0x41, 0x42};
    AppendBytesHeader(payload, obexheader::Body, chunk);
    std::vector<byte> output = RunFilter(filter, MakePacket(0x02, payload));

    //A non-final packet is acknowledged but the handler is not called yet.
    qor_pp_assert_that(handler->m_putRequests.empty()).isTrue();
    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0x90).isTrue();
    qor_pp_assert_that(packets[0].body.empty()).isTrue();
    qor_pp_assert_that(filter.KeepAlive()).isTrue();
}

qor_pp_test_suite_case(ObExDispatchSuite, putEndOfBodyCompletesWithoutTheFinalBit)
{
    ref_of<RecordingHandler>::type handler = new_ref<RecordingHandler>();
    ObExServiceFilter filter(16384, handler);

    std::vector<byte> payload;
    std::vector<byte> chunk = {0x41, 0x42, 0x43};
    AppendBytesHeader(payload, obexheader::EndOfBody, chunk);
    std::vector<byte> output = RunFilter(filter, MakePacket(0x02, payload));

    qor_pp_assert_that(handler->m_putRequests.size() == 1).isTrue();
    if(handler->m_putRequests.size() != 1) return;
    qor_pp_assert_that(handler->m_putRequests[0].bodyChunk == chunk).isTrue();

    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0xA0).isTrue();
}

qor_pp_test_suite_case(ObExDispatchSuite, getWithEmptyBodyAnswersInOnePacket)
{
    ref_of<RecordingHandler>::type handler = new_ref<RecordingHandler>();
    ObExServiceFilter filter(16384, handler);

    std::vector<byte> payload;
    AppendTextHeader(payload, obexheader::Name, std::wstring(L"missing.bin"));
    std::vector<byte> output = RunFilter(filter, MakePacket(0x83, payload));

    qor_pp_assert_that(handler->m_getRequests.size() == 1).isTrue();
    if(handler->m_getRequests.size() != 1) return;
    qor_pp_assert_that(handler->m_getRequests[0].GetName() == std::wstring(L"missing.bin")).isTrue();

    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0xA0).isTrue();
    qor_pp_assert_that(packets[0].body.empty()).isTrue();
}

qor_pp_test_suite_case(ObExDispatchSuite, getStreamsBodyAcrossPackets)
{
    ref_of<RecordingHandler>::type handler = new_ref<RecordingHandler>();
    handler->m_getName = std::wstring(L"blob.bin");
    handler->m_getBody.resize(200);
    for(size_t i = 0; i < handler->m_getBody.size(); ++i)
    {
        handler->m_getBody[i] = static_cast<byte>(i & 0xFF);
    }

    //A small buffer forces the body to stream across pumps.
    ObExServiceFilter filter(64, handler);

    std::vector<byte> payload;
    AppendTextHeader(payload, obexheader::Name, std::wstring(L"blob.bin"));
    std::vector<byte> output = RunFilter(filter, MakePacket(0x83, payload));

    auto packets = ParsePackets(output);
    //More than one packet proves the streaming path was taken.
    qor_pp_assert_that(packets.size() > 1).isTrue();
    if(packets.size() <= 1) return;

    std::vector<byte> reassembled;
    for(const auto& packet : packets)
    {
        reassembled.insert(reassembled.end(), packet.body.begin(), packet.body.end());
    }
    qor_pp_assert_that(reassembled == handler->m_getBody).isTrue();

    //Object headers ride on the first packet only.
    qor_pp_assert_that(packets[0].headers.size() == 1).isTrue();
    if(packets[0].headers.size() == 1)
    {
        qor_pp_assert_that(packets[0].headers[0].text == std::wstring(L"blob.bin")).isTrue();
    }
    for(size_t i = 1; i < packets.size(); ++i)
    {
        qor_pp_assert_that(packets[i].headers.empty()).isTrue();
    }

    qor_pp_assert_that(packets.front().opcode == 0x90).isTrue();
    qor_pp_assert_that(packets.back().opcode == 0xA0).isTrue();
    qor_pp_assert_that(packets.back().endOfBody).isTrue();
    qor_pp_assert_that(!packets.front().endOfBody).isTrue();
}

qor_pp_test_suite_case(ObExDispatchSuite, disconnectAnswersAndClosesTheSession)
{
    ObExServiceFilter filter(16384);

    std::vector<byte> output = RunFilter(filter, MakePacket(0x81, std::vector<byte>()));

    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0xA0).isTrue();
    qor_pp_assert_that(filter.KeepAlive()).isFalse();
}

qor_pp_test_suite_case(ObExDispatchSuite, abortAnswersSuccessAndClosesTheSession)
{
    ObExServiceFilter filter(16384);

    std::vector<byte> output = RunFilter(filter, MakePacket(0xFF, std::vector<byte>()));

    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0xA0).isTrue();
    qor_pp_assert_that(filter.KeepAlive()).isFalse();
}

qor_pp_test_suite_case(ObExDispatchSuite, unrecognizedOperationGivesNotImplemented)
{
    ObExServiceFilter filter(16384);

    //SETPATH is recognised by the spec but not dispatched by this module.
    std::vector<byte> output = RunFilter(filter, MakePacket(0x85, std::vector<byte>()));

    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0xD1).isTrue();
    qor_pp_assert_that(filter.KeepAlive()).isTrue();
}

qor_pp_test_suite_case(ObExDispatchSuite, handlerObExErrorKeepsItsCode)
{
    ref_of<ErrorThrowingHandler>::type handler = new_ref<ErrorThrowingHandler>();
    ObExServiceFilter filter(16384, handler);

    std::vector<byte> payload;
    std::vector<byte> chunk = {0x41};
    AppendBytesHeader(payload, obexheader::EndOfBody, chunk);
    std::vector<byte> output = RunFilter(filter, MakePacket(0x82, payload));

    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0xCF).isTrue();
    qor_pp_assert_that(filter.KeepAlive()).isTrue();
}

qor_pp_test_suite_case(ObExDispatchSuite, handlerStandardExceptionGivesNotImplemented)
{
    ref_of<StdThrowingHandler>::type handler = new_ref<StdThrowingHandler>();
    ObExServiceFilter filter(16384, handler);

    std::vector<byte> payload;
    std::vector<byte> chunk = {0x41};
    AppendBytesHeader(payload, obexheader::EndOfBody, chunk);
    std::vector<byte> output = RunFilter(filter, MakePacket(0x82, payload));

    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0xD1).isTrue();
}

qor_pp_test_suite_case(ObExDispatchSuite, declaredLengthBelowMinimumClosesTheSession)
{
    ObExServiceFilter filter(16384);

    //A packet whose declared length cannot describe a packet.
    std::vector<byte> input = {0x80, 0x00, 0x01};
    std::vector<byte> output = RunFilter(filter, input);

    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0xC0).isTrue();
    qor_pp_assert_that(filter.KeepAlive()).isFalse();
}

qor_pp_test_suite_case(ObExDispatchSuite, malformedHeaderKeepsTheSessionOpen)
{
    ObExServiceFilter filter(16384);

    //A well-framed packet carrying a header whose declared length is malformed.
    std::vector<byte> payload = {obexheader::Name, 0x00, 0x02};
    std::vector<byte> output = RunFilter(filter, MakePacket(0x82, payload));

    auto packets = ParsePackets(output);
    qor_pp_assert_that(packets.size() == 1).isTrue();
    if(packets.size() != 1) return;
    qor_pp_assert_that(packets[0].opcode == 0xC0).isTrue();
    //The framing survived, so the session may continue.
    qor_pp_assert_that(filter.KeepAlive()).isTrue();
}

qor_pp_test_suite_case(ObExDispatchSuite, defaultHandlerRejectsPutAndGet)
{
    ObExServiceFilter filter(16384);

    std::vector<byte> putPayload;
    std::vector<byte> chunk = {0x41};
    AppendBytesHeader(putPayload, obexheader::EndOfBody, chunk);
    std::vector<byte> putOutput = RunFilter(filter, MakePacket(0x82, putPayload));

    auto putPackets = ParsePackets(putOutput);
    qor_pp_assert_that(putPackets.size() == 1).isTrue();
    if(putPackets.size() != 1) return;
    qor_pp_assert_that(putPackets[0].opcode == 0xC5).isTrue();

    std::vector<byte> getPayload;
    AppendTextHeader(getPayload, obexheader::Name, std::wstring(L"anything.bin"));
    std::vector<byte> getOutput = RunFilter(filter, MakePacket(0x83, getPayload));

    auto getPackets = ParsePackets(getOutput);
    qor_pp_assert_that(getPackets.size() == 1).isTrue();
    if(getPackets.size() != 1) return;
    qor_pp_assert_that(getPackets[0].opcode == 0xC4).isTrue();
}