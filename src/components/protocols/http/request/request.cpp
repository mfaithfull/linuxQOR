// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/request/request.md

#include "src/configuration/configuration.h"
#include <cstddef>
#include <string_view>
#include "request.h"

namespace qor { namespace components { namespace protocols { namespace http {

    HTTPRequest::HTTPRequest()
    : m_uri(URIBuilder().Build())
    {
        m_version.major = 1;
        m_version.minor = 1;
    }

    Params HTTPRequest::ParseQuery() const
    {
        Params params;
        const std::string& query = m_uri.GetQuery();
        std::size_t pos = 0;
        while(pos <= query.size())
        {
            std::size_t amp = query.find('&', pos);
            std::string_view pair = query.substr(pos, amp == std::string::npos ? std::string::npos : amp - pos);
            if(!pair.empty())
            {
                std::size_t eq = pair.find('=');
                if(eq != std::string_view::npos)
                {
                    params.emplace(DecodeQueryComponent(std::string(pair.substr(0, eq))),
                                   DecodeQueryComponent(std::string(pair.substr(eq + 1))));
                }
                else
                {
                    params.emplace(DecodeQueryComponent(std::string(pair)), std::string());
                }
            }
            if(amp == std::string::npos)
            {
                break;
            }
            pos = amp + 1;
        }
        return params;
    }

    std::string HTTPRequest::AppendQueryParams(const std::string &path, const qor::components::protocols::http::Params &params)
    {
        if(params.empty())
        {
            return path;
        }
        const char delimiter = path.find('?') != std::string::npos ? '&' : '?';
        return path + delimiter + ParamsToQueryStr(params);
    }

    std::string HTTPRequest::ParamsToQueryStr(const qor::components::protocols::http::Params &params)
    {
        std::string query;

        for (auto it = params.begin(); it != params.end(); ++it)
        {
            if (it != params.begin()) { query += "&"; }
            query += EncodeQueryComponent(it->first);
            query += "=";
            query += EncodeQueryComponent(it->second);
        }
        return query;
    }
}}}} //qor::components::protocols::http
