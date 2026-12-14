// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/obex/obexservicefilter.md

#include <cstring>
#include <algorithm>
#include <cctype>
#include <string>

#include "src/configuration/configuration.h"
#include "obexservicefilter.h"

namespace qor { namespace components { namespace protocols { namespace obex {

    namespace {

        //Narrow a wide OBEX string to ASCII, mapping non-ASCII to '?'.
        std::string NarrowName(const std::wstring& wide)
        {
            std::string narrow;
            narrow.reserve(wide.size());
            for(wchar_t ch : wide)
            {
                narrow.push_back(ch < 128 ? static_cast<char>(ch) : '?');
            }
            return narrow;
        }

        //Reduce a client supplied path element to a single safe name element so
        //a SETPATH name can never escape the handler's root.
        std::string SanitiseElement(const std::wstring& name)
        {
            std::string decoded = NarrowName(name);
            const std::string::size_type slash = decoded.find_last_of("/\\");
            if(slash != std::string::npos)
            {
                decoded = decoded.substr(slash + 1);
            }
            if(decoded.empty() || decoded == "." || decoded == "..")
            {
                return std::string();
            }
            return decoded;
        }

        //True when a GET's Type header asks for the folder-listing object, the
        //folder browsing request (OBEX 1.5 8.1.1.1). The Type header is located
        //by its identifier rather than its full HI byte, so any encoding the
        //client chooses is accepted, and the value is read from either the byte
        //sequence or the text form.
        bool IsFolderListing(const ObExRequest& request)
        {
            const unsigned char identifier = obexheader::Type & 0x3F;
            const ObExHeader* header = nullptr;
            for(const auto& candidate : request.headers)
            {
                if((candidate.hi & 0x3F) == identifier)
                {
                    header = &candidate;
                    break;
                }
            }
            if(header == nullptr)
            {
                return false;
            }

            std::string type;
            if(header->encoding == ObExHeader::Encoding::Text)
            {
                for(wchar_t ch : header->text)
                {
                    type.push_back(ch < 128 ? static_cast<char>(ch) : '?');
                }
            }
            else
            {
                for(byte b : header->bytes)
                {
                    type.push_back(static_cast<char>(b));
                }
            }

            //Some clients append a trailing NUL to the value.
            if(!type.empty() && type.back() == '\0')
            {
                type.pop_back();
            }
            for(char& ch : type)
            {
                ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            }
            return type == "x-obex/folder-listing";
        }

    }//anonymous namespace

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

        //SETPATH carries two bytes of fixed fields (flags and the reserved
        //constants byte) before its headers. Opcode 0x85, operation 0x05.
        if(operation == 0x05)
        {
            if(payloadLength < 2)
            {
                RespondError(0xC0);
                return;
            }
            unsigned char flags = payload[0];
            ObExRequest request;
            request.opcode = operation;
            request.final = final;
            bool endOfBody = false;
            if(!ParsePayload(payload + 2, payloadLength - 2, request, endOfBody))
            {
                RespondError(0xC0);
                return;
            }
            HandleSetPath(request, flags);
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
            //ACTION, SESSION and any unrecognised opcode.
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
            m_handler->HandlePut(object, m_currentFolder, response);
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

    //GET hands the request to the handler with the session's current folder; an
    //empty body answers in one packet and a body streams across pumps as
    //Continue packets then a final Success. A GET whose Type header asks for the
    //folder-listing object is the folder browsing request and lists the current
    //folder.
    void ObExServiceFilter::HandleGet(const ObExRequest& request)
    {
        ObExResponse response;
        try
        {
            if(IsFolderListing(request))
            {
                m_handler->HandleFolderListing(request, m_currentFolder, response);
            }
            else
            {
                m_handler->HandleGet(request, m_currentFolder, response);
            }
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

    //SETPATH moves the session's current folder. Flag bit 0 is backup (go up a
    //level before applying the name), bit 1 is don't-create. A non-empty Name
    //descends into that element relative to the current folder; an empty or
    //absent Name with no backup resets to the root. The name is reduced to a
    //single safe element so the current folder can never escape the handler's
    //root. The handler validates the target and may create it on disk when the
    //client has not set the don't-create flag; the session only moves when the
    //handler answers successfully, so a refused move leaves the folder intact.
    void ObExServiceFilter::HandleSetPath(const ObExRequest& request, unsigned char flags)
    {
        const bool backup = (flags & 0x01) != 0;
        const bool create = (flags & 0x02) == 0;
        const std::string name = SanitiseElement(request.GetName());

        std::string target = m_currentFolder;
        if(backup)
        {
            const std::string::size_type slash = target.find_last_of('/');
            target = (slash == std::string::npos) ? std::string() : target.substr(0, slash);
        }
        if(!name.empty())
        {
            target = target.empty() ? name : target + "/" + name;
        }
        else if(!backup)
        {
            target.clear();
        }

        ObExResponse response;
        try
        {
            m_handler->HandleSetPath(target, create, response);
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

        m_currentFolder = target;
        EmitResponse(response.responseCode, response.headers);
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