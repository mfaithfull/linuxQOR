// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_EXAMPLES_HTTPSERVER_HANDLERS
#define QOR_PP_H_EXAMPLES_HTTPSERVER_HANDLERS

#include "src/components/protocols/jip/jiphandler.h"

//Example JSON-RPC method handlers served on the control pipe. The "stop"
//method is callable but empty for now; it will later stop the HTTP and
//HTTPS server Features cleanly.

class StopHandler : public qor::components::protocols::jip::IJipHandler
{
public:

    virtual void Handle(qor::ref_of<qor::components::protocols::jip::JipRequest>::type Request,
                        qor::ref_of<qor::components::protocols::jip::JipResponse>::type Response) override;
};

#endif//QOR_PP_H_EXAMPLES_HTTPSERVER_HANDLERS
