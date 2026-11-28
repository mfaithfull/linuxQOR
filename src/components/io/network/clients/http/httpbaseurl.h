// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/network/clients/http/httpbaseurl.md

#ifndef QOR_PP_H_COMPONENTS_NETWORK_CLIENTS_HTTP_HTTPBASEURL
#define QOR_PP_H_COMPONENTS_NETWORK_CLIENTS_HTTP_HTTPBASEURL

#include <string>

#include "src/components/protocols/uri/uri.h"

namespace qor { namespace io { namespace network { namespace clients {

    //Parsed, validated base URL: scheme "://" host [":" port] ["/" path-prefix].
    //The .NET HttpClient BaseAddress equivalent; parsed once per HTTPClient.
    class qor_pp_module_interface(QOR_HTTPCLIENT) HTTPBaseUrl
    {
    public:

        static HTTPBaseUrl Parse(const std::string& baseUrl);

        bool IsValid() const;
        const std::string& GetScheme() const;
        const std::string& GetHost() const;
        int GetPort() const;
        const std::string& GetPathPrefix() const;
        bool IsHttps() const;

        //The base as an absolute qor URI (scheme, authority, path-prefix).
        qor::components::protocols::URI ToURI() const;

        //RFC 3986 resolution of a call's path[?query] against the base, with the
        //path-prefix merged in: the result carries the base authority and the
        //call's path and query.
        qor::components::protocols::URI Resolve(const std::string& pathWithQuery) const;

    private:

        HTTPBaseUrl() = default;

        bool m_valid{false};
        bool m_https{false};
        std::string m_scheme;
        std::string m_host;
        int m_port{-1};
        std::string m_pathPrefix;
    };

}}}}//qor::io::network::clients

#endif//QOR_PP_H_COMPONENTS_NETWORK_CLIENTS_HTTP_HTTPBASEURL
