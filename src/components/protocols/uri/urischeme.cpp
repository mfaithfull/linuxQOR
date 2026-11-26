// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/urischeme.md

#include "src/configuration/configuration.h"

#include <array>
#include <cctype>

#include "urischeme.h"

namespace qor { namespace components { namespace protocols {

    namespace {

        struct SchemeEntry
        {
            std::string_view name;
            int port;
        };

        constexpr std::array<SchemeEntry, 15> _knownSchemes =
        {
            SchemeEntry{ UriSchemeFile, -1 },
            SchemeEntry{ UriSchemeFtp, 21 },
            SchemeEntry{ UriSchemeFtps, 990 },
            SchemeEntry{ UriSchemeGopher, 70 },
            SchemeEntry{ UriSchemeHttp, 80 },
            SchemeEntry{ UriSchemeHttps, 443 },
            SchemeEntry{ UriSchemeMailto, -1 },
            SchemeEntry{ UriSchemeNetPipe, -1 },
            SchemeEntry{ UriSchemeNetTcp, -1 },
            SchemeEntry{ UriSchemeNews, 119 },
            SchemeEntry{ UriSchemeNntp, 119 },
            SchemeEntry{ UriSchemeSftp, 22 },
            SchemeEntry{ UriSchemeSsh, 22 },
            SchemeEntry{ UriSchemeTelnet, 23 },
            SchemeEntry{ UriSchemeWs, 80 },
        };

        const SchemeEntry* FindEntry(std::string_view scheme)
        {
            for(const auto& entry: _knownSchemes)
            {
                if(URIScheme::Equals(entry.name, scheme))
                {
                    return &entry;
                }
            }
            if(URIScheme::Equals(UriSchemeWss, scheme))
            {
                static constexpr SchemeEntry wss{ UriSchemeWss, 443 };
                return &wss;
            }
            return nullptr;
        }

    }//anonymous namespace

    bool URIScheme::IsValid(std::string_view scheme)
    {
        if(scheme.empty() || !std::isalpha(static_cast<unsigned char>(scheme[0])))
        {
            return false;
        }
        for(std::size_t index = 1; index < scheme.size(); ++index)
        {
            char c = scheme[index];
            bool ok = std::isalnum(static_cast<unsigned char>(c)) || c == '+' || c == '-' || c == '.';
            if(!ok)
            {
                return false;
            }
        }
        return true;
    }

    bool URIScheme::Equals(std::string_view left, std::string_view right)
    {
        if(left.size() != right.size())
        {
            return false;
        }
        for(std::size_t index = 0; index < left.size(); ++index)
        {
            if(std::tolower(static_cast<unsigned char>(left[index])) != std::tolower(static_cast<unsigned char>(right[index])))
            {
                return false;
            }
        }
        return true;
    }

    std::string URIScheme::Normalize(std::string_view scheme)
    {
        std::string result(scheme);
        for(char& c: result)
        {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        return result;
    }

    int URIScheme::DefaultPort(std::string_view scheme)
    {
        const SchemeEntry* entry = FindEntry(scheme);
        return entry != nullptr ? entry->port : -1;
    }

    bool URIScheme::IsKnown(std::string_view scheme)
    {
        return FindEntry(scheme) != nullptr;
    }

}}}//qor::components::protocols