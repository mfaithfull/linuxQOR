// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/uribuilder.md

#include "src/configuration/configuration.h"

#include <stdexcept>

#include "uribuilder.h"
#include "uriescape.h"
#include "urischeme.h"
#include "uripath.h"

namespace qor { namespace components { namespace protocols {

    URIBuilder& URIBuilder::SetScheme(std::string_view scheme)
    {
        m_scheme.assign(scheme);
        return *this;
    }

    URIBuilder& URIBuilder::SetUserInfo(std::string_view user, std::string_view password)
    {
        m_user.assign(user);
        m_password.assign(password);
        m_hasAuthority = true;
        return *this;
    }

    URIBuilder& URIBuilder::SetHost(std::string_view host)
    {
        m_host.assign(host);
        m_hasAuthority = true;
        return *this;
    }

    URIBuilder& URIBuilder::SetPort(int port)
    {
        m_port = port;
        m_hasAuthority = true;
        return *this;
    }

    URIBuilder& URIBuilder::SetPath(std::string_view path)
    {
        m_path.assign(path);
        return *this;
    }

    URIBuilder& URIBuilder::SetQuery(std::string_view query)
    {
        m_query.assign(query);
        return *this;
    }

    URIBuilder& URIBuilder::SetFragment(std::string_view fragment)
    {
        m_fragment.assign(fragment);
        return *this;
    }

    URI URIBuilder::Build() const
    {
        URI uri;
        if(!m_scheme.empty())
        {
            if(!URIScheme::IsValid(m_scheme))
            {
                throw std::invalid_argument("URIBuilder::Build: invalid scheme");
            }
            uri.m_scheme = URIScheme::Normalize(m_scheme);
        }
        if(m_port < -1 || m_port > 65535)
        {
            throw std::invalid_argument("URIBuilder::Build: port out of range");
        }
        uri.m_port = m_port;
        uri.m_host.Set(m_host);
        uri.m_hasAuthority = m_hasAuthority || !uri.m_host.IsEmpty();
        if(!m_user.empty() || !m_password.empty())
        {
            uri.m_userInfo = URIEscaper::EscapeComponent(m_user, URIFormat::SafeUnescaped, URIComponentRole::UserInfo);
            if(!m_password.empty())
            {
                uri.m_userInfo += ":";
                uri.m_userInfo += URIEscaper::EscapeComponent(m_password, URIFormat::SafeUnescaped, URIComponentRole::UserInfo);
            }
        }
        std::string path = URIEscaper::EscapeComponent(m_path, URIFormat::SafeUnescaped, URIComponentRole::Path);
        if(!m_scheme.empty())
        {
            path = URIPath::RemoveDotSegments(path);
        }
        if(!URIPath::IsValid(path, uri.m_hasAuthority))
        {
            throw std::invalid_argument("URIBuilder::Build: invalid path for URI form");
        }
        uri.m_path = std::move(path);
        uri.m_query = URIEscaper::EscapeComponent(m_query, URIFormat::SafeUnescaped, URIComponentRole::Query);
        uri.m_fragment = URIEscaper::EscapeComponent(m_fragment, URIFormat::SafeUnescaped, URIComponentRole::Fragment);
        uri.m_kind = uri.m_scheme.empty() ? URIKind::Relative : URIKind::Absolute;
        return uri;
    }

}}}//qor::components::protocols