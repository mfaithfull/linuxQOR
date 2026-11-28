// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/network/clients/http/httpclient.md

#ifndef QOR_PP_H_COMPONENTS_NETWORK_CLIENTS_HTTP_HTTPCLIENT
#define QOR_PP_H_COMPONENTS_NETWORK_CLIENTS_HTTP_HTTPCLIENT

#include <ctime>
#include <string>

#include "src/components/io/network/client/netclient.h"
#include "src/components/io/network/clients/http/httpbaseurl.h"
#include "src/components/io/network/clients/http/httpclientresult.h"
#include "src/components/protocols/http/client/requestsource/source.h"
#include "src/components/protocols/http/client/responsesink/sink.h"
#include "src/components/protocols/http/response/response.h"

namespace qor { namespace io { namespace network { namespace clients {

    //Synchronous REST facade over NetworkClient + HTTPSource/HTTPSink, shaped after the .NET HttpClient.
    class qor_pp_module_interface(QOR_HTTPCLIENT) HTTPClient
    {
    public:

        explicit HTTPClient(const std::string& baseUrl);
        virtual ~HTTPClient() = default;

        //0 (the default) means no timeout; the connect value feeds the
        //socket connector's timeout_sec, the read value bounds each recv in
        //the receive loop and a breach reports Error::TimedOut.
        void SetConnectTimeout(time_t seconds);
        void SetReadTimeout(time_t seconds);

        Result Send(qor::ref_of<qor::components::protocols::http::HTTPRequest>::type req);

        Result Receive();

        inline Result Get(const std::string &path)
        {
            return Get(path, qor::components::protocols::http::Headers());
        }

        inline Result Get(const std::string &path, const qor::components::protocols::http::Params &params, const qor::components::protocols::http::Headers &headers)
        {
            if (params.empty()) { return Get(path, headers); }

            std::string path_with_query = qor::components::protocols::http::HTTPRequest::AppendQueryParams(path, params);
            return Get(path_with_query, headers);
        }

        Result Get(const std::string &path, const qor::components::protocols::http::Headers &headers);

        Result Post(const std::string &path, const qor::components::protocols::http::Headers &headers, const std::string &body, const std::string &contentType);

        inline Result Post(const std::string &path)
        {
            return Post(path, qor::components::protocols::http::Headers(), std::string(), std::string());
        }

        inline Result Post(const std::string &path, const qor::components::protocols::http::Headers &headers)
        {
            return Post(path, headers, std::string(), std::string());
        }

        inline Result Post(const std::string &path, const qor::components::protocols::http::Params &params, const qor::components::protocols::http::Headers &headers)
        {
            if (params.empty()) { return Post(path, headers); }
            return Post(qor::components::protocols::http::HTTPRequest::AppendQueryParams(path, params), headers, std::string(), std::string());
        }

        Result Put(const std::string &path, const qor::components::protocols::http::Headers &headers, const std::string &body, const std::string &contentType);

        inline Result Put(const std::string &path)
        {
            return Put(path, qor::components::protocols::http::Headers(), std::string(), std::string());
        }

        inline Result Put(const std::string &path, const qor::components::protocols::http::Headers &headers)
        {
            return Put(path, headers, std::string(), std::string());
        }

        inline Result Put(const std::string &path, const qor::components::protocols::http::Params &params, const qor::components::protocols::http::Headers &headers)
        {
            if (params.empty()) { return Put(path, headers); }
            return Put(qor::components::protocols::http::HTTPRequest::AppendQueryParams(path, params), headers, std::string(), std::string());
        }

        Result Patch(const std::string &path, const qor::components::protocols::http::Headers &headers, const std::string &body, const std::string &contentType);

        inline Result Patch(const std::string &path)
        {
            return Patch(path, qor::components::protocols::http::Headers(), std::string(), std::string());
        }

        inline Result Patch(const std::string &path, const qor::components::protocols::http::Headers &headers)
        {
            return Patch(path, headers, std::string(), std::string());
        }

        inline Result Patch(const std::string &path, const qor::components::protocols::http::Params &params, const qor::components::protocols::http::Headers &headers)
        {
            if (params.empty()) { return Patch(path, headers); }
            return Patch(qor::components::protocols::http::HTTPRequest::AppendQueryParams(path, params), headers, std::string(), std::string());
        }

        Result Delete(const std::string &path, const qor::components::protocols::http::Headers &headers, const std::string &body, const std::string &contentType);

        inline Result Delete(const std::string &path)
        {
            return Delete(path, qor::components::protocols::http::Headers(), std::string(), std::string());
        }

        inline Result Delete(const std::string &path, const qor::components::protocols::http::Headers &headers)
        {
            return Delete(path, headers, std::string(), std::string());
        }

        inline Result Delete(const std::string &path, const qor::components::protocols::http::Params &params, const qor::components::protocols::http::Headers &headers)
        {
            if (params.empty()) { return Delete(path, headers); }
            return Delete(qor::components::protocols::http::HTTPRequest::AppendQueryParams(path, params), headers, std::string(), std::string());
        }

        Result Head(const std::string &path, const qor::components::protocols::http::Headers &headers);

        inline Result Head(const std::string &path)
        {
            return Head(path, qor::components::protocols::http::Headers());
        }

        Result Options(const std::string &path, const qor::components::protocols::http::Headers &headers);

        inline Result Options(const std::string &path)
        {
            return Options(path, qor::components::protocols::http::Headers());
        }

    protected:

        bool Connect()
        {
            return m_client.Connect();
        }

        void Disconnect()
        {
            m_client.Disconnect();
        }

    private:

        qor::ref_of<qor::components::protocols::http::HTTPRequest>::type BuildRequest(const std::string &method, const std::string &path, const qor::components::protocols::http::Headers &headers);

        bool TryConnect();

        Result DoVerb(const std::string &method, const std::string &path, const qor::components::protocols::http::Headers &headers, const std::string &body, const std::string &contentType);

        HTTPBaseUrl m_base;
        bool m_connected{false};
        time_t m_connectTimeout{0};
        time_t m_readTimeout{0};

        qor::io::network::components::NetworkClient m_client;
        qor::pipeline::ByteBuffer m_requestBuffer;
        qor::pipeline::ByteBuffer m_responseBuffer;
        qor::components::protocols::http::HTTPSource m_source;
        qor::components::protocols::http::HTTPSink m_sink;
    };

}}}}//qor::io::network::clients

#endif//QOR_PP_H_COMPONENTS_NETWORK_CLIENTS_HTTP_HTTPCLIENT
