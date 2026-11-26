// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/urivocabulary.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIVOCABULARY
#define QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIVOCABULARY

#include <cstdint>
#include <string_view>

namespace qor { namespace components { namespace protocols {

    enum class URIKind
    {
        Indeterminate = 0,
        Absolute = 1,
        Relative = 2
    };

    enum class URIFormat
    {
        UriEscaped = 1,
        Unescaped = 2,
        SafeUnescaped = 3,
    };

    enum class URIHostNameType
    {
        Unknown = 0,
        Basic,
        Dns,
        IPV4,
        IPv6,
        IPvFuture,
    };

    enum class URIComponentRole
    {
        UserInfo,
        Host,
        Path,
        Query,
        Fragment,
    };

    enum class URIComponents : std::int64_t
    {
        None                    = 0,
        Scheme                  = 1,
        UserInfo                = 2,
        Host                    = 4,
        Port                    = 8,
        SchemeAndServer         = 13,
        Path                    = 16,
        Query                   = 32,
        PathAndQuery            = 48,
        HttpRequestUrl          = 61,
        Fragment                = 64,
        AbsoluteUri             = 127,
        StrongPort              = 128,
        HostAndPort             = 132,
        StrongAuthority         = 134,
        NormalizedHost          = 256,
        KeepDelimiter           = 1073741824,
    };

    inline URIComponents operator|(URIComponents a, URIComponents b)
    {
        return static_cast<URIComponents>(static_cast<std::int64_t>(a) | static_cast<std::int64_t>(b));
    }

    inline URIComponents operator&(URIComponents a, URIComponents b)
    {
        return static_cast<URIComponents>(static_cast<std::int64_t>(a) & static_cast<std::int64_t>(b));
    }

    inline bool has_component(URIComponents set, URIComponents flag)
    {
        return (static_cast<std::int64_t>(set) & static_cast<std::int64_t>(flag)) == static_cast<std::int64_t>(flag) && flag != URIComponents::None;
    }

    struct URICreationOptions
    {
        bool DangerousDisablePathAndQueryCanonicalization = false;
    };

    inline constexpr std::string_view UriSchemeDelimiter = "://";
    inline constexpr std::string_view UriSchemeFile = "file";
    inline constexpr std::string_view UriSchemeFtp = "ftp";
    inline constexpr std::string_view UriSchemeFtps = "ftps";
    inline constexpr std::string_view UriSchemeGopher = "gopher";
    inline constexpr std::string_view UriSchemeHttp = "http";
    inline constexpr std::string_view UriSchemeHttps = "https";
    inline constexpr std::string_view UriSchemeMailto = "mailto";
    inline constexpr std::string_view UriSchemeNetPipe = "net.pipe";
    inline constexpr std::string_view UriSchemeNetTcp = "net.tcp";
    inline constexpr std::string_view UriSchemeNews = "news";
    inline constexpr std::string_view UriSchemeNntp = "nntp";
    inline constexpr std::string_view UriSchemeSftp = "sftp";
    inline constexpr std::string_view UriSchemeSsh = "ssh";
    inline constexpr std::string_view UriSchemeTelnet = "telnet";
    inline constexpr std::string_view UriSchemeWs = "ws";
    inline constexpr std::string_view UriSchemeWss = "wss";

}}}//qor::components::protocols

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIVOCABULARY