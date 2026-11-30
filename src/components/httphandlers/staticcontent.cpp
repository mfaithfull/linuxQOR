// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/httphandlers/staticcontent.md

#include "staticcontent.h"

#include <cctype>
#include <filesystem>
#include <string_view>
#include <system_error>

#include "src/components/protocols/http/response/bodysource.h"
#include "src/qor/memory/reference/reference.h"

namespace qor { namespace components { namespace httphandlers {

    namespace {

        int HexDigit(char c)
        {
            if(c >= '0' && c <= '9') return c - '0';
            if(c >= 'a' && c <= 'f') return c - 'a' + 10;
            if(c >= 'A' && c <= 'F') return c - 'A' + 10;
            return -1;
        }

        std::string PercentDecode(const std::string& encoded)
        {
            std::string decoded;
            decoded.reserve(encoded.size());
            for(size_t i = 0; i < encoded.size(); ++i)
            {
                if(encoded[i] == '%' && i + 2 < encoded.size())
                {
                    int hi = HexDigit(encoded[i + 1]);
                    int lo = HexDigit(encoded[i + 2]);
                    if(hi >= 0 && lo >= 0)
                    {
                        decoded.push_back(static_cast<char>((hi << 4) | lo));
                        i += 2;
                        continue;
                    }
                }
                decoded.push_back(encoded[i]);
            }
            return decoded;
        }

        std::string_view ContentTypeFor(const std::string& path)
        {
            std::string ext;
            std::string::size_type dot = path.rfind('.');
            if(dot != std::string::npos)
            {
                ext = path.substr(dot + 1);
                for(char& c : ext) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            }

            if(ext == "html" || ext == "htm") return "text/html";
            if(ext == "css") return "text/css";
            if(ext == "js") return "application/javascript";
            if(ext == "json") return "application/json";
            if(ext == "txt") return "text/plain";
            if(ext == "png") return "image/png";
            if(ext == "jpg" || ext == "jpeg") return "image/jpeg";
            if(ext == "gif") return "image/gif";
            if(ext == "svg") return "image/svg+xml";
            if(ext == "ico") return "image/x-icon";
            if(ext == "pdf") return "application/pdf";
            if(ext == "woff") return "font/woff";
            if(ext == "woff2") return "font/woff2";
            return "application/octet-stream";
        }

    }//anonymous namespace

    StaticContentHandler::StaticContentHandler(const std::string& mount, const std::string& root) :
        m_mount(mount), m_root(root)
    {
    }

    void StaticContentHandler::Handle(qor::ref_of<qor::components::protocols::http::HTTPRequest>::type Request,
                                      qor::ref_of<qor::components::protocols::http::HTTPResponse>::type Response)
    {
        const std::string& path = Request->GetPath();

        if(path.size() < m_mount.size() || path.compare(0, m_mount.size(), m_mount) != 0)
        {
            Response->SetStatus(404);
            return;
        }

        std::string remainder = path.substr(m_mount.size());
        //A mount that does not end in '/' must match at a '/' boundary, so
        //"/static" never claims "/staticfoo". A mount that does end in '/'
        //("/" or "/static/") leaves the rest of the path directly.
        if(!remainder.empty() && remainder[0] != '/' && m_mount.back() != '/')
        {
            Response->SetStatus(404);
            return;
        }

        std::string decoded = PercentDecode(remainder);

        if(decoded.find('\\') != std::string::npos || decoded.find(':') != std::string::npos
            || decoded.compare(0, 2, "//") == 0)
        {
            Response->SetStatus(404);
            return;
        }

        std::filesystem::path file(m_root);
        std::string::size_type start = 0;
        while(start < decoded.size())
        {
            std::string::size_type slash = decoded.find('/', start);
            std::string segment = decoded.substr(start,
                (slash == std::string::npos) ? std::string::npos : slash - start);
            if(segment == "..")
            {
                Response->SetStatus(404);
                return;
            }
            if(!segment.empty() && segment != ".")
            {
                file /= segment;
            }
            if(slash == std::string::npos) break;
            start = slash + 1;
        }

        std::error_code ec;
        if(std::filesystem::is_directory(file, ec))
        {
            file /= "index.html";
        }

        if(!std::filesystem::is_regular_file(file, ec))
        {
            Response->SetStatus(404);
            return;
        }

        std::uintmax_t size = std::filesystem::file_size(file, ec);
        if(ec)
        {
            Response->SetStatus(404);
            return;
        }

        Response->SetStatus(200);
        Response->AddHeader("Content-Type", std::string(ContentTypeFor(file.string())));
        Response->SetBodySource(new_ref<qor::components::protocols::http::HTTPBodySource>(
            file.string(), static_cast<size_t>(size)));
    }

}}}
