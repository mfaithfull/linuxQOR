// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/network/tlsconfig.md

#ifndef QOR_PP_H_FRAMEWORK_NETWORK_TLSCONFIG
#define QOR_PP_H_FRAMEWORK_NETWORK_TLSCONFIG

#include <string>
#include <vector>

namespace qor{ namespace io { namespace network{

    //Which end of the TLS connection a SecureSocket drives.
    enum class Role
    {
        Server,
        Client,
    };

    //Lower bound on the protocol versions a SecureSocket will negotiate.
    enum class TlsVersion
    {
        TLS_1_2,
        TLS_1_3,
    };

    //How a client SecureSocket verifies the peer it connects to.
    enum class VerifyMode
    {
        None,       //accept any peer certificate (loopback tests, pinned peers)
        Peer,       //verify the peer certificate chain
    };

    //Copyable TLS endpoint settings, constructor-injected by whoever creates
    //the socket (the server workflow owns the server-side copy). Plain data
    //only: the OpenSSL context is built from this in securesocket.cpp, no
    //OpenSSL types cross this header. A certificate or key member holding
    //PEM text (containing "-----BEGIN") is used inline; any other value is
    //taken as the path of a PEM file.
    class TlsConfig
    {
    public:

        //Server side: the certificate chain and private key to present.
        std::string m_certificateChain;
        std::string m_privateKey;
        std::string m_privateKeyPassphrase;

        //Advertised (client) / selectable (server) ALPN protocols, in preference order.
        std::vector<std::string> m_alpnProtocols{ "http/1.1" };

        TlsVersion m_minVersion = TlsVersion::TLS_1_2;

        //Client side: whether the peer certificate chain is verified.
        VerifyMode m_verifyMode = VerifyMode::Peer;
    };

}}}//qor::io::network

#endif//QOR_PP_H_FRAMEWORK_NETWORK_TLSCONFIG
