// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_EXAMPLES_PIPESERVER
#define QOR_PP_H_EXAMPLES_PIPESERVER

#include "src/framework/app/application/application.h"

#include <string>

class PipeServerApp : public qor::Application
{
    qor_pp_declare_app_class(PipeServerApp)

public:

    constexpr static const char* Name = "Named Pipe Server Example";

    PipeServerApp() = default;
    virtual ~PipeServerApp() = default;
};

qor_pp_declare_singleton(PipeServerApp);

#endif//QOR_PP_H_EXAMPLES_PIPESERVER
