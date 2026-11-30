// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/response/response.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSE

#include "src/configuration/configuration.h"

#include <algorithm>
#include <cstddef>
#include <string>

#include "../headers/headers.h"
#include "../version.h"
#include "bodysource.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/memory/reference/reference.h"

namespace qor { namespace components { namespace protocols { namespace http {

    class qor_pp_module_interface_gcc(QOR_HTTP) HTTPResponse
    {
    public:

        HTTPResponse() : m_version{1,1}, m_statusCode{0}
        {
        }

        virtual ~HTTPResponse() = default;

        void SetValue(const std::string& value)
        {
            m_rawResponse = value;
        }

        const std::string& GetValue() const
        {
            return m_rawResponse;
        }

        bool SetStatus(const unsigned int status)
        {
            if(status >= 100 && status < 600)
            {
                m_statusCode = status;
                return true;
            }
            warning("Invalid Status Code not set. Value must be > 99 and < 600");
            return false;
        }

        unsigned int GetStatus() const
        {
            return m_statusCode;
        }

        bool IsStatusSet() const
        {
            return m_statusCode >= 100 && m_statusCode < 600;
        }

        bool IsInformational() const
        {
            return m_statusCode >= 100 && m_statusCode < 200;
        }

        bool CanHaveBody() const
        {
            return !(IsInformational() || m_statusCode == 204 || m_statusCode == 304);
        }

        void SetReasonPhrase(const std::string& reasonPhrase)
        {
            m_reasonPhrase = reasonPhrase;
        }

        const std::string& GetReasonPhrase() const
        {
            return m_reasonPhrase;
        }

        void SetVersion(const HTTPVersion& version)
        {
            m_version = version;
        }

        HTTPVersion GetVersion() const
        {
            return m_version;
        }

        Headers& GetHeaders()
        {
            return m_headers;
        }

        const Headers& GetHeaders() const
        {
            return m_headers;
        }

        void AddHeader(const std::string& key, const std::string& value)
        {
            m_headers.emplace(key,value);
        }

        void SetHeaders(const Headers& headers)
        {
            m_headers = headers;
        }

        bool HasHeader(const std::string& key) const
        {
            return m_headers.find(key) != m_headers.end();
        }

        std::string GetHeaderValue(const std::string& key, const char* def = "", size_t id = 0) const
        {
            auto rng = m_headers.equal_range(key);
            auto it = rng.first;
            std::advance(it, static_cast<int64_t>(id));
            if(it != rng.second)
            {
                return it->second;
            }
            return def;
        }

        size_t GetHeaderValueCount(const std::string& key) const
        {
            auto r = m_headers.equal_range(key);
            return static_cast<size_t>(std::distance(r.first, r.second));
        }

        Headers& GetTrailers()
        {
            return m_trailers;
        }

        const Headers& GetTrailers() const
        {
            return m_trailers;
        }

        void AddTrailer(const std::string& key, const std::string& value)
        {
            m_trailers.emplace(key,value);
        }

        void SetTrailers(const Headers& trailers)
        {
            m_trailers = trailers;
        }

        bool HasTrailer(const std::string& key) const
        {
            return m_trailers.find(key) != m_trailers.end();
        }

        std::string GetTrailerValue(const std::string& key, const char* def = "", size_t id = 0) const
        {
            auto rng = m_trailers.equal_range(key);
            auto it = rng.first;
            std::advance(it, static_cast<int64_t>(id));
            if(it != rng.second)
            {
                return it->second;
            }
            return def;
        }

        size_t GetTrailerValueCount(const std::string& key) const
        {
            auto r = m_trailers.equal_range(key);
            return static_cast<size_t>(std::distance(r.first, r.second));
        }

        void SetBody(const std::string& body)
        {
            if(!body.empty() && !CanHaveBody())
            {
                warning("Body set on a response that must not include content.");
            }
            m_body = body;
        }

        const std::string& GetBody() const
        {
            return m_body;
        }

        //A body that lives outside the response object (D76). The generator
        //streams it through the sink window instead of emitting m_body. Set
        //this instead of SetBody when the body is too large for the filter
        //buffer.
        void SetBodySource(ref_of<HTTPBodySource>::type bodySource)
        {
            m_bodySource = bodySource;
        }

        ref_of<HTTPBodySource>::type GetBodySource() const
        {
            return m_bodySource;
        }

        bool HasBodySource() const
        {
            return m_bodySource.IsNotNull();
        }

        size_t GetContentLength() const
        {
            if(!CanHaveBody())
            {
                return 0;
            }
            return HasBodySource() ? m_bodySource->GetSize() : m_body.size();
        }

        //Whether the server will keep this connection open for another request
        //after this response. The filter decides it per request from the
        //version and Connection header; the response generator reads it to
        //emit the Connection field per RFC 9112 section 9.6.1.1.
        void SetKeepAlive(bool keepAlive)
        {
            m_keepAlive = keepAlive;
        }

        bool KeepAlive() const
        {
            return m_keepAlive;
        }

    private:

        std::string m_rawResponse;

        Headers m_headers;
        Headers m_trailers;
        HTTPVersion m_version;
        unsigned int m_statusCode;
        std::string m_reasonPhrase;
        std::string m_body;
        ref_of<HTTPBodySource>::type m_bodySource;
        bool m_keepAlive{true};

    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSE
