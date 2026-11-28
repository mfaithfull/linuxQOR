// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/network/clients/http/httpclient.md

#include "src/configuration/configuration.h"

#include "httpclient.h"

#include "src/components/protocols/http/protocol.h"
#include "src/qor/flyers/error/errorbase.h"

#include <chrono>

namespace qor { namespace io { namespace network { namespace clients {

    using namespace qor::components::protocols::http;

    HTTPClient::HTTPClient(const std::string& baseUrl) : m_base(HTTPBaseUrl::Parse(baseUrl))
    {
        if(!m_base.IsValid() || m_base.IsHttps())
        {
            //Invalid base or https (D68: TLS deferred) leaves the client unwired; calls fail.
            return;
        }
        auto httpProtocol = qor::new_ref<HTTPProtocol>();
        m_requestBuffer.SetCapacity(httpProtocol->GetRequestBufferSize()); //TODO: provide configuration
        m_responseBuffer.SetCapacity(httpProtocol->GetResponseBufferSize()); //TODO: provide configuration
        m_source.SetBuffer(m_requestBuffer);
        m_sink.SetBuffer(m_responseBuffer);

        //Wire up the standard Network client to use our provided source, sink and buffers with the HTTP Protocol
        m_client.SetProtocol(httpProtocol);
        m_client.SetSource(&m_source, m_requestBuffer);
        m_client.SetSink(&m_sink, m_responseBuffer);
        m_client.Configure(m_base.GetHost(), m_base.GetPort());
    }

    void HTTPClient::SetConnectTimeout(time_t seconds)
    {
        m_connectTimeout = seconds;
        if(m_base.IsValid() && !m_base.IsHttps())
        {
            m_client.Configure(m_base.GetHost(), m_base.GetPort(), std::string(),
                qor::io::network::sockets::eAddressFamily::AF_INet, 0, false, false, m_connectTimeout);
        }
    }

    void HTTPClient::SetReadTimeout(time_t seconds)
    {
        m_readTimeout = seconds;
    }

    bool HTTPClient::TryConnect()
    {
        //The winqor socket layer escalates a refused connect (WSAECONNREFUSED)
        //into a thrown continuable flyer; the facade reports it as an error
        //value instead.
        try
        {
            return Connect();
        }
        catch(qor::ErrorBase&)
        {
            return false;
        }
    }

    Result HTTPClient::Send(qor::ref_of<HTTPRequest>::type req)
    {
        Result result;
        if(!m_base.IsValid())
        {
            result.error = Error::InvalidBaseUrl;
            return result;
        }
        if(m_base.IsHttps())
        {
            result.error = Error::UnsupportedScheme;
            return result;
        }
        //D64: one connection is held across calls; connect only when not already connected.
        if(!m_connected)
        {
            if(!TryConnect())
            {
                result.error = Error::ConnectionRefused;
                return result;
            }
            m_connected = true;
        }
        m_source.SetRequest(req);
        bool sent = false;
        try
        {
            sent = m_client.Send();
        }
        catch(qor::ErrorBase&)
        {
            sent = false;
        }
        if(sent)
        {
            return result;
        }
        //D64: a kept-alive socket may have gone stale; disconnect, reconnect
        //once and retry once, then report failure.
        if(m_connected)
        {
            Disconnect();
            m_connected = false;
            if(TryConnect())
            {
                m_connected = true;
                m_source.SetRequest(req);
                bool resent = false;
                try
                {
                    resent = m_client.Send();
                }
                catch(qor::ErrorBase&)
                {
                    resent = false;
                }
                if(resent)
                {
                    return result;
                }
            }
        }
        result.error = Error::SendFailed;
        return result;
    }

