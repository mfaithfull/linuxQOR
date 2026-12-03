// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_EXAMPLES_ADVANCED_HTTPCTRL_APP
#define QOR_PP_H_EXAMPLES_ADVANCED_HTTPCTRL_APP

#include <string>
#include "sdk/app.h"

//To customise the Application class we derive from it, as in the options
//example: the only option is the pipe leaf to connect to.
class HttpCtrlApp : public qor::Application
{
    //We must redirect the Application factory to use the HttpCtrlApp Factory
    qor_pp_declare_app_class(HttpCtrlApp)

public:

    constexpr static const char* Name = "httpctrl";

    HttpCtrlApp() = default;
    virtual ~HttpCtrlApp() = default;

    virtual const std::string Description();
    virtual const std::vector<qor::app::NamedArgSpec> NamedArguments();

    //The pipe leaf (under \\.\pipe\ the connector prepends) to connect to,
    //from --pipe, defaulting to the httpserver's control pipe when absent.
    std::string GetPipe();

private:

    std::string m_pipe;

};

//Declare the HttpCtrlApp to be a Singleton, access protected with a RecursiveMutex
qor_pp_declare_singleton(HttpCtrlApp)

#endif//QOR_PP_H_EXAMPLES_ADVANCED_HTTPCTRL_APP
