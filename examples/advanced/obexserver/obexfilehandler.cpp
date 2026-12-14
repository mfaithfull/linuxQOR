// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "obexfilehandler.h"

#include <filesystem>
#include <sstream>
#include <vector>

#include "src/platform/platform.h"
#include "src/framework/io/filesystem/filesystem.h"
#include "src/framework/io/filesystem/file/file.h"
#include "src/qor/flyers/error/error.h"

using namespace qor;
using namespace qor::io;
using namespace qor::components::protocols::obex;

namespace {

std::string ToNarrow(const std::wstring& wide)
{
    std::string narrow;
    narrow.reserve(wide.size());
    for(wchar_t ch : wide)
    {
        narrow.push_back(ch < 128 ? static_cast<char>(ch) : '?');
    }
    return narrow;
}

std::wstring ToWide(const std::string& narrow)
{
    std::wstring wide;
    wide.reserve(narrow.size());
    for(char ch : narrow)
    {
        wide.push_back(static_cast<wchar_t>(static_cast<unsigned char>(ch)));
    }
    return wide;
}

//Escape the XML attribute-sensitive characters so a file or folder name with
//& < > " cannot corrupt the folder-listing object.
std::string EscapeXml(const std::string& value)
{
    std::string escaped;
    escaped.reserve(value.size());
    for(char ch : value)
    {
        switch(ch)
        {
        case '&': escaped += "&amp;"; break;
        case '<': escaped += "&lt;"; break;
        case '>': escaped += "&gt;"; break;
        case '"': escaped += "&quot;"; break;
        default: escaped.push_back(ch); break;
        }
    }
    return escaped;
}

}//anonymous namespace

ObexFileHandler::ObexFileHandler(const std::string& root) : m_root(root)
{
}

std::string ObexFileHandler::SanitiseName(const std::wstring& name) const
{
    std::string decoded = ToNarrow(name);

    //A client may send a path; keep only the last element so the object can
    //never land outside the root.
    std::string::size_type slash = decoded.find_last_of("/\\");
    if(slash != std::string::npos)
    {
        decoded = decoded.substr(slash + 1);
    }
    if(decoded.empty() || decoded == "." || decoded == "..")
    {
        return std::string();
    }
    return decoded;
}

std::filesystem::path ObexFileHandler::ResolveFolder(const std::string& currentFolder) const
{
    //The handler root plus the session-relative current folder. An empty
    //current folder is the root. Each element is re-checked so a malformed
    //current folder cannot escape the root. The root is taken through
    //Path::ToString so the path crosses the DLL boundary as a plain string
    //rather than a converted std::filesystem::path.
    std::filesystem::path folder(m_root.ToString());
    std::istringstream elements(currentFolder);
    std::string element;
    while(std::getline(elements, element, '/'))
    {
        if(!element.empty() && element != "." && element != "..")
        {
            folder /= element;
        }
    }
    return folder;
}

void ObexFileHandler::HandlePut(const ObExRequest& request, const std::string& currentFolder, ObExResponse& response)
{
    const std::string fileName = SanitiseName(request.GetName());
    if(fileName.empty())
    {
        response.responseCode = 0xD1;
        return;
    }

    //The object belongs in the session's current folder, so the target is the
    //current folder plus the sanitised object name. An empty current folder is
    //the root.
    const std::string relativeName = currentFolder.empty() ? fileName : currentFolder + "/" + fileName;

    auto fileSystem = ThePlatform(qor_shared)->GetSubsystem<FileSystem>();
    filesystem::Index index(m_root, relativeName);
    auto file = fileSystem->Open(index, ReadWrite);
    if(file.IsNull())
    {
        response.responseCode = 0xD1;
        return;
    }

    //File::Write takes a non-const buffer, so the reassembled body is copied.
    std::vector<byte> body(request.bodyChunk);
    const int64_t written = file->Write(body.data(), body.size());
    if(written < 0 || static_cast<size_t>(written) != body.size())
    {
        response.responseCode = 0xD1;
        return;
    }

    response.responseCode = 0xA0;
}

