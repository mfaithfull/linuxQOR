// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_EXAMPLES_OBEXSERVER
#define QOR_PP_H_EXAMPLES_OBEXSERVER

#include "src/framework/app/application/application.h"

class ObexServer : public qor::Application
{
    qor_pp_declare_app_class(ObexServer)

public:

    constexpr static const char* Name = "QOR OBEX Server";

    ObexServer() = default;
    virtual ~ObexServer() = default;
};

qor_pp_declare_singleton(ObexServer);

#endif//QOR_PP_H_EXAMPLES_OBEXSERVER