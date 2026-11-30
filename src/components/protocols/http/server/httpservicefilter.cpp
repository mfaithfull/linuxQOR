// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/server/httpservicefilter.md

#include "src/configuration/configuration.h"
#include "httpservicefilter.h"
#include "../response/response.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/informative.h"

#include <cctype>
#include <set>
#include <string>

using namespace qor;
using namespace qor::components;
using namespace qor::data::parser;
using namespace qor::workflow;

namespace qor { namespace components { namespace protocols { namespace http {

    //Server side protocol filter

    HTTPFilter::HTTPFilter(HttpScheme scheme, size_t itemCount, ref_of<HTTPHandlerRegistry>::type handlers) :
        qor::pipeline::InlineFilter<qor::byte>(itemCount),
        m_codeBuffer(itemCount),
        m_codeContext(&m_codeBuffer),
        m_requestParser(&m_codeContext),
        m_scheme(scheme),
        m_handlers(handlers)
    {
        ref_of<request>::type requestState = new_ref<request>(&m_requestParser);
        m_requestParser.SetInitialStep(requestState);
    }

    HTTPFilter::~HTTPFilter() = default;

    size_t HTTPFilter::WriteAcknowledge(size_t& itemCount)
    {
        m_sourceBuffer.WriteAcknowledge(itemCount);

        FeedParser();

        //Handle every complete request sitting in the code buffer, not just
        //the first: one TCP segment can carry request N's body plus request
        //N+1's headers, and the parser must not wait for another Receive to
        //see it. FinalParse is never used here - a live connection has no
        //end of stream - so a body still waiting for octets stays parked
        //until the next call feeds it.
        for(;;)
        {
            //A response still streaming must reach the socket before the
            //next request is handled: its bytes own the sink buffer.
            if(m_generator.IsNotNull())
            {
                break;
            }

            m_requestParser.Parse();

            if(!m_requestParser.IsComplete())
            {
                m_requestParser.DrainParse();
                if(!m_requestParser.IsComplete())
                {
                    break;
                }
            }

            auto requestNode = m_requestParser.PopNode().template AsRef<RequestNode>();
            if(requestNode.IsNotNull())
            {
                HandleRequest(requestNode->GetObject());
            }

            m_requestParser.Reset();
            ref_of<request>::type requestState = new_ref<request>(&m_requestParser);
            m_requestParser.SetInitialStep(requestState);

            if(!m_codeContext.HasData())
            {
                break;
            }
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

        //RFC 9112 section 9.6.1.1: 1.1 persists unless either side says
        //close; 1.0 persists only if the client asks. The decision rides on
        //the response so the generator emits the Connection field, and on
        //the filter so the session can act on it.
        HTTPVersion version = Request->GetVersion();
        bool persistentByDefault = (version.major > 1) || (version.major == 1 && version.minor >= 1);
        std::string connection = Request->GetHeaderValue("Connection");
        for(char& c : connection)
        {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        bool wantsClose = connection.find("close") != std::string::npos;
        bool wantsKeepAlive = connection.find("keep-alive") != std::string::npos;
        m_keepAlive = persistentByDefault ? !wantsClose : wantsKeepAlive;

        response->SetVersion(version);
        response->SetKeepAlive(m_keepAlive);

        const char* schemeName = (m_scheme == HttpScheme::Https) ? "https" : "http";

        if(m_handlers.IsNull())
        {
            //The null registry keeps the original hardcoded dispatch for
            //constructions that register nothing (tests, other protocols).
            if(Request->GetPath() == "/")
            {
                Request->SetPath("/index.html");
            }

            if(Request->GetMethod() == "GET")
            {
                if(Request->GetPath() == "/redirect")
                {
                    //Scheme-aware Location: the target is built from the scheme
                    //this endpoint serves, so the same handler on the plain and
                    //TLS endpoints points the client at the matching one.
                    std::string host = Request->GetHeaderValue("Host");
                    if(host.empty())
                    {
                        host = "localhost";
                    }
                    response->SetStatus(301);
                    response->AddHeader("Location", std::string(schemeName) + "://" + host + "/index.html");
                    response->AddHeader("Content-Type", "text/plain");
                    response->SetBody("Redirecting");
                }
                else
                {
                    response->SetStatus(200);
                    response->AddHeader("Content-Type", "text/plain");
                    response->SetBody("Hello, World!");
                }
            }
            else
            {
                response->SetStatus(405);
                response->AddHeader("Content-Type", "text/plain");
                response->SetBody("Method Not Allowed");
            }
        }
        else
        {
            ref_of<IHTTPHandler>::type handler;
            std::set<std::string> verbs;
            auto match = m_handlers->Lookup(Request->GetPath(), Request->GetMethod(), handler, verbs);
            if(match == HTTPHandlerRegistry::Match::Handler)
            {
                handler->Handle(Request, response);
            }
            else if(match == HTTPHandlerRegistry::Match::VerbMiss)
            {
                //RFC 9110 section 15.5.6: the Allow header lists the verbs
                //the matched mount does accept.
                std::string allow;
                for(const std::string& verb : verbs)
                {
                    if(!allow.empty())
                    {
                        allow += ", ";
                    }
                    allow += verb;
                }
                response->SetStatus(405);
                response->AddHeader("Allow", allow);
                response->AddHeader("Content-Type", "text/plain");
                response->SetBody("Method Not Allowed");
            }
            else
            {
                auto fallback = m_handlers->GetFallbackHandler();
                if(fallback.IsNotNull())
                {
                    fallback->Handle(Request, response);
                }
                else
                {
                    response->SetStatus(404);
                    response->AddHeader("Content-Type", "text/plain");
                    response->SetBody("Not Found");
                }
            }
        }

        GenerateResponse(response);

        qor::log::inform("{0} request: {1} {2} -> {3}", schemeName, Request->GetMethod(), Request->GetRequestTarget(), response->GetStatus());
    }

    //Generate the response into the sink buffer. When it does not fit in one
    //window the generator is kept so ProducePendingOutput can continue it
    //after the session has flushed what was produced (D76/D77).
    void HTTPFilter::GenerateResponse(ref_of<HTTPResponse>::type response)
    {
        size_t writeCount = m_sinkBuffer.WriteCapacity();
        byte* space = m_sinkBuffer.WriteRequest(writeCount);
        if(space != nullptr && writeCount > 0)
        {
            m_genContext = new_ref<responsegenerator::Context>(space, writeCount);
            m_generator = new_ref<responsegenerator::HTTPResponseGenerator>(m_genContext);
            m_generator->SetResponse(response);
            m_generator->Run();
            size_t written = m_genContext->GetPosition();
            m_sinkBuffer.WriteAcknowledge(written);
            if(m_generator->IsComplete())
            {
                m_generator = ref_of<responsegenerator::HTTPResponseGenerator>::type();
                m_genContext = ref_of<responsegenerator::Context>::type();
            }
        }
    }

    bool HTTPFilter::HasPendingOutput() const
    {
        return m_generator.IsNotNull();
    }

    size_t HTTPFilter::ProducePendingOutput()
    {
        if(m_generator.IsNull())
        {
            return 0;
        }
        size_t writeCount = m_sinkBuffer.WriteCapacity();
        byte* space = m_sinkBuffer.WriteRequest(writeCount);
        if(space == nullptr || writeCount == 0)
        {
            return 0;
        }
        m_genContext->SetSpace(space, writeCount);
        m_generator->Run();
        size_t written = m_genContext->GetPosition();
        m_sinkBuffer.WriteAcknowledge(written);
        if(m_generator->IsComplete())
        {
            m_generator = ref_of<responsegenerator::HTTPResponseGenerator>::type();
            m_genContext = ref_of<responsegenerator::Context>::type();
        }
        return written;
    }

}}}}//qor::components::protocols::http
