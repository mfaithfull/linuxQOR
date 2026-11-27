// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/filter.md

#include "src/configuration/configuration.h"
#include "filter.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/informative.h"

using namespace qor;
using namespace qor::components;
using namespace qor::data::parser;
using namespace qor::workflow;

namespace qor { namespace components { namespace protocols { namespace http {

    HTTPFilter::HTTPFilter(size_t itemCount) : qor::pipeline::InlineFilter<qor::byte>(itemCount){ }

    HTTPFilter::~HTTPFilter() = default;

    void HTTPFilter::Filter(byte* space, byte* data, size_t& itemCount, size_t& writeCount)
    {
        ref_of<HTTPRequest>::type request = Parse(data, itemCount);
        ref_of<HTTPResponse>::type response = new_ref<HTTPResponse>();

        if(request.IsNull())
        {
            //TODO: return a Bad Request Response
            return;
        }

        if(request->GetPath() == "/")
        {
            request->SetPath("/index.html");
        }

        //TODO: Fill out Response
        if(request->GetMethod() == "GET")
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

        response::Generator responseGenerator(new_ref<pipeline::BufferContext<byte>>(&m_sinkBuffer));
        responseGenerator.SetResponse(response);
        responseGenerator.Run();
        writeCount = responseGenerator.GetContext()->GetPosition();
    }

    ref_of<HTTPRequest>::type HTTPFilter::Parse(byte* data, size_t& itemCount)
    {
        data::Parser HTTPRequestParser(new_ref<pipeline::BufferContext<uint32_t>>(&m_sourceBuffer));
        ref_of<request>::type requestState = new_ref<request>(&HTTPRequestParser);

        HTTPRequestParser.SetInitialStep(requestState.AsRef<State>());
        HTTPRequestParser.Parse();

        auto requestNode = HTTPRequestParser.PopNode().template AsRef<RequestNode>();
        if(requestNode.IsNull())
        {
            return ref_of<HTTPRequest>::type();
        }
        return requestNode->GetObject();
    }

}}}}//qor::components::protocols::http