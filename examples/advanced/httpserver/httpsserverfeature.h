// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_EXAMPLES_HTTPSERVER_HTTPSSERVERFEATURE
#define QOR_PP_H_EXAMPLES_HTTPSERVER_HTTPSSERVERFEATURE

#include <string>
#include <thread>

#include "src/framework/app/role/ifeature.h"
#include "src/qor/memory/reference/reference.h"
#include "src/components/io/network/server/netserver.h"
#include "src/framework/io/network/tlsconfig.h"

//Role Feature owning the TLS HTTPS NetworkServer: Setup builds the protocol
//and starts a thread running the server workflow, Shutdown stops the server
//and joins that thread.

class HTTPSServer : public qor::app::IFeature
{
public:

    virtual void Setup() override;
    virtual void Shutdown() override;

    void SetPort(unsigned port);
    void SetWebroot(const std::string& webroot);
    void SetTlsConfig(const qor::io::network::TlsConfig& tlsConfig);
    void Start();
    void Stop();

private:

    unsigned m_port{5443};
    std::string m_webroot;
    qor::io::network::TlsConfig m_tlsConfig;
    qor::ref_of<qor::io::network::components::NetworkServer>::type m_server;
    std::jthread m_thread;
};

//Provide a unique identifier for the feature. This is used as the key in the Role's feature container.
constexpr qor::GUID HTTPSServerFeatureGUID = { 0x424feaf4, 0xf543, 0x4feb, {0x99, 0xe6, 0x7e, 0x99, 0x0f, 0x7d, 0x04, 0x28}};
namespace qor { qor_pp_declare_guid_of(HTTPSServer, HTTPSServerFeatureGUID); }//qor

#endif//QOR_PP_H_EXAMPLES_HTTPSERVER_HTTPSSERVERFEATURE
