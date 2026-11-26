// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/uri.md

#include "src/configuration/configuration.h"

#include <functional>
#include <stdexcept>

#include "uri.h"
#include "uribuilder.h"
#include "uriescape.h"
#include "urischeme.h"
#include "uripath.h"

namespace qor { namespace components { namespace protocols {

    namespace {

        std::string_view ReservedFor(URIComponentRole role)
        {
            switch(role)
            {
            case URIComponentRole::UserInfo:    return ":/?#";
            case URIComponentRole::Host:        return ":/?#";
            case URIComponentRole::Path:        return "/?#";
            case URIComponentRole::Query:       return "?#";
            case URIComponentRole::Fragment:    return "#";
            }
            return "";
        }

        std::string FormatPart(std::string_view stored, URIFormat format, URIComponentRole role)
        {
            if(format == URIFormat::UriEscaped)
            {
                return std::string(stored);
            }
            if(format == URIFormat::Unescaped)
            {
                return URIEscaper::Unescape(stored);
            }
            std::string_view reserved = ReservedFor(role);
            std::string result;
            result.reserve(stored.size());
            for(std::size_t index = 0; index < stored.size(); ++index)
            {
                char unescaped = 0;
                if(URIEscaper::HexUnescape(stored, index, unescaped))
                {
                    if(unescaped != '%' && reserved.find(unescaped) == std::string_view::npos)
                    {
                        result += unescaped;
                    }
                    else
                    {
                        result += stored.substr(index, 3);
                    }
                    index += 2;
                }
                else
                {
                    result += stored[index];
                }
            }
            return result;
        }

        int EffectivePort(int port, std::string_view scheme)
        {
            return port != -1 ? port : URIScheme::DefaultPort(scheme);
        }

        std::string PortText(int port)
        {
            return port == -1 ? std::string() : std::to_string(port);
        }

        std::string AuthorityText(const std::string& userInfo, const URIHost& host, int port, std::string_view scheme, URIFormat format, bool forcePort)
        {
            std::string result;
            if(!userInfo.empty())
            {
                result += FormatPart(userInfo, format, URIComponentRole::UserInfo);
                result += "@";
            }
            result += FormatPart(host.ToString(), format, URIComponentRole::Host);
            int effective = port;
            if(forcePort && effective == -1)
            {
                effective = URIScheme::DefaultPort(scheme);
            }
            if(effective != -1 && (forcePort || effective != URIScheme::DefaultPort(scheme)))
            {
                result += ":";
                result += std::to_string(effective);
            }
            return result;
        }

    }//anonymous namespace

    URI::URI(const URIBuilder& builder)
    : URI(builder.Build())
    {
    }

    URI::URI(const URI& base, const URI& reference)
    {
        if(!base.IsAbsoluteUri())
        {
            throw std::logic_error("URI::URI: base URI must be absolute");
        }
        m_kind = URIKind::Absolute;
        m_fragment = reference.m_fragment;
        if(!reference.m_scheme.empty())
        {
            m_scheme = reference.m_scheme;
            m_userInfo = reference.m_userInfo;
            m_host = reference.m_host;
            m_port = reference.m_port;
            m_hasAuthority = reference.m_hasAuthority;
            m_path = URIPath::RemoveDotSegments(reference.m_path);
            m_query = reference.m_query;
            return;
        }
        m_scheme = base.m_scheme;
        if(reference.m_hasAuthority)
        {
            m_userInfo = reference.m_userInfo;
            m_host = reference.m_host;
            m_port = reference.m_port;
            m_hasAuthority = true;
            m_path = URIPath::RemoveDotSegments(reference.m_path);
            m_query = reference.m_query;
            return;
        }
        m_userInfo = base.m_userInfo;
        m_host = base.m_host;
        m_port = base.m_port;
        m_hasAuthority = base.m_hasAuthority;
        if(reference.m_path.empty())
        {
            m_path = base.m_path;
            m_query = reference.m_query.empty() ? base.m_query : reference.m_query;
        }
        else if(reference.m_path[0] == '/')
        {
            m_path = URIPath::RemoveDotSegments(reference.m_path);
            m_query = reference.m_query;
        }
        else
        {
            m_path = URIPath::RemoveDotSegments(URIPath::Merge(base.m_path, reference.m_path, base.m_hasAuthority));
            m_query = reference.m_query;
        }
    }

    bool URI::IsDefaultPort() const
    {
        int def = URIScheme::DefaultPort(m_scheme);
        return m_port == -1 || m_port == def;
    }

    std::string URI::GetAuthority(URIFormat format) const
    {
        return AuthorityText(m_userInfo, m_host, m_port, m_scheme, format, false);
    }

    std::string URI::ToString(URIFormat format) const
    {
        std::string result;
        if(!m_scheme.empty())
        {
            result += m_scheme;
            result += ":";
        }
        if(m_hasAuthority)
        {
            result += "//";
            result += GetAuthority(format);
        }
        result += FormatPart(m_path, format, URIComponentRole::Path);
        if(!m_query.empty())
        {
            result += "?";
            result += FormatPart(m_query, format, URIComponentRole::Query);
        }
        if(!m_fragment.empty())
        {
            result += "#";
            result += FormatPart(m_fragment, format, URIComponentRole::Fragment);
        }
        return result;
    }

    std::string URI::GetComponents(URIComponents components, URIFormat format) const
    {
        if(has_component(components, URIComponents::AbsoluteUri))
        {
            return ToString(format);
        }
        if(has_component(components, URIComponents::HttpRequestUrl))
        {
            std::string result;
            if(!m_scheme.empty())
            {
                result += m_scheme;
                result += UriSchemeDelimiter;
            }
            result += AuthorityText(std::string(), m_host, m_port, m_scheme, format, false);
            result += FormatPart(m_path, format, URIComponentRole::Path);
            if(!m_query.empty())
            {
                result += "?";
                result += FormatPart(m_query, format, URIComponentRole::Query);
            }
            return result;
        }
        if(has_component(components, URIComponents::SchemeAndServer))
        {
            std::string result;
            if(!m_scheme.empty())
            {
                result += m_scheme;
                result += UriSchemeDelimiter;
            }
            result += AuthorityText(std::string(), m_host, m_port, m_scheme, format, false);
            return result;
        }
        if(has_component(components, URIComponents::StrongAuthority))
        {
            return AuthorityText(m_userInfo, m_host, m_port, m_scheme, format, true);
        }
        if(has_component(components, URIComponents::HostAndPort))
        {
            return AuthorityText(std::string(), m_host, m_port, m_scheme, format, true);
        }
        if(has_component(components, URIComponents::PathAndQuery))
        {
            std::string result = FormatPart(m_path, format, URIComponentRole::Path);
            if(!m_query.empty())
            {
                result += "?";
                result += FormatPart(m_query, format, URIComponentRole::Query);
            }
            return result;
        }
        if(has_component(components, URIComponents::NormalizedHost))
        {
            return std::string(m_host.GetText());
        }
        if(has_component(components, URIComponents::StrongPort))
        {
            return std::to_string(EffectivePort(m_port, m_scheme));
        }
        if(has_component(components, URIComponents::Scheme))
        {
            std::string result = m_scheme;
            if(has_component(components, URIComponents::KeepDelimiter))
            {
                result += ":";
            }
            return result;
        }
        if(has_component(components, URIComponents::UserInfo))
        {
            return FormatPart(m_userInfo, format, URIComponentRole::UserInfo);
        }
        if(has_component(components, URIComponents::Host))
        {
            return FormatPart(m_host.GetText(), format, URIComponentRole::Host);
        }
        if(has_component(components, URIComponents::Port))
        {
            return PortText(m_port);
        }
        if(has_component(components, URIComponents::Path))
        {
            return FormatPart(m_path, format, URIComponentRole::Path);
        }
        if(has_component(components, URIComponents::Query))
        {
            std::string result;
            if(has_component(components, URIComponents::KeepDelimiter))
            {
                result += "?";
            }
            result += FormatPart(m_query, format, URIComponentRole::Query);
            return result;
        }
        if(has_component(components, URIComponents::Fragment))
        {
            std::string result;
            if(has_component(components, URIComponents::KeepDelimiter))
            {
                result += "#";
            }
            result += FormatPart(m_fragment, format, URIComponentRole::Fragment);
            return result;
        }
        return std::string();
    }

