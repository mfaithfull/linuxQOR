// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/urihost.md

#include "src/configuration/configuration.h"

#include <stdexcept>
#include <vector>

#include "urihost.h"

namespace qor { namespace components { namespace protocols {

    namespace {

        constexpr std::string_view UnreservedChars = "-._~";
        constexpr std::string_view SubDelims = "!$&'()*+,;=";

        bool IsHexDigit(char c)
        {
            return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
        }

        std::string ToLower(std::string_view text)
        {
            std::string result(text);
            for(char& c: result)
            {
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            }
            return result;
        }

        bool ValidH16(std::string_view group)
        {
            if(group.empty() || group.size() > 4)
            {
                return false;
            }
            for(char c: group)
            {
                if(!IsHexDigit(c))
                {
                    return false;
                }
            }
            return true;
        }

        bool ValidDecOctet(std::string_view octet)
        {
            if(octet.empty() || octet.size() > 3)
            {
                return false;
            }
            for(char c: octet)
            {
                if(c < '0' || c > '9')
                {
                    return false;
                }
            }
            if(octet.size() > 1 && octet[0] == '0')
            {
                return false;
            }
            int value = 0;
            for(char c: octet)
            {
                value = value * 10 + (c - '0');
            }
            return value <= 255;
        }

        bool IsValidIPv4(std::string_view host)
        {
            std::size_t start = 0;
            int octets = 0;
            for(std::size_t index = 0; index <= host.size(); ++index)
            {
                if(index == host.size() || host[index] == '.')
                {
                    if(!ValidDecOctet(host.substr(start, index - start)))
                    {
                        return false;
                    }
                    ++octets;
                    start = index + 1;
                }
            }
            return octets == 4;
        }

        std::vector<std::string_view> SplitGroups(std::string_view part)
        {
            std::vector<std::string_view> groups;
            if(part.empty())
            {
                return groups;
            }
            std::size_t start = 0;
            for(std::size_t index = 0; index <= part.size(); ++index)
            {
                if(index == part.size() || part[index] == ':')
                {
                    groups.push_back(part.substr(start, index - start));
                    start = index + 1;
                }
            }
            return groups;
        }

        bool CountGroups(const std::vector<std::string_view>& groups, int& count, bool allowIPv4)
        {
            count = 0;
            for(std::size_t index = 0; index < groups.size(); ++index)
            {
                bool last = index + 1 == groups.size();
                if(last && allowIPv4 && groups[index].find('.') != std::string_view::npos)
                {
                    if(!IsValidIPv4(groups[index]))
                    {
                        return false;
                    }
                    count += 2;
                }
                else
                {
                    if(!ValidH16(groups[index]))
                    {
                        return false;
                    }
                    ++count;
                }
            }
            return true;
        }

        bool IsValidIPv6(std::string_view host)
        {
            if(host.empty())
            {
                return false;
            }
            std::size_t dcolon = host.find("::");
            if(dcolon != std::string_view::npos && host.find("::", dcolon + 1) != std::string_view::npos)
            {
                return false;
            }
            if(dcolon == std::string_view::npos)
            {
                int count = 0;
                return CountGroups(SplitGroups(host), count, true) && count == 8;
            }
            int headCount = 0;
            int tailCount = 0;
            if(!CountGroups(SplitGroups(host.substr(0, dcolon)), headCount, false))
            {
                return false;
            }
            if(!CountGroups(SplitGroups(host.substr(dcolon + 2)), tailCount, true))
            {
                return false;
            }
            return headCount + tailCount < 8;
        }

        bool IsValidIPvFuture(std::string_view host)
        {
            if(host.empty() || host[0] != 'v' && host[0] != 'V')
            {
                return false;
            }
            std::size_t dot = host.find('.');
            if(dot == std::string_view::npos || dot == 1 || dot + 1 == host.size())
            {
                return false;
            }
            for(std::size_t index = 1; index < dot; ++index)
            {
                if(!IsHexDigit(host[index]))
                {
                    return false;
                }
            }
            for(std::size_t index = dot + 1; index < host.size(); ++index)
            {
                char c = host[index];
                bool ok = std::isalnum(static_cast<unsigned char>(c)) || UnreservedChars.find(c) != std::string_view::npos ||
                          SubDelims.find(c) != std::string_view::npos || c == ':';
                if(!ok)
                {
                    return false;
                }
            }
            return true;
        }

        bool IsValidRegName(std::string_view host)
        {
            for(std::size_t index = 0; index < host.size(); ++index)
            {
                char c = host[index];
                if(c == '%')
                {
                    if(index + 2 >= host.size() || !IsHexDigit(host[index + 1]) || !IsHexDigit(host[index + 2]))
                    {
                        return false;
                    }
                    index += 2;
                }
                else
                {
                    bool ok = std::isalnum(static_cast<unsigned char>(c)) || UnreservedChars.find(c) != std::string_view::npos ||
                              SubDelims.find(c) != std::string_view::npos;
                    if(!ok)
                    {
                        return false;
                    }
                }
            }
            return true;
        }

        std::pair<URIHostNameType, std::string> Classify(std::string_view host)
        {
            if(host.empty())
            {
                return { URIHostNameType::Unknown, std::string() };
            }
            if(host.front() == '[')
            {
                if(host.back() != ']')
                {
                    return { URIHostNameType::Unknown, std::string() };
                }
                std::string_view inner = host.substr(1, host.size() - 2);
                if(IsValidIPv6(inner))
                {
                    return { URIHostNameType::IPv6, ToLower(inner) };
                }
                if(IsValidIPvFuture(inner))
                {
                    return { URIHostNameType::IPvFuture, ToLower(inner) };
                }
                return { URIHostNameType::Unknown, std::string() };
            }
            if(host.find(':') != std::string_view::npos)
            {
                if(IsValidIPv6(host))
                {
                    return { URIHostNameType::IPv6, ToLower(host) };
                }
                return { URIHostNameType::Unknown, std::string() };
            }
            if(IsValidIPv4(host))
            {
                return { URIHostNameType::IPV4, std::string(host) };
            }
            if(IsValidRegName(host))
            {
                URIHostNameType type = host.find('.') != std::string_view::npos ? URIHostNameType::Dns : URIHostNameType::Basic;
                return { type, ToLower(host) };
            }
            return { URIHostNameType::Unknown, std::string() };
        }

    }//anonymous namespace

    void URIHost::Set(std::string_view host)
    {
        std::pair<URIHostNameType, std::string> classified = Classify(host);
        if(!host.empty() && classified.first == URIHostNameType::Unknown)
        {
            throw std::invalid_argument("URIHost::Set: invalid host");
        }
        m_type = classified.first;
        m_text = std::move(classified.second);
    }

    std::string_view URIHost::GetText() const
    {
        return m_text;
    }

    std::string URIHost::ToString() const
    {
        if(m_type == URIHostNameType::IPv6 || m_type == URIHostNameType::IPvFuture)
        {
            return "[" + m_text + "]";
        }
        return m_text;
    }

    URIHostNameType URIHost::GetType() const
    {
        return m_type;
    }

    bool URIHost::IsEmpty() const
    {
        return m_text.empty();
    }

    bool URIHost::IsLoopback() const
    {
        if(m_type == URIHostNameType::IPV4)
        {
            return m_text.compare(0, 4, "127.") == 0;
        }
        if(m_type == URIHostNameType::IPv6)
        {
            return m_text == "::1";
        }
        return m_text == "localhost";
    }

    URIHostNameType URIHost::CheckHostName(std::string_view host)
    {
        return Classify(host).first;
    }

}}}//qor::components::protocols