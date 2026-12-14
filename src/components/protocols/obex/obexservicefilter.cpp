// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/obex/obexservicefilter.md

#include <cstring>
#include <algorithm>

#include "src/configuration/configuration.h"
#include "obexservicefilter.h"

namespace qor { namespace components { namespace protocols { namespace obex {

    //Server side OBEX filter

    ObExServiceFilter::ObExServiceFilter(size_t itemCount, qor::ref_of<IOBexHandler>::type handler) :
        qor::pipeline::InlineFilter<qor::byte>(itemCount),
        m_handler(handler.IsNull() ? new_ref<IOBexHandler>() : handler)
    {
    }

    ObExServiceFilter::~ObExServiceFilter() = default;

    size_t ObExServiceFilter::WriteAcknowledge(size_t& itemCount)
    {
        m_sourceBuffer.WriteAcknowledge(itemCount);

        FeedCarry();
        ProcessPackets();

        //The InlineFilter contract reports through itemCount how many units the
        //filter placed in the sink buffer, so the pipeline pushes the response
        //size to the socket rather than the request size it read.
        itemCount = m_sinkBuffer.UnreadCount();

        return m_sourceBuffer.WriteCapacity();
    }

    //Move every source byte into the carry buffer, which persists across pumps
    //so a packet split mid-header or mid-body reassembles.
    void ObExServiceFilter::FeedCarry()
    {
        for(;;)
        {
            size_t count = m_sourceBuffer.UnreadCount();
            if(count == 0)
            {
                return;
            }
            byte* data = m_sourceBuffer.ReadRequest(count);
            if(data == nullptr || count == 0)
            {
                return;
            }
            m_carry.insert(m_carry.end(), data, data + count);
            m_sourceBuffer.ReadAcknowledge(count);
        }
    }

    //Extract and process every complete packet sitting in the carry buffer.
    void ObExServiceFilter::ProcessPackets()
    {
        for(;;)
        {
            //The session is closing; do not start further operations.
            if(!m_keepAlive)
            {
                return;
            }
            //A pipelined request is not handled while a GET body is still
            //streaming to the sink.
            if(m_pendingOffset < m_pendingBody.size())
            {
                return;
            }
            //A packet needs at least opcode plus the two length bytes.
            if(m_carry.size() < 3)
            {
                return;
            }
            size_t packetLength = (static_cast<size_t>(m_carry[1]) << 8) | m_carry[2];
            if(packetLength < 3)
            {
                //Fatal framing error: the declared length cannot describe a
                //packet, so the stream has no discoverable boundary past it.
                RespondError(0xC0);
                m_keepAlive = false;
                m_carry.clear();
                return;
            }
            if(m_carry.size() < packetLength)
            {
                return;
            }
            ProcessPacket(m_carry.data(), packetLength);
            m_carry.erase(m_carry.begin(), m_carry.begin() + packetLength);
        }
    }

    void ObExServiceFilter::ProcessPacket(const byte* packet, size_t length)
    {
        unsigned char opcode = packet[0];
        const byte* payload = packet + 3;
        size_t payloadLength = length - 3;

        //ABORT is the one opcode whose reserved bits are part of the value.
        if(opcode == 0xFF)
        {
            HandleAbort();
            return;
        }

        unsigned char operation = opcode & 0x1F;
        bool final = (opcode & 0x80) != 0;

        //CONNECT carries four bytes of fixed fields before its headers.
        if(operation == 0x00)
        {
            if(payloadLength < 4)
            {
                RespondError(0xC0);
                return;
            }
            unsigned char version = payload[0];
            unsigned char flags = payload[1];
            unsigned long maxLen = (static_cast<unsigned long>(payload[2]) << 8) | payload[3];
            ObExRequest request;
            request.opcode = operation;
            request.final = final;
            bool endOfBody = false;
            if(!ParsePayload(payload + 4, payloadLength - 4, request, endOfBody))
            {
                RespondError(0xC0);
                return;
            }
            HandleConnect(request, version, flags, maxLen);
            return;
        }

        ObExRequest request;
        request.opcode = operation;
        request.final = final;
        bool endOfBody = false;
        if(!ParsePayload(payload, payloadLength, request, endOfBody))
        {
            RespondError(0xC0);
            return;
        }

        switch(operation)
        {
        case 0x01:
            HandleDisconnect(request);
            break;
        case 0x02:
            HandlePut(request, endOfBody);
            break;
        case 0x03:
            HandleGet(request);
            break;
        default:
            //SETPATH, ACTION, SESSION and any unrecognised opcode.
            RespondError(0xD1);
            break;
        }
    }

