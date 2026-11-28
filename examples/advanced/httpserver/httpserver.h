// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_EXAMPLES_HTTPSERVER
#define QOR_PP_H_EXAMPLES_HTTPSERVER

#include "src/framework/app/application/application.h"

#include <string>

class HTTPServer : public qor::Application
{
    qor_pp_declare_app_class(HTTPServer)

public:

    constexpr static const char* Name = "QOR HTTP Server";    

    HTTPServer() = default;
    virtual ~HTTPServer() = default;
};

qor_pp_declare_singleton(HTTPServer);

#endif//QOR_PP_H_EXAMPLES_HTTPSERVER
