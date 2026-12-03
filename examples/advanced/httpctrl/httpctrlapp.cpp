// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "httpctrlapp.h"
#include "src/framework/event/delegate/bindmember.h"

/*Redirects the Application singleton factory to use the HttpCtrlApp factory
This ensures all requests to get an Application instance will really get
the single HttpCtrlApp instance*/
qor_pp_redirect_app_class(HttpCtrlApp)

using namespace qor;
using namespace qor::app;

const std::string HttpCtrlApp::Description()
{
    return std::string("Send the stop command to a running httpserver over its JSON-RPC control pipe");
}

const std::vector<NamedArgSpec> HttpCtrlApp::NamedArguments()
{
    return std::vector<NamedArgSpec>{
        {
            "",                                              //short name (will be generated from long name)
            "pipe",                                          //long name
            1,                                               //number of argument values
            ArgType::String,                                 //argument type
            false,                                           //parameter required or not
            "Pipe leaf to connect to (default qorhttpserver/jsonrpc).",
            &m_pipe                                          //binding
        }
    };
}

std::string HttpCtrlApp::GetPipe()
{
    return m_pipe.empty() ? std::string("qorhttpserver/jsonrpc") : m_pipe;
}
