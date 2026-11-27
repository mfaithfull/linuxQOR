// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/request/request.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_REQUEST
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_REQUEST

#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>

#include "params.h"
#include "query.h"
#include "../headers/headers.h"
#include "../version.h"
#include "src/components/protocols/uri/uri.h"
#include "src/components/protocols/uri/uribuilder.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //RFC 9110 section 7.1 request-target forms
    enum class RequestTargetForm
    {
        OriginForm,
        AbsoluteForm,
        AuthorityForm,
        AsteriskForm
    };

    class qor_pp_module_interface(QOR_HTTP) HTTPRequest
    {
    public:

        HTTPRequest();
        virtual ~HTTPRequest() = default;

        void SetMethod(const std::string& method)
        {
            m_method = method;
        }

        const std::string& GetMethod() const
        {
            return m_method;
        }

        void SetURI(const URI& uri)
        {
            m_uri = uri;
            m_targetForm = uri.IsAbsoluteUri() ? RequestTargetForm::AbsoluteForm : RequestTargetForm::OriginForm;
        }

        const URI& GetURI() const
        {
            return m_uri;
        }

        void SetTargetForm(RequestTargetForm form)
        {
            m_targetForm = form;
        }

        RequestTargetForm GetTargetForm() const
        {
            return m_targetForm;
        }

        std::string GetRequestTarget() const
        {
            switch(m_targetForm)
            {
            case RequestTargetForm::AsteriskForm:
                return "*";
            case RequestTargetForm::AuthorityForm:
                return m_uri.GetAuthority();
            case RequestTargetForm::AbsoluteForm:
                return m_uri.GetComponents(URIComponents::HttpRequestUrl);
            default:
                return m_uri.GetComponents(URIComponents::PathAndQuery);
            }
        }

        void SetPath(const std::string& path)
        {
            SetURI(RebuildURI(path, m_uri.GetQuery()));
        }

        const std::string& GetPath() const
        {
            return m_uri.GetPath();
        }

        void SetQuery(const std::string& query)
        {
            SetURI(RebuildURI(m_uri.GetPath(), query));
        }

        const std::string& GetQuery() const
        {
            return m_uri.GetQuery();
        }

        void SetHeaders(const Headers& headers)
        {
            m_headers = headers;
        }

        const Headers& GetHeaders() const
        {
            return m_headers;
        }

        void SetTrailers(const Headers& trailers)
        {
            m_trailers = trailers;
        }

        const Headers& GetTrailers() const
        {
            return m_trailers;
        }

        void SetBody(const std::string& body)
        {
            m_body = body;
        }

        const std::string& GetBody() const
        {
            return m_body;
        }

        void SetVersion(unsigned int major, unsigned int minor)
        {
            m_version.major = major;
            m_version.minor = minor;
        }

        HTTPVersion GetVersion() const
        {
            return m_version;
        }

        bool HasHeader(const std::string &key) const
        {
            return m_headers.find(key) != m_headers.end();
        }

        bool HasTrailer(const std::string &key) const
        {
            return m_trailers.find(key) != m_trailers.end();
        }

        bool HasParam(const std::string &key) const
        {
            const Params params = ParseQuery();
            return params.find(key) != params.end();
        }

        std::string GetHeaderValue(const std::string &key, const char* def = "", size_t id = 0) const
        {
            auto rng = m_headers.equal_range(key);
            auto it = rng.first;
            std::advance(it, static_cast<int64_t>(id));
            if (it != rng.second)
            {
                return it->second.c_str();
            }
            return def;
        }

        std::string GetTrailerValue(const std::string &key, const char* def = "", size_t id = 0) const
        {
            auto rng = m_trailers.equal_range(key);
            auto it = rng.first;
            std::advance(it, static_cast<int64_t>(id));
            if (it != rng.second)
            {
                return it->second.c_str();
            }
            return def;
        }

        std::string GetParamValue(const std::string &key, size_t id = 0) const
        {
            const Params params = ParseQuery();
            auto rng = params.equal_range(key);
            auto it = rng.first;
            std::advance(it, static_cast<int64_t>(id));
            if (it != rng.second)
            {
                return it->second;
            }
            return std::string();
        }

        void AddHeader(const std::string &key, const std::string &value)
        {
            m_headers.emplace(key,value);
        }

        void AddTrailer(const std::string &key, const std::string &value)
        {
            m_trailers.emplace(key,value);
        }

        size_t GetHeaderValueCount(const std::string &key) const
        {
            auto r = m_headers.equal_range(key);
            return static_cast<size_t>(std::distance(r.first, r.second));
        }

        size_t GetTrailerValueCount(const std::string &key) const
        {
            auto r = m_trailers.equal_range(key);
            return static_cast<size_t>(std::distance(r.first, r.second));
        }

        size_t GetParamValueCount(const std::string &key) const
        {
            const Params params = ParseQuery();
            auto r = params.equal_range(key);
            return static_cast<size_t>(std::distance(r.first, r.second));
        }

        bool IsMultipartFormData() const
        {
            static constexpr std::string_view multipartFormData = "multipart/form-data";
            const std::string contentType = GetHeaderValue("Content-Type");
            return contentType.size() >= multipartFormData.size() &&
                   case_ignore::equal(contentType.substr(0, multipartFormData.size()), std::string(multipartFormData));
        }

        static std::string AppendQueryParams(const std::string &path, const qor::components::protocols::http::Params &params);
        static std::string ParamsToQueryStr(const qor::components::protocols::http::Params &params);

    private:

        URI RebuildURI(const std::string& path, const std::string& query) const
        {
            URIBuilder builder;
            if(!m_uri.GetScheme().empty())
            {
                builder.SetScheme(m_uri.GetScheme());
            }
            if(m_uri.HasAuthority())
            {
                builder.SetHost(m_uri.GetHost());
                builder.SetPort(m_uri.GetPort());
            }
            builder.SetPath(path);
            builder.SetQuery(query);
            return builder.Build();
        }

        Params ParseQuery() const;

        std::string m_method;
        URI m_uri;
        RequestTargetForm m_targetForm = RequestTargetForm::OriginForm;
        Headers m_headers;
        Headers m_trailers;
        std::string m_body;
        HTTPVersion m_version;
    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_REQUEST