    URI URI::MakeRelativeUri(const URI& base) const
    {
        if(!base.IsBaseOf(*this))
        {
            return *this;
        }
        URI result;
        std::string relative = m_path.substr(base.m_path.size());
        if(!base.m_path.empty() && base.m_path.back() != '/' && !relative.empty())
        {
            relative.erase(0, 1);
        }
        if(!relative.empty())
        {
            std::size_t slash = relative.find('/');
            std::string_view firstSegment = relative.substr(0, slash == std::string::npos ? relative.size() : slash);
            if(firstSegment.find(':') != std::string_view::npos)
            {
                relative = "./" + relative;
            }
        }
        result.m_path = std::move(relative);
        result.m_query = m_query;
        result.m_fragment = m_fragment;
        result.m_kind = URIKind::Relative;
        return result;
    }

    std::string URI::MakeRelative(const URI& base) const
    {
        return MakeRelativeUri(base).ToString();
    }

    bool URI::IsBaseOf(const URI& other) const
    {
        if(!IsAbsoluteUri() || !other.IsAbsoluteUri())
        {
            return false;
        }
        if(!URIScheme::Equals(m_scheme, other.m_scheme))
        {
            return false;
        }
        if(m_host.GetText() != other.m_host.GetText())
        {
            return false;
        }
        if(EffectivePort(m_port, m_scheme) != EffectivePort(other.m_port, other.m_scheme))
        {
            return false;
        }
        if(m_path.empty())
        {
            return true;
        }
        if(other.m_path.size() < m_path.size())
        {
            return false;
        }
        if(other.m_path.compare(0, m_path.size(), m_path) != 0)
        {
            return false;
        }
        if(m_path.back() == '/' || other.m_path.size() == m_path.size())
        {
            return true;
        }
        return other.m_path[m_path.size()] == '/';
    }

    bool URI::Equals(const URI& other) const
    {
        if(!URIScheme::Equals(m_scheme, other.m_scheme))
        {
            return false;
        }
        if(m_host.GetText() != other.m_host.GetText())
        {
            return false;
        }
        if(EffectivePort(m_port, m_scheme) != EffectivePort(other.m_port, other.m_scheme))
        {
            return false;
        }
        std::string leftPath = m_hasAuthority && m_path.empty() ? std::string("/") : m_path;
        std::string rightPath = other.m_hasAuthority && other.m_path.empty() ? std::string("/") : other.m_path;
        if(leftPath != rightPath)
        {
            return false;
        }
        return m_query == other.m_query && m_fragment == other.m_fragment;
    }

    std::size_t URI::GetHashCode() const
    {
        std::string pathForCompare = m_hasAuthority && m_path.empty() ? std::string("/") : m_path;
        std::size_t hash = std::hash<std::string>()(m_scheme);
        auto combine = [&hash](std::string_view part){ hash ^= std::hash<std::string>()(std::string(part)) + 0x9e3779b9 + (hash << 6) + (hash >> 2); };
        combine(m_host.GetText());
        combine(pathForCompare);
        combine(m_query);
        combine(m_fragment);
        combine(std::to_string(EffectivePort(m_port, m_scheme)));
        return hash;
    }

}}}//qor::components::protocolsnts::protocols