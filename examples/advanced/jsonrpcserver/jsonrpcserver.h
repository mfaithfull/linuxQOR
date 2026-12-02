// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_EXAMPLES_JSONRPCSERVER
#define QOR_PP_H_EXAMPLES_JSONRPCSERVER

#include "src/framework/app/application/application.h"

#include <string>

class JsonRpcServer : public qor::Application
{
    qor_pp_declare_app_class(JsonRpcServer)

public:

    constexpr static const char* Name = "JSON-RPC Server Example";

    JsonRpcServer() = default;
    virtual ~JsonRpcServer() = default;
};

qor_pp_declare_singleton(JsonRpcServer);

#endif//QOR_PP_H_EXAMPLES_JSONRPCSERVER