    //Parse a packet payload into the request's headers and body chunk. Body and
    //End-of-Body headers contribute their bytes to bodyChunk; every other
    //header, known or unknown, is preserved. Returns false when a header is
    //malformed or truncated.
    bool ObExServiceFilter::ParsePayload(const byte* payload, size_t length, ObExRequest& request, bool& endOfBody)
    {
        endOfBody = false;
        size_t position = 0;
        while(position < length)
        {
            std::vector<ObExHeader> parsed;
            size_t consumed = obexheader::ParseHeader(payload + position, length - position, parsed);
            if(consumed == 0 || consumed == static_cast<size_t>(-1))
            {
                return false;
            }
            for(const auto& header : parsed)
            {
                if(header.hi == obexheader::Body || header.hi == obexheader::EndOfBody)
                {
                    request.bodyChunk.insert(request.bodyChunk.end(), header.bytes.begin(), header.bytes.end());
                    if(header.hi == obexheader::EndOfBody)
                    {
                        endOfBody = true;
                    }
                }
                else
                {
                    request.headers.push_back(header);
                }
            }
            position += consumed;
        }
        return true;
    }

    //CONNECT success echoes the negotiated fixed fields and any response
    //headers; a handler that throws answers with its own code and stays idle.
    void ObExServiceFilter::HandleConnect(const ObExRequest& request, unsigned char version, unsigned char flags, unsigned long maxPacketLength)
    {
        ObExResponse response;
        try
        {
            m_handler->OnConnect(request, response);
        }
        catch(const ObExError& error)
        {
            RespondError(error.GetResponseCode());
            return;
        }
        catch(...)
        {
            RespondError(0xD1);
            return;
        }

        std::vector<byte> payload;
        payload.push_back(version);
        payload.push_back(flags);
        payload.push_back(static_cast<byte>((maxPacketLength >> 8) & 0xFF));
        payload.push_back(static_cast<byte>(maxPacketLength & 0xFF));
        for(const auto& header : response.headers)
        {
            obexheader::AppendHeader(payload, header);
        }
        EmitPacket(response.responseCode | 0x80, payload.data(), payload.size());
    }

    //PUT accumulates object headers and body chunks across packets. The
    //operation completes on the Final bit or an End-of-Body header, at which
    //point the reassembled object is handed to the handler.
    void ObExServiceFilter::HandlePut(const ObExRequest& request, bool endOfBody)
    {
        if(!m_putActive)
        {
            m_putActive = true;
            m_putHeaders.clear();
            m_putBody.clear();
        }
        for(const auto& header : request.headers)
        {
            m_putHeaders.push_back(header);
        }
        m_putBody.insert(m_putBody.end(), request.bodyChunk.begin(), request.bodyChunk.end());

        if(!request.final && !endOfBody)
        {
            //Non final packet: acknowledge with Continue and wait for more.
            EmitPacket(0x90, nullptr, 0);
            return;
        }

        ObExRequest object;
        object.opcode = request.opcode;
        object.final = true;
        object.headers = m_putHeaders;
        object.bodyChunk = m_putBody;
        ResetOperation();

        ObExResponse response;
        try
        {
            m_handler->HandlePut(object, response);
        }
        catch(const ObExError& error)
        {
            RespondError(error.GetResponseCode());
            return;
        }
        catch(...)
        {
            RespondError(0xD1);
            return;
        }
        EmitResponse(response.responseCode, response.headers);
    }

    //GET hands the request to the handler; an empty body answers in one packet
    //and a body streams across pumps as Continue packets then a final Success.
    void ObExServiceFilter::HandleGet(const ObExRequest& request)
    {
        ObExResponse response;
        try
        {
            m_handler->HandleGet(request, response);
        }
        catch(const ObExError& error)
        {
            RespondError(error.GetResponseCode());
            return;
        }
        catch(...)
        {
            RespondError(0xD1);
            return;
        }

        if(response.body.empty())
        {
            EmitResponse(response.responseCode, response.headers);
            return;
        }

        m_pendingBody = response.body;
        m_pendingOffset = 0;
        m_pendingHeaders = response.headers;
        m_pendingHeadersEmitted = false;
        EmitGetChunk();
    }

    void ObExServiceFilter::HandleDisconnect(const ObExRequest& request)
    {
        ObExResponse response;
        try
        {
            m_handler->OnDisconnect(request, response);
        }
        catch(const ObExError& error)
        {
            RespondError(error.GetResponseCode());
            m_keepAlive = false;
            ResetOperation();
            return;
        }
        catch(...)
        {
            RespondError(0xD1);
            m_keepAlive = false;
            ResetOperation();
            return;
        }
        EmitResponse(response.responseCode, response.headers);
        ResetOperation();
        m_keepAlive = false;
    }

