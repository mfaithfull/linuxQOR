// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_EXAMPLES_HTTPSERVER
#define QOR_PP_H_EXAMPLES_HTTPSERVER

#include <string>
#include "src/framework/app/application/application.h"

class HTTPServerApp : public qor::Application
{
    qor_pp_declare_app_class(HTTPServerApp)

public:

    constexpr static const char* Name = "QOR HTTP Server";

    HTTPServerApp() = default;
    virtual ~HTTPServerApp()
    {
    }

};

qor_pp_declare_singleton(HTTPServerApp);

#endif//QOR_PP_H_EXAMPLES_HTTPSERVER
