// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_EXAMPLE_HTTPSERVER_HTTPREDIRECT
#define QOR_PP_EXAMPLE_HTTPSERVER_HTTPREDIRECT

#include "src/components/protocols/http/server/handler/handler.h"
#include "src/components/protocols/http/scheme.h"

//Example-local handler proving the registration seam: it replaces the old
//hardcoded /redirect branch in the filter. The filter's scheme is private
//and the handler contract passes only request+response, so the endpoint's
//scheme is given to the handler at registration.

class RedirectHandler : public qor::components::protocols::http::IHTTPHandler
{
public:

    RedirectHandler(qor::components::protocols::http::HttpScheme scheme);

    virtual ~RedirectHandler() = default;

    virtual void Handle(qor::ref_of<qor::components::protocols::http::HTTPRequest>::type Request,
                        qor::ref_of<qor::components::protocols::http::HTTPResponse>::type Response);

private:

    qor::components::protocols::http::HttpScheme m_scheme;
};

#endif//QOR_PP_EXAMPLE_HTTPSERVER_HTTPREDIRECT
