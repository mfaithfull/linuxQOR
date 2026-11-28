// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/network/clients/http/httpbaseurl.md

#include "src/configuration/configuration.h"

#include "httpbaseurl.h"

#include <cctype>

#include "src/components/protocols/uri/uribuilder.h"

namespace qor { namespace io { namespace network { namespace clients {

    using namespace qor::components::protocols;

    HTTPBaseUrl HTTPBaseUrl::Parse(const std::string& baseUrl)
    {
        HTTPBaseUrl base;

        auto sep = baseUrl.find("://");
        if(sep == std::string::npos || sep == 0)
        {
            return base;
        }

        base.m_scheme = baseUrl.substr(0, sep);
        for(char& c : base.m_scheme)
        {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }

        if(base.m_scheme == "http")
        {
            base.m_https = false;
            base.m_port = 80;
        }
        else if(base.m_scheme == "https")
        {
            base.m_https = true;
            base.m_port = 443;
        }
        else
        {
            return base;
        }

        std::string rest = baseUrl.substr(sep + 3);
        auto slash = rest.find('/');
        std::string authority = (slash == std::string::npos) ? rest : rest.substr(0, slash);
        base.m_pathPrefix = (slash == std::string::npos) ? std::string() : rest.substr(slash);

        auto colon = authority.find(':');
        if(colon != std::string::npos)
        {
            std::string portStr = authority.substr(colon + 1);
            if(portStr.empty())
            {
                return base;
            }
            int port = 0;
            for(char c : portStr)
            {
                if(!std::isdigit(static_cast<unsigned char>(c)))
                {
                    return base;
                }
                port = port * 10 + (c - '0');
            }
            if(port > 65535)
            {
                return base;
            }
            base.m_port = port;
            authority = authority.substr(0, colon);
        }

        if(authority.empty())
        {
            return base;
        }

        base.m_host = authority;
        base.m_valid = true;
        return base;
    }

    bool HTTPBaseUrl::IsValid() const
    {
        return m_valid;
    }

    const std::string& HTTPBaseUrl::GetScheme() const
    {
        return m_scheme;
    }

    const std::string& HTTPBaseUrl::GetHost() const
    {
        return m_host;
    }

    int HTTPBaseUrl::GetPort() const
    {
        return m_port;
    }

    const std::string& HTTPBaseUrl::GetPathPrefix() const
    {
        return m_pathPrefix;
    }

    bool HTTPBaseUrl::IsHttps() const
    {
        return m_https;
    }

    URI HTTPBaseUrl::ToURI() const
    {
        URIBuilder builder;
        builder.SetScheme(m_scheme).SetHost(m_host).SetPort(m_port);
        if(!m_pathPrefix.empty())
        {
            builder.SetPath(m_pathPrefix);
        }
        return builder.Build();
    }

    URI HTTPBaseUrl::Resolve(const std::string& pathWithQuery) const
    {
        std::string path = pathWithQuery;
        std::string query;
        auto q = path.find('?');
        if(q != std::string::npos)
        {
            query = path.substr(q + 1);
            path = path.substr(0, q);
        }

        std::string mergedPath = m_pathPrefix;
        if(!path.empty() && path.front() != '/')
        {
            //Relative call path resolves against the prefix's directory.
            auto lastSlash = mergedPath.rfind('/');
            mergedPath = (lastSlash == std::string::npos) ? std::string() : mergedPath.substr(0, lastSlash + 1);
            mergedPath += path;
        }
        else
        {
            if(!mergedPath.empty() && mergedPath.back() == '/' && !path.empty() && path.front() == '/')
            {
                mergedPath.pop_back();
            }
            mergedPath += path;
        }
        if(mergedPath.empty())
        {
            mergedPath = "/";
        }

        URIBuilder reference;
        reference.SetPath(mergedPath);
        if(!query.empty())
        {
            reference.SetQuery(query);
        }
        return URI(ToURI(), reference.Build());
    }

}}}}//qor::io::network::clients
