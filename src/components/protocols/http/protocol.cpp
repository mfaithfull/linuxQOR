// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/protocol.md

#include "src/configuration/configuration.h"
#include "protocol.h"
#include "reasonphrase.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //Server side request and response protocol pipeline

    HTTPProtocol::HTTPProtocol(HttpScheme scheme) : qor::pipeline::Protocol(), m_scheme(scheme), m_handlers(new_ref<HTTPHandlerRegistry>()){ }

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
        //The per-connection filter gets the protocol's shared registry: the
        //table is built once before the first accept and read-only after.
        return new_ref<HTTPFilter>(m_scheme, GetRequestBufferSize(), m_handlers);
    }

    ref_of<pipeline::InlineFilter<byte>>::type HTTPProtocol::GetNewResponseFilter() const
    {
        //No server side transformation of the outgoing direction: pass the
        //generated response bytes straight through to the socket.
        return new_ref<pipeline::InlineFilter<byte>>(GetResponseBufferSize());
    }

    size_t HTTPProtocol::GetRequestBufferSize() const
    {
        return m_requestBufferSize;
    }

    size_t HTTPProtocol::GetResponseBufferSize() const
    {
        return 16384;
    }

    //The chunk budget for streamed response bodies is the request buffer size
    //handed to each filter, so it must be set before the pipeline is built.
    void HTTPProtocol::SetRequestBufferSize(size_t itemCount)
    {
        m_requestBufferSize = itemCount;
    }

    void HTTPProtocol::AddHandler(const std::string& path, const std::vector<std::string>& verbs, ref_of<IHTTPHandler>::type handler)
    {
        m_handlers->AddHandler(path, verbs, handler);
    }

    void HTTPProtocol::SetFallbackHandler(ref_of<IHTTPHandler>::type handler)
    {
        m_handlers->SetFallbackHandler(handler);
    }

    std::string HTTPProtocol::GetReasonPhrase(unsigned int statusCode)
    {
        return HTTPReasonPhrase(statusCode);
    }

}}}}//qor::components::protocols::http
