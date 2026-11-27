// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/protocol.md

#include "src/configuration/configuration.h"
#include "protocol.h"
#include "reasonphrase.h"
#include "client/requestsource/source.h"
#include "client/responsesink/sink.h"


namespace qor { namespace components { namespace protocols { namespace http {

    HTTPProtocol::HTTPProtocol() : qor::pipeline::Protocol(){ }

    HTTPProtocol::~HTTPProtocol(){ }

    io::network::sockets::eAddressFamily HTTPProtocol::GetAddressFamily() const
    {
        return io::network::sockets::eAddressFamily::AF_INet;
    }

    qor::ref_of<qor::pipeline::InlineFilter<byte>>::type HTTPProtocol::GetNewRequestFilter() const
    {            
        return new_ref<HTTPFilter>();
    }

    qor::ref_of<qor::pipeline::InlineFilter<byte>>::type HTTPProtocol::GetNewResponseFilter() const
    {                        
        return new_ref<HTTPFilter>();
    }

    size_t HTTPProtocol::GetRequestBufferSize()
    {
        return 16384;
    }

    size_t HTTPProtocol::GetResponseBufferSize()
    {
        return 16384;
    }

    std::string HTTPProtocol::GetReasonPhrase(unsigned int statusCode)
    {
        return HTTPReasonPhrase(statusCode);
    }
    
}}}}//qor::components::protocols::http