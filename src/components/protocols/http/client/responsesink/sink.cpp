// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responsesink/sink.md

#include "src/configuration/configuration.h"
#include "sink.h"
#include "src/qor/flyers/log/debug.h"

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
                log::debug("HTTPSink received a complete response.");
            }
        }
    }

}}}}//qor::components::protocols::http
