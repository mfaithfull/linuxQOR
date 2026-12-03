// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_EXAMPLES_HTTPSERVER_HTTPSERVERFEATURE
#define QOR_PP_H_EXAMPLES_HTTPSERVER_HTTPSERVERFEATURE

#include <string>
#include <thread>

#include "src/framework/app/role/ifeature.h"
#include "src/qor/memory/reference/reference.h"
#include "src/components/io/network/server/netserver.h"

//Role Feature owning the plain HTTP NetworkServer: Setup builds the protocol
//and starts a thread running the server workflow, Shutdown stops the server
//and joins that thread.

class HTTPServer : public qor::app::IFeature
{
public:

    virtual void Setup() override;
    virtual void Shutdown() override;

    void SetPort(unsigned port);
    void SetWebroot(const std::string& webroot);
    void Start();
    void Stop();

private:

    unsigned m_port{5080};
    std::string m_webroot;
    qor::ref_of<qor::io::network::components::NetworkServer>::type m_server;
    std::jthread m_thread;
};

//Provide a unique identifier for the feature. This is used as the key in the Role's feature container.
constexpr qor::GUID HTTPServerFeatureGUID = { 0x47211c16, 0x8939, 0x41c3, {0xbb, 0x33, 0x4b, 0xe4, 0x35, 0x23, 0x52, 0x9a}};
namespace qor { qor_pp_declare_guid_of(HTTPServer, HTTPServerFeatureGUID); }//qor

#endif//QOR_PP_H_EXAMPLES_HTTPSERVER_HTTPSERVERFEATURE
