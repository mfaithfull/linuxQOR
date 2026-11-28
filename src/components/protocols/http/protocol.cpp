// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/protocol.md

#include "src/configuration/configuration.h"
#include "protocol.h"
#include "reasonphrase.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //Server side request and response protocol pipeline

    HTTPProtocol::HTTPProtocol(HttpScheme scheme) : qor::pipeline::Protocol(), m_scheme(scheme){ }

    HTTPProtocol::~HTTPProtocol() = default;

    HttpScheme HTTPProtocol::GetScheme() const
    {
        return m_scheme;
    }

    io::network::sockets::eAddressFamily HTTPProtocol::GetAddressFamily() const
    {
        return io::network::sockets::eAddressFamily::AF_INet;
    }

    ref_of<pipeline::InlineFilter<byte>>::type HTTPProtocol::GetNewRequestFilter() const
    {
        return new_ref<HTTPFilter>(m_scheme, GetRequestBufferSize());
    }

    ref_of<pipeline::InlineFilter<byte>>::type HTTPProtocol::GetNewResponseFilter() const
    {
        //No server side transformation of the outgoing direction: pass the
        //generated response bytes straight through to the socket.
        return new_ref<pipeline::InlineFilter<byte>>(GetResponseBufferSize());
    }

    size_t HTTPProtocol::GetRequestBufferSize() const
    {
        return 16384;
    }

    size_t HTTPProtocol::GetResponseBufferSize() const
    {
        return 16384;
    }

    std::string HTTPProtocol::GetReasonPhrase(unsigned int statusCode)
    {
        return HTTPReasonPhrase(statusCode);
    }

}}}}//qor::components::protocols::http
