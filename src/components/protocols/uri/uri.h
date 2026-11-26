// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/uri.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_URI
#define QOR_PP_H_COMPONENTS_PROTOCOLS_URI

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>
#include <string_view>

#include "urivocabulary.h"
#include "urihost.h"
#include "urischeme.h"

namespace qor { namespace components { namespace protocols {

    class URIBuilder;

    class qor_pp_module_interface(QOR_URI) URI
    {
    public:
        URI(const URIBuilder& builder);
        URI(const URI& base, const URI& reference);

        const std::string& GetScheme() const { return m_scheme; }
        const std::string& GetUserInfo() const { return m_userInfo; }
        std::string_view GetHost() const { return m_host.GetText(); }
        URIHost GetHostObject() const { return m_host; }
        URIHostNameType GetHostType() const { return m_host.GetType(); }
        int GetPort() const { return m_port; }
        const std::string& GetPath() const { return m_path; }
        const std::string& GetQuery() const { return m_query; }
        const std::string& GetFragment() const { return m_fragment; }
        URIKind GetKind() const { return m_kind; }
        bool HasAuthority() const { return m_hasAuthority; }

        bool IsAbsoluteUri() const { return m_kind == URIKind::Absolute; }
        bool IsFile() const { return URIScheme::Equals(m_scheme, UriSchemeFile); }
        bool IsLoopback() const { return m_host.IsLoopback(); }
        bool IsUNC() const { return IsFile() && !m_host.IsEmpty(); }
        bool IsDefaultPort() const;

        std::string GetAuthority(URIFormat format = URIFormat::UriEscaped) const;
        std::string ToString(URIFormat format = URIFormat::UriEscaped) const;
        std::string GetComponents(URIComponents components, URIFormat format = URIFormat::UriEscaped) const;
        URI MakeRelativeUri(const URI& base) const;
        std::string MakeRelative(const URI& base) const;
        bool IsBaseOf(const URI& other) const;
        bool Equals(const URI& other) const;
        std::size_t GetHashCode() const;

        bool operator==(const URI& other) const { return Equals(other); }
        bool operator!=(const URI& other) const { return !Equals(other); }

    private:
        friend class URIBuilder;

        URI() = default;

        std::string m_scheme;
        std::string m_userInfo;
        URIHost m_host;
        int m_port = -1;
        std::string m_path;
        std::string m_query;
        std::string m_fragment;
        URIKind m_kind = URIKind::Indeterminate;
        bool m_hasAuthority = false;
    };

}}}//qor::components::protocols

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_URI