// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_EXAMPLES_JSONRPCSERVER_HANDLERS
#define QOR_PP_H_EXAMPLES_JSONRPCSERVER_HANDLERS

#include "src/components/protocols/jip/jiphandler.h"

//Example method handlers. Two small handlers share this TU pair (D69 allows
//it for example code): echo returns its params verbatim, add sums numeric
//params.

class EchoHandler : public qor::components::protocols::jip::IJipHandler
{
public:

    virtual void Handle(qor::ref_of<qor::components::protocols::jip::JipRequest>::type Request,
                        qor::ref_of<qor::components::protocols::jip::JipResponse>::type Response) override;
};

class AddHandler : public qor::components::protocols::jip::IJipHandler
{
public:

    virtual void Handle(qor::ref_of<qor::components::protocols::jip::JipRequest>::type Request,
                        qor::ref_of<qor::components::protocols::jip::JipResponse>::type Response) override;
};

#endif//QOR_PP_H_EXAMPLES_JSONRPCSERVER_HANDLERS
