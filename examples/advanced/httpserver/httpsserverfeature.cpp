// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "httpsserverfeature.h"

#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/qor/flyers/log/defaultloghandler.h"
#include "src/components/protocols/http/protocol.h"
#include "src/components/httphandlers/staticcontent.h"
#include "httpredirect.h"

using namespace qor;
using namespace qor::io::network::components;
using namespace qor::components::protocols::http;

void HTTPSServer::SetPort(unsigned port)
{
    m_port = port;
}

void HTTPSServer::SetWebroot(const std::string& webroot)
{
    m_webroot = webroot;
}

void HTTPSServer::SetTlsConfig(const qor::io::network::TlsConfig& tlsConfig)
{
    m_tlsConfig = tlsConfig;
}

void HTTPSServer::Setup()
{
    //Construction-time registration on the protocol, before the server takes
    //it: the component's StaticContentHandler serves the example webroot from
    //"/", and the example-local RedirectHandler answers "/redirect".
    auto protocol = new_ref<HTTPProtocol>(HttpScheme::Https);
    protocol->AddHandler("/", {"GET"}, new_ref<qor::components::httphandlers::StaticContentHandler>("/", m_webroot));
    protocol->AddHandler("/redirect", {"GET"}, new_ref<RedirectHandler>(HttpScheme::Https));

    m_server = new_ref<NetworkServer>(m_port, protocol, m_tlsConfig);

    Start();
}

void HTTPSServer::Start()
{
    //The server workflow drives its own thread, with its own flyer handlers
    //like a pool client thread.
    m_thread = std::jthread([this]
    {
        qor_pp_fcontext;
        DefaultErrorHandler errorHandler;
        DefaultLogHandler logHandler(qor::log::Level::Debug);
        logHandler.WriteToStandardOutput();
        m_server->Run();
    });
}

void HTTPSServer::Stop()
{
    if(m_server.IsNotNull())
    {
        m_server->Stop();
    }
    if(m_thread.joinable())
    {
        m_thread.join();
    }
}

void HTTPSServer::Shutdown()
{
    Stop();
}
