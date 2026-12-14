// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_EXAMPLES_OBEXSERVER_OBEXFILEHANDLER
#define QOR_PP_H_EXAMPLES_OBEXSERVER_OBEXFILEHANDLER

#include <filesystem>
#include <string>

#include "src/components/protocols/obex/obexhandler.h"
#include "src/framework/io/filesystem/path.h"

//Server handler that stores pushed objects and serves them back. PUT writes
//the reassembled object under the example's obexroot; GET reads a file back
//out of it through the QOR filesystem. Client names are sanitised to a single
//path element so a client cannot escape the root (as StaticContentHandler
//does for HTTP).

class ObexFileHandler : public qor::components::protocols::obex::IOBexHandler
{
public:

    ObexFileHandler(const std::string& root);

    virtual void HandlePut(const qor::components::protocols::obex::ObExRequest& request,
                           const std::string& currentFolder,
                           qor::components::protocols::obex::ObExResponse& response) override;
    virtual void HandleGet(const qor::components::protocols::obex::ObExRequest& request,
                           const std::string& currentFolder,
                           qor::components::protocols::obex::ObExResponse& response) override;
    virtual void HandleFolderListing(const qor::components::protocols::obex::ObExRequest& request,
                                     const std::string& currentFolder,
                                     qor::components::protocols::obex::ObExResponse& response) override;
    virtual void HandleSetPath(const std::string& currentFolder,
                               bool create,
                               qor::components::protocols::obex::ObExResponse& response) override;

private:

    //Narrow and sanitise the OBEX Name header to a single file name element.
    std::string SanitiseName(const std::wstring& name) const;

    //Resolve a session-relative folder against the handler root. Each element
    //is re-checked so a malformed current folder cannot escape the root. The
    //root is taken through Path::ToString so the path crosses the DLL boundary
    //as a plain string rather than a converted std::filesystem::path.
    std::filesystem::path ResolveFolder(const std::string& currentFolder) const;

    qor::io::filesystem::Path m_root;
};

#endif//QOR_PP_H_EXAMPLES_OBEXSERVER_OBEXFILEHANDLER