    Result HTTPClient::Receive()
    {
        Result result;
        //D65: re-arm the sink for the next response on the kept-alive connection.
        m_sink.Reset();
        //A read timeout bounds each blocking recv (a timed-out read ends the
        //pump like a closed socket) and puts a wall-clock deadline on the
        //whole exchange; past it a failed pump is a timeout, not a close.
        std::chrono::steady_clock::time_point deadline;
        const bool timed = m_readTimeout > 0;
        if(timed)
        {
            m_client.SetRecvTimeout(m_readTimeout, 0);
            deadline = std::chrono::steady_clock::now() + std::chrono::seconds(m_readTimeout);
        }
        //D64: completion is decided by the sink's framing, never by socket
        //EOS; keep pumping until the whole response is parsed.
        bool pumpOk = true;
        while(!m_sink.IsComplete())
        {
            if(timed && std::chrono::steady_clock::now() >= deadline)
            {
                pumpOk = false;
                break;
            }
            //A timed-out recv surfaces as an escalated flyer, not a false
            //return; treat it like a failed pump and classify below.
            bool pumped = false;
            try
            {
                pumped = m_client.Receive();
            }
            catch(qor::ErrorBase&)
            {
                pumped = false;
            }
            if(!pumped)
            {
                pumpOk = false;
                break;
            }
        }
        if(!pumpOk)
        {
            //The peer closed before the framing was satisfied, whatever the
            //parser made of the octets it did send; or the read deadline
            //expired first.
            Disconnect();
            m_connected = false;
            result.error = (timed && std::chrono::steady_clock::now() >= deadline)
                ? Error::TimedOut : Error::ConnectionClosed;
            return result;
        }
        if(m_sink.IsInError())
        {
            //The peer sent bytes the response grammar rejects; the
            //connection state is untrustworthy, so drop it.
            Disconnect();
            m_connected = false;
            result.error = Error::ParseFailed;
            return result;
        }
        result.response = m_sink.GetResponse();
        //D64: if the server said close, drop the connection.
        if(result.response.IsNotNull() && !result.response->KeepAlive())
        {
            Disconnect();
            m_connected = false;
        }
        return result;
    }

    qor::ref_of<HTTPRequest>::type HTTPClient::BuildRequest(const std::string &method, const std::string &path, const Headers &headers)
    {
        qor::ref_of<HTTPRequest>::type req = qor::new_ref<HTTPRequest>();
        req->SetMethod(method);
        req->SetURI(m_base.Resolve(path));
        //The merged URI is absolute (authority needed for Host), but the wire target stays origin-form.
        req->SetTargetForm(RequestTargetForm::OriginForm);
        req->SetHeaders(headers);
        return req;
    }

    Result HTTPClient::DoVerb(const std::string &method, const std::string &path, const Headers &headers, const std::string &body, const std::string &contentType)
    {
        Result result;
        //Resolve on an invalid base would build a malformed URI, so reject
        //the base before touching the request builder.
        if(!m_base.IsValid())
        {
            result.error = Error::InvalidBaseUrl;
            return result;
        }
        if(m_base.IsHttps())
        {
            result.error = Error::UnsupportedScheme;
            return result;
        }
        qor::ref_of<HTTPRequest>::type req = BuildRequest(method, path, headers);
        if(!body.empty())
        {
            req->SetBody(body);
        }
        if(!contentType.empty())
        {
            req->AddHeader("Content-Type", contentType);
        }
        Result sent = Send(std::move(req));
        if(!sent.IsOk())
        {
            return sent;
        }
        return Receive();
    }

    Result HTTPClient::Get(const std::string &path, const Headers &headers)
    {
        return DoVerb("GET", path, headers, std::string(), std::string());
    }

    Result HTTPClient::Post(const std::string &path, const Headers &headers, const std::string &body, const std::string &contentType)
    {
        return DoVerb("POST", path, headers, body, contentType);
    }

    Result HTTPClient::Put(const std::string &path, const Headers &headers, const std::string &body, const std::string &contentType)
    {
        return DoVerb("PUT", path, headers, body, contentType);
    }

    Result HTTPClient::Patch(const std::string &path, const Headers &headers, const std::string &body, const std::string &contentType)
    {
        return DoVerb("PATCH", path, headers, body, contentType);
    }

    Result HTTPClient::Delete(const std::string &path, const Headers &headers, const std::string &body, const std::string &contentType)
    {
        return DoVerb("DELETE", path, headers, body, contentType);
    }

    Result HTTPClient::Head(const std::string &path, const Headers &headers)
    {
        return DoVerb("HEAD", path, headers, std::string(), std::string());
    }

    Result HTTPClient::Options(const std::string &path, const Headers &headers)
    {
        return DoVerb("OPTIONS", path, headers, std::string(), std::string());
    }

}}}}//qor::io::network::clients
