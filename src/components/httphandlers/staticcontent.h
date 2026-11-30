// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/httphandlers/staticcontent.md

#ifndef QOR_PP_H_COMPONENTS_HTTPHANDLERS_STATICCONTENT
#define QOR_PP_H_COMPONENTS_HTTPHANDLERS_STATICCONTENT

#include <string>

#include "src/configuration/configuration.h"
#include "src/components/protocols/http/server/handler/handler.h"

namespace qor { namespace components { namespace httphandlers {

    //Serves files from a filesystem root under a URL mount prefix (D74).
    //The mount prefix is stripped from the request path, the remainder is
    //percent-decoded and joined onto the root; traversal ("..", backslash,
    //absolute) is rejected with 404, a directory resolves to its
    //index.html, and a hit answers 200 with the extension's Content-Type
    //and the file as a response body-source streamed by the generator
    //(D76). Register it for GET.

    class qor_pp_module_interface(QOR_HTTPHANDLERS) StaticContentHandler :
        public qor::components::protocols::http::IHTTPHandler
    {
    public:

        StaticContentHandler(const std::string& mount, const std::string& root);

        virtual ~StaticContentHandler() = default;

        virtual void Handle(qor::ref_of<qor::components::protocols::http::HTTPRequest>::type Request,
                            qor::ref_of<qor::components::protocols::http::HTTPResponse>::type Response);

    private:

        std::string m_mount;
        std::string m_root;
    };

}}}

#endif//QOR_PP_H_COMPONENTS_HTTPHANDLERS_STATICCONTENT
