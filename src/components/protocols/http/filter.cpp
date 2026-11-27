// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/filter.md

#include "src/configuration/configuration.h"
#include "filter.h"
#include "response/response.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/informative.h"

using namespace qor;
using namespace qor::components;
using namespace qor::data::parser;
using namespace qor::workflow;

namespace qor { namespace components { namespace protocols { namespace http {

    //Server side protocol filter

    HTTPFilter::HTTPFilter(size_t itemCount) :
        qor::pipeline::InlineFilter<qor::byte>(itemCount),
        m_codeBuffer(itemCount),
        m_codeContext(&m_codeBuffer),
        m_requestParser(&m_codeContext)
    {
        ref_of<request>::type requestState = new_ref<request>(&m_requestParser);
        m_requestParser.SetInitialStep(requestState);
    }

    HTTPFilter::~HTTPFilter() = default;

    size_t HTTPFilter::WriteAcknowledge(size_t& itemCount)
    {
        m_sourceBuffer.WriteAcknowledge(itemCount);

        FeedParser();

        m_requestParser.FinalParse();

        if(m_requestParser.IsComplete())
        {
            auto requestNode = m_requestParser.PopNode().template AsRef<RequestNode>();
            if(requestNode.IsNotNull())
            {
                HandleRequest(requestNode->GetObject());
            }

            ref_of<request>::type requestState = new_ref<request>(&m_requestParser);
            m_requestParser.SetInitialStep(requestState);
        }

        //The InlineFilter contract reports through itemCount how many units the
        //filter placed in the sink buffer, so the pipeline pushes the response
        //size to the socket rather than the request size it read.
        itemCount = m_sinkBuffer.UnreadCount();

        return m_sourceBuffer.WriteCapacity();
    }

    //The request grammar matches uint32_t code points, so widen the byte stream
    //from the source buffer into the code buffer before parsing, as HTTPSink does.
    void HTTPFilter::FeedParser()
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
            size_t moveCount = count;
            uint32_t* write = reinterpret_cast<uint32_t*>(m_codeBuffer.WriteRequest(moveCount));
            if(write != nullptr && moveCount > 0)
            {
                for(size_t i = 0; i < moveCount; ++i)
                {
                    write[i] = static_cast<uint32_t>(static_cast<unsigned char>(data[i]));
                }
                m_codeBuffer.WriteAcknowledge(moveCount);
            }
            m_sourceBuffer.ReadAcknowledge(moveCount);
            if(moveCount == 0)
            {
                //The code buffer is full and the parser has made no room for more.
                return;
            }
        }
    }

    void HTTPFilter::HandleRequest(ref_of<HTTPRequest>::type Request)
    {
        ref_of<HTTPResponse>::type response = new_ref<HTTPResponse>();

        if(Request->GetPath() == "/")
        {
            Request->SetPath("/index.html");
        }

        //TODO: Replace with per path handler dispatch
        if(Request->GetMethod() == "GET")
        {
            response->SetStatus(200);
            response->AddHeader("Content-Type", "text/plain");
            response->SetBody("Hello, World!");
        }
        else
        {
            response->SetStatus(405);
            response->AddHeader("Content-Type", "text/plain");
            response->SetBody("Method Not Allowed");
        }

        size_t writeCount = m_sinkBuffer.WriteCapacity();
        byte* space = m_sinkBuffer.WriteRequest(writeCount);
        if(space != nullptr && writeCount > 0)
        {
            response::HTTPResponseGenerator responseGenerator(new_ref<response::Context>(space, writeCount));
            responseGenerator.SetResponse(response);
            responseGenerator.Run();
            size_t written = responseGenerator.GetContext()->GetPosition();
            m_sinkBuffer.WriteAcknowledge(written);
        }
    }

}}}}//qor::components::protocols::http
