// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "httpredirect.h"

#include <string>

using namespace qor::components::protocols::http;

RedirectHandler::RedirectHandler(HttpScheme scheme) : m_scheme(scheme)
{
}

void RedirectHandler::Handle(qor::ref_of<HTTPRequest>::type Request,
                             qor::ref_of<HTTPResponse>::type Response)
{
    //Scheme-aware Location: the target is built from the scheme this
    //endpoint serves, so the same handler on the plain and TLS endpoints
    //points the client at the matching one.
    const char* schemeName = (m_scheme == HttpScheme::Https) ? "https" : "http";

    std::string host = Request->GetHeaderValue("Host");
    if(host.empty())
    {
        host = "localhost";
    }

    Response->SetStatus(301);
    Response->AddHeader("Location", std::string(schemeName) + "://" + host + "/index.html");
    Response->AddHeader("Content-Type", "text/plain");
    Response->SetBody("Redirecting");
}