void ObexFileHandler::HandleGet(const ObExRequest& request, const std::string& currentFolder, ObExResponse& response)
{
    const std::string fileName = SanitiseName(request.GetName());
    if(fileName.empty())
    {
        response.responseCode = 0xC4;
        return;
    }

    //The object is read from the session's current folder plus the sanitised
    //object name; an empty current folder is the root.
    const std::string relativeName = currentFolder.empty() ? fileName : currentFolder + "/" + fileName;

    auto fileSystem = ThePlatform(qor_shared)->GetSubsystem<FileSystem>();
    filesystem::Index index(m_root, relativeName);
    if(!index.Exists() || !index.IsRegularFile())
    {
        response.responseCode = 0xC4;
        return;
    }

    auto file = fileSystem->Open(index, ReadOnly);
    if(file.IsNull())
    {
        response.responseCode = 0xC4;
        return;
    }

    const std::uintmax_t size = index.Size();
    std::vector<byte> data(static_cast<size_t>(size));
    const int64_t bytesRead = file->Read(data.data(), data.size());
    if(bytesRead < 0)
    {
        response.responseCode = 0xC4;
        return;
    }
    data.resize(static_cast<size_t>(bytesRead));

    response.responseCode = 0xA0;

    ObExHeader nameHeader;
    nameHeader.hi = obexheader::Name;
    nameHeader.encoding = ObExHeader::Encoding::Text;
    nameHeader.text = ToWide(fileName);
    response.headers.push_back(nameHeader);

    ObExHeader typeHeader;
    typeHeader.hi = obexheader::Type;
    typeHeader.encoding = ObExHeader::Encoding::Bytes;
    const std::string type = "application/octet-stream";
    typeHeader.bytes.assign(type.begin(), type.end());
    response.headers.push_back(typeHeader);

    ObExHeader lengthHeader;
    lengthHeader.hi = obexheader::Length;
    lengthHeader.encoding = ObExHeader::Encoding::FourByte;
    lengthHeader.number = static_cast<unsigned long>(data.size());
    response.headers.push_back(lengthHeader);

    response.body = std::move(data);
}

void ObexFileHandler::HandleFolderListing(const ObExRequest& request, const std::string& currentFolder, ObExResponse& response)
{
    const std::filesystem::path folder = ResolveFolder(currentFolder);

    std::error_code ec;
    const bool isDirectory = std::filesystem::is_directory(folder, ec);
    if(!isDirectory)
    {
        response.responseCode = 0xC4;
        return;
    }

    std::error_code iterEc;
    std::filesystem::directory_iterator iterator(folder, iterEc);
    if(iterEc)
    {
        response.responseCode = 0xC4;
        return;
    }

    //The folder-listing object is XML (OBEX 1.5 9.1): a folder-listing element
    //holding one folder or file element per directory entry.
    std::string listing = "<folder-listing>";
    for(const auto& entry : iterator)
    {
        std::error_code entryEc;
        const std::string name = entry.path().filename().string();
        if(std::filesystem::is_directory(entry, entryEc))
        {
            listing += "<folder name=\"" + EscapeXml(name) + "\"/>";
        }
        else if(std::filesystem::is_regular_file(entry, entryEc))
        {
            const std::uintmax_t size = entry.file_size(entryEc);
            listing += "<file name=\"" + EscapeXml(name) + "\" size=\"" + std::to_string(size) + "\"/>";
        }
    }
    listing += "</folder-listing>";

    response.responseCode = 0xA0;
    response.body.assign(listing.begin(), listing.end());
}

void ObexFileHandler::HandleSetPath(const std::string& currentFolder, bool create, ObExResponse& response)
{
    const std::filesystem::path folder = ResolveFolder(currentFolder);

    std::error_code ec;
    if(std::filesystem::is_directory(folder, ec))
    {
        response.responseCode = 0xA0;
        return;
    }

    //The target does not exist. When the client set the Don't-Create flag the
    //move is refused rather than creating the folder on disk.
    if(!create)
    {
        throw ObExError(0xC4, "The folder does not exist");
    }

    //Create the folder and any missing parents.
    std::filesystem::create_directories(folder, ec);
    if(ec)
    {
        throw ObExError(0xD1, "The folder could not be created");
    }
    response.responseCode = 0xA0;
}