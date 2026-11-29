// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/network/securesocket.md

#ifndef QOR_PP_H_FRAMEWORK_NETWORK_SECURESOCKET
#define QOR_PP_H_FRAMEWORK_NETWORK_SECURESOCKET

#include <memory>
#include <string>
#include <vector>
#include "socket.h"
#include "tlsconfig.h"

namespace qor{ namespace io { namespace network{

    //TLS failures are reported in their own code space so callers can tell a
    //TLS error apart from a socket error. Codes are TLS_ERROR_BASE | the
    //OpenSSL SSL_get_error value, so they are positive and distinguishable
    //from the negative socket error codes.
    constexpr int32_t TLS_ERROR_BASE = 0x54000000;

    inline bool IsTlsErrorCode(int32_t code)
    {
        return (code & 0xFF000000) == TLS_ERROR_BASE;
    }

    //Decorator over a platform Socket that routes plaintext I/O through TLS.
    //One portable OpenSSL implementation serves both platforms. The wrapper
    //is never enrolled with an io context: only the inner socket is, and the
    //async operations drive the inner socket's AsyncReceive/AsyncSend between
    //SSL WANT_READ/WANT_WRITE resumptions.
    class qor_pp_module_interface_gcc(QOR_SOCKETS) SecureSocket : public Socket
    {
    public:

        //Default form exists only to satisfy the type registry's no-arg
        //Construct; it carries no inner socket and no TLS instance, so every
        //operation on it fails until one is built with the full ctor.
        qor_pp_module_interface(QOR_SOCKETS) SecureSocket();
        qor_pp_module_interface(QOR_SOCKETS) SecureSocket(const ref_of<Socket>::type& innerSocket, const TlsConfig& config, const Role role);
        qor_pp_module_interface(QOR_SOCKETS) ~SecureSocket();

        qor_pp_module_interface(QOR_SOCKETS) int32_t Bind(const Address& Address) override;
        qor_pp_module_interface(QOR_SOCKETS) int32_t Bind(const async::Interface& ioContext, const Address& Address) override;
        qor_pp_module_interface(QOR_SOCKETS) int32_t Listen(int32_t iBacklog) override;
        qor_pp_module_interface(QOR_SOCKETS) int32_t Listen(const async::Interface& ioContext, int32_t iBacklog) override;
        qor_pp_module_interface(QOR_SOCKETS) ref_of<Socket>::type Accept(Address& Address) override;
        qor_pp_module_interface(QOR_SOCKETS) ref_of<Socket>::type Accept(const async::Interface& ioContext, Address& Address, CancellationToken = CancellationToken()) override;
        qor_pp_module_interface(QOR_SOCKETS) int32_t Connect(const Address& Address) override;
        qor_pp_module_interface(QOR_SOCKETS) int32_t GetPeerName(Address& Address) override;
        qor_pp_module_interface(QOR_SOCKETS) int32_t GetSockName(Address& Address) override;
        qor_pp_module_interface(QOR_SOCKETS) int32_t GetSockOpt(int32_t iLevel, int32_t iOptName, char* pOptVal, int32_t* pOptLen) override;
        qor_pp_module_interface(QOR_SOCKETS) int32_t SetSockOpt(int32_t iLevel, int32_t iOptName, const char* pOptVal, int32_t iOptLen) override;
        qor_pp_module_interface(QOR_SOCKETS) int32_t Receive(char* buf, int32_t len, int32_t flags) override;
        qor_pp_module_interface(QOR_SOCKETS) task<int32_t> AsyncReceive(const async::Interface& ioContext, char* pBuffer, int32_t iLen) override;
        qor_pp_module_interface(QOR_SOCKETS) int32_t Send(const char* Buffer, int32_t iLen) override;
        qor_pp_module_interface(QOR_SOCKETS) task<int32_t> AsyncSend(const async::Interface& ioContext, const char* Buffer, int32_t iLen) override;
        qor_pp_module_interface(QOR_SOCKETS) int32_t Shutdown(sockets::eShutdown how) override;
        qor_pp_module_interface(QOR_SOCKETS) task<int32_t> AsyncShutdown(const async::Interface& ioContext, sockets::eShutdown how) override;
        qor_pp_module_interface(QOR_SOCKETS) std::size_t ID(void) override;
        qor_pp_module_interface(QOR_SOCKETS) int32_t GetLastError(void) override;
        qor_pp_module_interface(QOR_SOCKETS) bool SetNonBlocking(bool nonBlocking) override;
        qor_pp_module_interface(QOR_SOCKETS) bool IsAlive() override;
        qor_pp_module_interface(QOR_SOCKETS) bool SetRecvTimeout(time_t readTimeoutSec, time_t readTimeoutuSec) override;

        //TLS entry points beyond the Socket override set.
        qor_pp_module_interface(QOR_SOCKETS) int32_t Handshake();
        qor_pp_module_interface(QOR_SOCKETS) task<int32_t> HandshakeAsync(const async::Interface& ioContext);
        qor_pp_module_interface(QOR_SOCKETS) bool IsHandshaked() const;
        qor_pp_module_interface(QOR_SOCKETS) std::string GetNegotiatedProtocol() const;

    private:

        //The SSL_CTX/SSL pair, hidden so no OpenSSL type crosses this header.
        //Each SecureSocket builds its own CTX from its TlsConfig copy; accepted
        //sockets are created through the type registry with the listener's config.
        struct Impl;

        //BIO mode per the transform decision: a socket BIO for the handshake
        //and sync path, a memory-BIO pair driven by the inner socket's async
        //ops for the async path. The first use picks the mode and it is fixed
        //for the life of the connection: do not mix sync and async I/O on one
        //SecureSocket.
        void UseSocketBIO();
        void UseMemoryBIO();
        bool PumpTransportIn();
        bool PumpTransportOut();
        task<bool> FlushCiphertext(const async::Interface& ioContext);
        void SendCloseNotify();
        task<bool> SendCloseNotifyAsync(const async::Interface& ioContext);
        void RecordTlsError(int tlsError);
        void RecordAlpn();

        std::shared_ptr<Impl> m_impl;
        ref_of<Socket>::type m_innerSocket;
        TlsConfig m_config;
        Role m_role;
        bool m_handshaked = false;
        bool m_tlsFailed = false;
        std::string m_negotiatedProtocol;
        int32_t m_lastTlsError = 0;
        std::vector<char> m_netBuf;
    };

}}}//io::network

namespace qor{

    qor_pp_declare_factory_of(io::network::SecureSocket, ExternalFactory);
    constexpr GUID SecureSocketGUID = {0x7be7bb85, 0x2d92, 0x489a, {0xb4, 0xe6, 0xda, 0x53, 0xa6, 0xc5, 0xaa, 0x34}};
    qor_pp_declare_guid_of(io::network::SecureSocket,SecureSocketGUID);

}//qor

#endif//QOR_PP_H_FRAMEWORK_NETWORK_SECURESOCKET
