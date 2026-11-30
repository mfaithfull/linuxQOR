// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/server/handler/handler.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_HANDLER
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_HANDLER

#include "src/configuration/configuration.h"
#include "src/qor/memory/reference/reference.h"
#include "../../request/request.h"
#include "../../response/response.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //Path/verb registered request handler. Concrete handlers are built with
    //new_ref and held in ref_of<IHTTPHandler>. Handle fills status, headers
    //and body on the response the filter created; keep-alive, version echo,
    //logging and response generation stay in the filter.

    class qor_pp_module_interface_gcc(QOR_HTTP) IHTTPHandler
    {
    public:

        virtual ~IHTTPHandler() = default;

        virtual void Handle(ref_of<HTTPRequest>::type Request, ref_of<HTTPResponse>::type Response) = 0;
    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_HANDLER
