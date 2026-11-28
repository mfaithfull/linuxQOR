// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responsesink/sink.md

#include "src/configuration/configuration.h"
#include "sink.h"
#include "src/qor/flyers/log/debug.h"

#include <cctype>

namespace qor { namespace components { namespace protocols { namespace http {

    HTTPSink::HTTPSink() : m_codeBuffer(65536), m_context(&m_codeBuffer), m_parser(&m_context)
    {
        m_parser.SetInitialStep(new_ref<response>(&m_parser));
    }

    ref_of<HTTPResponse>::type HTTPSink::GetResponse()
    {
        return m_response;
    }

    bool HTTPSink::IsComplete() const
    {
        return m_parseDone;
    }

    bool HTTPSink::IsInError()
    {
        //A parse that ended without yielding a response node (a truncated
        //body fails its framing in the final parse) is an error even when
        //the parser itself never raised an exception.
        return m_parser.IsInError() || (m_parseDone && !m_haveResponse);
    }

    void HTTPSink::Reset()
    {
        //Mirror the server filter re-arm: fresh parser state and a cleared
        //code buffer so stale code points cannot leak into the next response.
        m_parseDone = false;
        m_haveResponse = false;
        m_response = qor::new_ref<HTTPResponse>();
        m_context.Reset();
        m_parser.Reset();
        m_parser.SetInitialStep(new_ref<response>(&m_parser));
    }

    pipeline::FlowState HTTPSink::Write(size_t& unitsWritten, size_t unitsToWrite)
    {
        pipeline::FlowState flowResult = Sink::Write(unitsWritten, unitsToWrite);
        //The base Write skips Push once the source reports end of stream, so
        //the final parse has to be driven from here when the stream closes.
        if(!m_parseDone && GetBuffer() && GetBuffer()->GetEOS())
        {
            m_parser.FinalParse();
            m_parseDone = true;
            ExtractResponse();
        }
        return flowResult;
    }

    size_t HTTPSink::WriteBytes(byte* data, size_t bytesToWrite)
    {
        if(m_parseDone)
        {
            return bytesToWrite;
        }
        size_t consumed = 0;
        while(consumed < bytesToWrite)
        {
            size_t count = bytesToWrite - consumed;
            uint32_t* write = reinterpret_cast<uint32_t*>(m_codeBuffer.WriteRequest(count));
            if(write != nullptr && count > 0)
            {
                for(size_t i = 0; i < count; ++i)
                {
                    write[i] = static_cast<uint32_t>(static_cast<unsigned char>(data[consumed + i]));
                }
                m_codeBuffer.WriteAcknowledge(count);
                consumed += count;
            }
            m_parser.Parse();
            if(!m_parser.IsComplete())
            {
                //Zero-length and forbidden bodies need no octets: their
                //steps only run once the parse is drained, as in the
                //server's service filter.
                m_parser.DrainParse();
            }
            if(m_parser.IsComplete())
            {
                m_parseDone = true;
                ExtractResponse();
                return bytesToWrite;
            }
            if(write == nullptr || count == 0)
            {
                //The code buffer is full and the parse made no room for more.
                break;
            }
        }
        return consumed;
    }

    void HTTPSink::ExtractResponse()
    {
        auto node = m_parser.PopNode();
        if(node.IsNotNull())
        {
            auto responseNode = node.AsRef<ResponseNode>();
            if(responseNode.IsNotNull())
            {
                m_response = responseNode->GetObject();
                m_haveResponse = true;
                ApplyKeepAlive();
                log::debug("HTTPSink received a complete response.");
            }
        }
    }

    //Mirror the server filter's RFC 9112 section 9.6.1.1 decision: 1.1 persists
    //unless either side says close; 1.0 persists only if the client asked. The
    //facade drops the socket on !KeepAlive(), so the parsed response must carry
    //the server's intent rather than the member's default.
    void HTTPSink::ApplyKeepAlive()
    {
        HTTPVersion version = m_response->GetVersion();
        bool persistentByDefault = (version.major > 1) || (version.major == 1 && version.minor >= 1);
        std::string connection = m_response->GetHeaderValue("Connection");
        for(char& c : connection)
        {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        bool wantsClose = connection.find("close") != std::string::npos;
        bool wantsKeepAlive = connection.find("keep-alive") != std::string::npos;
        m_response->SetKeepAlive(persistentByDefault ? !wantsClose : wantsKeepAlive);
    }

}}}}//qor::components::protocols::http