    //ABORT discards the in-flight operation and closes the session.
    void ObExServiceFilter::HandleAbort()
    {
        ResetOperation();
        EmitPacket(0xA0, nullptr, 0);
        m_keepAlive = false;
    }

    void ObExServiceFilter::ResetOperation()
    {
        m_putActive = false;
        m_putHeaders.clear();
        m_putBody.clear();
        m_pendingBody.clear();
        m_pendingOffset = 0;
        m_pendingHeaders.clear();
        m_pendingHeadersEmitted = false;
    }

    void ObExServiceFilter::RespondError(unsigned char code)
    {
        EmitResponse(code, std::vector<ObExHeader>());
    }

    void ObExServiceFilter::EmitResponse(unsigned char code, const std::vector<ObExHeader>& headers)
    {
        std::vector<byte> payload;
        for(const auto& header : headers)
        {
            obexheader::AppendHeader(payload, header);
        }
        EmitPacket(code | 0x80, payload.data(), payload.size());
    }

    //Write one length prefixed packet into the sink buffer. Returns the bytes
    //placed, or zero when the sink cannot hold the whole packet.
    size_t ObExServiceFilter::EmitPacket(unsigned char opcodeOrCode, const byte* payload, size_t payloadLength)
    {
        size_t totalLength = 3 + payloadLength;
        size_t writeCount = m_sinkBuffer.WriteCapacity();
        if(writeCount < totalLength)
        {
            return 0;
        }
        byte* space = m_sinkBuffer.WriteRequest(totalLength);
        if(space == nullptr)
        {
            return 0;
        }
        space[0] = opcodeOrCode;
        space[1] = static_cast<byte>((totalLength >> 8) & 0xFF);
        space[2] = static_cast<byte>(totalLength & 0xFF);
        if(payloadLength > 0)
        {
            memcpy(space + 3, payload, payloadLength);
        }
        m_sinkBuffer.WriteAcknowledge(totalLength);
        return totalLength;
    }

    //Emit the next GET response packet: object headers on the first packet,
    //then a Body chunk, with the last chunk carried in End-of-Body under a
    //Success code. The chunk is sized so the whole packet fits the sink.
    void ObExServiceFilter::EmitGetChunk()
    {
        size_t sinkSpace = m_sinkBuffer.WriteCapacity();
        size_t remaining = m_pendingBody.size() - m_pendingOffset;
        if(remaining == 0)
        {
            return;
        }

        std::vector<byte> headerPayload;
        size_t headersSize = 0;
        if(!m_pendingHeadersEmitted)
        {
            for(const auto& header : m_pendingHeaders)
            {
                obexheader::AppendHeader(headerPayload, header);
            }
            headersSize = headerPayload.size();
        }

        //Packet = opcode + length (3) + object headers + body header (3) + chunk.
        if(sinkSpace < 6 + headersSize)
        {
            return;
        }
        size_t maxChunk = sinkSpace - 6 - headersSize;
        if(maxChunk == 0)
        {
            return;
        }
        size_t chunkLength = std::min(remaining, maxChunk);
        bool last = (m_pendingOffset + chunkLength >= m_pendingBody.size());

        std::vector<byte> payload;
        payload.insert(payload.end(), headerPayload.begin(), headerPayload.end());
        size_t bodyHeaderLength = 3 + chunkLength;
        payload.push_back(last ? obexheader::EndOfBody : obexheader::Body);
        payload.push_back(static_cast<byte>((bodyHeaderLength >> 8) & 0xFF));
        payload.push_back(static_cast<byte>(bodyHeaderLength & 0xFF));
        payload.insert(payload.end(), m_pendingBody.begin() + m_pendingOffset, m_pendingBody.begin() + m_pendingOffset + chunkLength);

        EmitPacket(last ? 0xA0 : 0x90, payload.data(), payload.size());
        m_pendingOffset += chunkLength;
        m_pendingHeadersEmitted = true;
    }

    size_t ObExServiceFilter::ProducePendingOutput()
    {
        if(m_pendingOffset >= m_pendingBody.size())
        {
            return 0;
        }
        size_t before = m_sinkBuffer.UnreadCount();
        EmitGetChunk();
        size_t after = m_sinkBuffer.UnreadCount();
        return after - before;
    }

}}}}//qor::components::protocols::obex