// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/uripath.md

#include "src/configuration/configuration.h"

#include <cctype>

#include "uripath.h"

namespace qor { namespace components { namespace protocols {

    namespace {

        constexpr std::string_view UnreservedChars = "-._~";
        constexpr std::string_view SubDelims = "!$&'()*+,;=";

        bool IsPChar(char c)
        {
            return std::isalnum(static_cast<unsigned char>(c)) || UnreservedChars.find(c) != std::string_view::npos ||
                   SubDelims.find(c) != std::string_view::npos || c == ':' || c == '@';
        }

    }//anonymous namespace

    std::string URIPath::RemoveDotSegments(std::string_view path)
    {
        std::string output;
        std::size_t input = 0;
        while(input < path.size())
        {
            if(path.compare(input, 3, "../") == 0)
            {
                input += 3;
            }
            else if(path.compare(input, 3, "./") == 0)
            {
                input += 3;
            }
            else if(path.compare(input, 3, "/./") == 0)
            {
                input += 2;
            }
            else if(path.compare(input, 2, "/.") == 0 && input + 2 == path.size())
            {
                output += '/';
                input += 2;
            }
            else if(path.compare(input, 4, "/../") == 0)
            {
                input += 3;
                std::size_t lastSlash = output.rfind('/');
                if(lastSlash != std::string::npos)
                {
                    output.erase(lastSlash);
                }
                else
                {
                    output.clear();
                }
            }
            else if(path.compare(input, 3, "/..") == 0 && input + 3 == path.size())
            {
                output += '/';
                input += 3;
                std::size_t lastSlash = output.rfind('/');
                if(lastSlash != std::string::npos)
                {
                    output.erase(lastSlash + 1);
                }
                else
                {
                    output.clear();
                }
            }
            else if((path.compare(input, 1, ".") == 0 || path.compare(input, 2, "..") == 0) &&
                    (input + (path[input + 1] == '.' ? 2u : 1u) == path.size()))
            {
                input = path.size();
            }
            else
            {
                std::size_t nextSlash = path.find('/', input + 1);
                if(nextSlash == std::string_view::npos)
                {
                    nextSlash = path.size();
                }
                output += path.substr(input, nextSlash - input);
                input = nextSlash;
            }
        }
        return output;
    }

    std::string URIPath::Merge(std::string_view basePath, std::string_view referencePath, bool baseHasAuthority)
    {
        if(baseHasAuthority && basePath.empty())
        {
            return std::string("/") + std::string(referencePath);
        }
        std::size_t lastSlash = basePath.rfind('/');
        if(lastSlash == std::string_view::npos)
        {
            return std::string(referencePath);
        }
        return std::string(basePath.substr(0, lastSlash + 1)) + std::string(referencePath);
    }

    bool URIPath::IsValid(std::string_view path, bool hasAuthority)
    {
        if(hasAuthority && !path.empty() && path[0] != '/')
        {
            return false;
        }
        if(!hasAuthority && path.compare(0, 2, "//") == 0)
        {
            return false;
        }
        if(!hasAuthority)
        {
            std::size_t firstSlash = path.find('/');
            std::string_view firstSegment = path.substr(0, firstSlash == std::string_view::npos ? path.size() : firstSlash);
            if(firstSegment.find(':') != std::string_view::npos)
            {
                return false;
            }
        }
        for(std::size_t index = 0; index < path.size(); ++index)
        {
            char c = path[index];
            if(c == '%')
            {
                if(index + 2 >= path.size() || !std::isxdigit(static_cast<unsigned char>(path[index + 1])) ||
                   !std::isxdigit(static_cast<unsigned char>(path[index + 2])))
                {
                    return false;
                }
                index += 2;
            }
            else if(!IsPChar(c) && c != '/')
            {
                return false;
            }
        }
        return true;
    }

    bool URIPath::IsAbsolute(std::string_view path)
    {
        return !path.empty() && path[0] == '/';
    }

}}}//qor::components::protocols