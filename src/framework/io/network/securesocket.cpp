// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/network/securesocket.md

#include "src/configuration/configuration.h"
#include "securesocket.h"
#include "src/framework/parallel/task/syncwait.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/informative.h"
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <openssl/x509.h>
#include <cstring>
#include <vector>

namespace qor{ namespace io { namespace network{

    struct SecureSocket::Impl
    {
        SSL_CTX* m_ctx = nullptr;
        SSL* m_ssl = nullptr;
        //Memory-BIO pair for the async path: m_netIn carries inbound
        //ciphertext into the SSL, m_netOut carries outbound ciphertext out.
        BIO* m_netIn = nullptr;
        BIO* m_netOut = nullptr;
        bool m_bioSet = false;
        bool m_memoryBIO = false;
    };

    static bool IsPemText(const std::string& value)
    {
        return value.find("-----BEGIN") != std::string::npos;
    }

    static int PassphraseCallback(char* buf, int size, int /*rw*/, void* udata)
    {
        const std::string* pw = static_cast<const std::string*>(udata);
        if (!pw || pw->empty())
        {
            return 0;
        }
        int n = static_cast<int>(pw->size());
        if (n > size - 1)
        {
            n = size - 1;
        }
        std::memcpy(buf, pw->data(), n);
        return n + 1;
    }

    static bool LoadCertificate(SSL_CTX* ctx, const std::string& value)
    {
        if (value.empty())
        {
            return false;
        }
        if (!IsPemText(value))
        {
            return SSL_CTX_use_certificate_chain_file(ctx, value.c_str()) == 1;
        }
        BIO* bio = BIO_new_mem_buf(value.data(), static_cast<int>(value.size()));
        if (!bio)
        {
            return false;
        }
        X509* cert = PEM_read_bio_X509(bio, nullptr, nullptr, nullptr);
        bool ok = cert && SSL_CTX_use_certificate(ctx, cert) == 1;
        X509_free(cert);
        while (ok)
        {
            X509* extra = PEM_read_bio_X509(bio, nullptr, nullptr, nullptr);
            if (!extra)
            {
                break;
            }
            //add_extra_chain_cert takes ownership of the certificate.
            if (SSL_CTX_add_extra_chain_cert(ctx, extra) != 1)
            {
                X509_free(extra);
                ok = false;
            }
        }
        BIO_free(bio);
        return ok;
    }

    static bool LoadPrivateKey(SSL_CTX* ctx, const std::string& value)
    {
        if (value.empty())
        {
            return false;
        }
        if (!IsPemText(value))
        {
            return SSL_CTX_use_PrivateKey_file(ctx, value.c_str(), SSL_FILETYPE_PEM) == 1;
        }
        BIO* bio = BIO_new_mem_buf(value.data(), static_cast<int>(value.size()));
        if (!bio)
        {
            return false;
        }
        EVP_PKEY* key = PEM_read_bio_PrivateKey(bio, nullptr, nullptr, nullptr);
        bool ok = key && SSL_CTX_use_PrivateKey(ctx, key) == 1;
        EVP_PKEY_free(key);
        BIO_free(bio);
        return ok;
    }

    //Length-prefixed wire encoding for ALPN protocol lists.
    static std::vector<unsigned char> AlpnWire(const std::vector<std::string>& protos)
    {
        std::vector<unsigned char> wire;
        for (const std::string& proto : protos)
        {
            wire.push_back(static_cast<unsigned char>(proto.size()));
            for (char c : proto)
            {
                wire.push_back(static_cast<unsigned char>(c));
            }
        }
        return wire;
    }

    //Server-side ALPN selection: the first of our advertised protocols that
    //the client also offers wins. The callback must point *out into the client
    //protocol list, which OpenSSL keeps valid for the duration of selection.
    static int AlpnSelectCallback(SSL* /*ssl*/, const unsigned char** out, unsigned char* outlen,
                                  const unsigned char* in, unsigned int inlen, void* arg)
    {
        const TlsConfig* config = static_cast<const TlsConfig*>(arg);
        unsigned int i = 0;
        while (i < inlen)
        {
            unsigned char len = in[i];
            if (len == 0 || i + 1 + len > inlen)
            {
                return SSL_TLSEXT_ERR_NOACK;
            }
            for (const std::string& proto : config->m_alpnProtocols)
            {
                if (proto.size() == len && std::memcmp(in + i + 1, proto.data(), len) == 0)
                {
                    *out = in + i + 1;
                    *outlen = len;
                    return SSL_TLSEXT_ERR_OK;
                }
            }
            i += 1 + len;
        }
        return SSL_TLSEXT_ERR_NOACK;
    }

    static SSL_CTX* CreateContext(const TlsConfig& config, const Role role)
    {
        SSL_CTX* ctx = SSL_CTX_new(role == Role::Server ? TLS_server_method() : TLS_client_method());
        if (!ctx)
        {
            return nullptr;
        }
        SSL_CTX_set_min_proto_version(ctx, config.m_minVersion == TlsVersion::TLS_1_3 ? TLS1_3_VERSION : TLS1_2_VERSION);

        if (role == Role::Server)
        {
            if (!config.m_privateKeyPassphrase.empty())
            {
                SSL_CTX_set_default_passwd_cb_userdata(ctx, const_cast<void*>(static_cast<const void*>(&config.m_privateKeyPassphrase)));
                SSL_CTX_set_default_passwd_cb(ctx, PassphraseCallback);
            }
            if (!LoadCertificate(ctx, config.m_certificateChain) || !LoadPrivateKey(ctx, config.m_privateKey))
            {
                serious("SecureSocket: failed to load server certificate or private key.");
                SSL_CTX_free(ctx);
                return nullptr;
            }
        }
        else
        {
            if (config.m_verifyMode == VerifyMode::Peer)
            {
                SSL_CTX_set_verify(ctx, SSL_VERIFY_PEER, nullptr);
                SSL_CTX_set_default_verify_paths(ctx);
            }
            else
            {
                SSL_CTX_set_verify(ctx, SSL_VERIFY_NONE, nullptr);
            }
        }
        return ctx;
    }

    SecureSocket::SecureSocket()
        : m_impl(std::make_shared<Impl>()), m_netBuf(16384)
    {
    }

    SecureSocket::SecureSocket(const ref_of<Socket>::type& innerSocket, const TlsConfig& config, const Role role)
        : m_impl(std::make_shared<Impl>()), m_innerSocket(innerSocket), m_config(config), m_role(role), m_netBuf(16384)
    {
        m_impl->m_ctx = CreateContext(config, role);
        if (m_impl->m_ctx && role == Role::Server && !m_config.m_alpnProtocols.empty())
        {
            //The CTX is per-SecureSocket, so its callback can point at
            //this socket's config, which outlives the CTX.
            SSL_CTX_set_alpn_select_cb(m_impl->m_ctx, AlpnSelectCallback, const_cast<TlsConfig*>(&m_config));
        }
        if (m_impl->m_ctx)
        {
            m_impl->m_ssl = SSL_new(m_impl->m_ctx);
        }
        if (!m_impl->m_ssl)
        {
            serious("SecureSocket: failed to create TLS instance.");
            return;
        }
        if (m_role == Role::Server)
        {
            SSL_set_accept_state(m_impl->m_ssl);
        }
        else
        {
            SSL_set_connect_state(m_impl->m_ssl);
            if (!m_config.m_alpnProtocols.empty())
            {
                std::vector<unsigned char> wire = AlpnWire(m_config.m_alpnProtocols);
                SSL_set_alpn_protos(m_impl->m_ssl, wire.data(), static_cast<unsigned int>(wire.size()));
            }
        }
    }

    SecureSocket::~SecureSocket()
    {
        if (!m_impl)
        {
            return;
        }
        if (m_handshaked && !m_tlsFailed)
        {
            SendCloseNotify();
        }
        //SSL_free releases the BIO currently attached to the SSL.
        if (m_impl->m_ssl)
        {
            SSL_free(m_impl->m_ssl);
        }
        if (m_impl->m_ctx)
        {
            SSL_CTX_free(m_impl->m_ctx);
        }
    }

    //Attach a socket BIO over the inner socket's descriptor. The BIO is
    //NOCLOSE so replacing it (or SSL_free) never closes the inner socket.
    void SecureSocket::UseSocketBIO()
    {
        if (m_impl->m_bioSet && !m_impl->m_memoryBIO)
        {
            return;
        }
        if (m_impl->m_memoryBIO)
        {
            //Drain outbound ciphertext before the memory BIOs are released.
            PumpTransportOut();
        }
        BIO* sbio = BIO_new_socket(static_cast<int>(m_innerSocket->ID()), BIO_NOCLOSE);
        //SSL_set_bio releases the previously attached BIOs.
        SSL_set_bio(m_impl->m_ssl, sbio, sbio);
        m_impl->m_netIn = nullptr;
        m_impl->m_netOut = nullptr;
        m_impl->m_bioSet = true;
        m_impl->m_memoryBIO = false;
    }

    //Attach a memory-BIO pair: ciphertext written to m_netIn is what the SSL
    //reads from the wire, and ciphertext the SSL writes lands in m_netOut for
    //us to forward through the inner socket.
    void SecureSocket::UseMemoryBIO()
    {
        if (m_impl->m_memoryBIO)
        {
            return;
        }
        BIO* rbio = BIO_new(BIO_s_mem());
        BIO* wbio = BIO_new(BIO_s_mem());
        if (!rbio || !wbio)
        {
            BIO_free(rbio);
            BIO_free(wbio);
            serious("SecureSocket: failed to create memory BIO pair.");
            return;
        }
        SSL_set_bio(m_impl->m_ssl, rbio, wbio);
        m_impl->m_netIn = rbio;
        m_impl->m_netOut = wbio;
        m_impl->m_bioSet = true;
        m_impl->m_memoryBIO = true;
    }

    //Blocking pump: pull ciphertext off the inner socket into the read BIO.
    bool SecureSocket::PumpTransportIn()
    {
        int n = m_innerSocket->Receive(m_netBuf.data(), static_cast<int>(m_netBuf.size()), 0);
        if (n <= 0)
        {
            return false;
        }
        return BIO_write(m_impl->m_netIn, m_netBuf.data(), n) > 0;
    }

    //Blocking pump: forward any ciphertext the SSL produced to the inner socket.
    bool SecureSocket::PumpTransportOut()
    {
        while (BIO_pending(m_impl->m_netOut) > 0)
        {
            int got = BIO_read(m_impl->m_netOut, m_netBuf.data(), static_cast<int>(m_netBuf.size()));
            if (got <= 0)
            {
                return false;
            }
            int sent = m_innerSocket->Send(m_netBuf.data(), got);
            if (sent <= 0)
            {
                return false;
            }
        }
        return true;
    }

    //Async pump: forward all pending ciphertext, looping over partial sends.
    task<bool> SecureSocket::FlushCiphertext(const async::Interface& ioContext)
    {
        while (BIO_pending(m_impl->m_netOut) > 0)
        {
            int got = BIO_read(m_impl->m_netOut, m_netBuf.data(), static_cast<int>(m_netBuf.size()));
            if (got <= 0)
            {
                co_return false;
            }
            int offset = 0;
            while (offset < got)
            {
                int sent = co_await m_innerSocket->AsyncSend(ioContext, m_netBuf.data() + offset, got - offset);
                if (sent <= 0)
                {
                    co_return false;
                }
                offset += sent;
            }
        }
        co_return true;
    }

    void SecureSocket::SendCloseNotify()
    {
        if (!m_impl->m_ssl || !m_handshaked)
        {
            return;
        }
        SSL_shutdown(m_impl->m_ssl);
        if (m_impl->m_memoryBIO)
        {
            PumpTransportOut();
        }
    }

    task<bool> SecureSocket::SendCloseNotifyAsync(const async::Interface& ioContext)
    {
        if (!m_impl->m_ssl || !m_handshaked)
        {
            co_return true;
        }
        SSL_shutdown(m_impl->m_ssl);
        if (m_impl->m_memoryBIO)
        {
            co_return co_await FlushCiphertext(ioContext);
        }
        co_return true;
    }

    void SecureSocket::RecordTlsError(int tlsError)
    {
        m_tlsFailed = true;
        m_lastTlsError = TLS_ERROR_BASE | tlsError;
        char detail[256] = {0};
        unsigned long queued = ERR_get_error();
        if (queued)
        {
            ERR_error_string_n(queued, detail, sizeof(detail));
        }
        log::inform("SecureSocket TLS error {0}: {1}", tlsError, detail);
    }

    void SecureSocket::RecordAlpn()
    {
        const unsigned char* proto = nullptr;
        unsigned int len = 0;
        SSL_get0_alpn_selected(m_impl->m_ssl, &proto, &len);
        if (proto && len)
        {
            m_negotiatedProtocol.assign(reinterpret_cast<const char*>(proto), len);
        }
    }

    int32_t SecureSocket::Handshake()
    {
        if (m_handshaked)
        {
            return 0;
        }
        if (m_tlsFailed || !m_impl->m_ssl)
        {
            return m_tlsFailed ? m_lastTlsError : -1;
        }
        UseSocketBIO();
        for (;;)
        {
            int result = SSL_do_handshake(m_impl->m_ssl);
            if (result == 1)
            {
                m_handshaked = true;
                RecordAlpn();
                return 0;
            }
            int tlsError = SSL_get_error(m_impl->m_ssl, result);
            if (tlsError == SSL_ERROR_WANT_READ || tlsError == SSL_ERROR_WANT_WRITE)
            {
                continue;
            }
            RecordTlsError(tlsError);
            return m_lastTlsError;
        }
    }

    task<int32_t> SecureSocket::HandshakeAsync(const async::Interface& ioContext)
    {
        if (m_handshaked)
        {
            co_return 0;
        }
        if (m_tlsFailed || !m_impl->m_ssl)
        {
            co_return m_tlsFailed ? m_lastTlsError : -1;
        }
        UseMemoryBIO();
        for (;;)
        {
            int result = SSL_do_handshake(m_impl->m_ssl);
            if (result == 1)
            {
                m_handshaked = true;
                RecordAlpn();
                co_return 0;
            }
            int tlsError = SSL_get_error(m_impl->m_ssl, result);
            if (tlsError == SSL_ERROR_WANT_READ)
            {
                //A WANT_READ can arrive with ciphertext still queued in the
                //write BIO (TLS 1.3 sends its flight before needing input),
                //so flush before blocking on the transport or the peer stalls.
                if (BIO_pending(m_impl->m_netOut) > 0 && !co_await FlushCiphertext(ioContext))
                {
                    RecordTlsError(SSL_ERROR_SYSCALL);
                    co_return m_lastTlsError;
                }
                int n = co_await m_innerSocket->AsyncReceive(ioContext, m_netBuf.data(), static_cast<int>(m_netBuf.size()));
                if (n <= 0)
                {
                    RecordTlsError(SSL_ERROR_SYSCALL);
                    co_return m_lastTlsError;
                }
                BIO_write(m_impl->m_netIn, m_netBuf.data(), n);
            }
            else if (tlsError == SSL_ERROR_WANT_WRITE)
            {
                if (!co_await FlushCiphertext(ioContext))
                {
                    RecordTlsError(SSL_ERROR_SYSCALL);
                    co_return m_lastTlsError;
                }
            }
            else
            {
                RecordTlsError(tlsError);
                co_return m_lastTlsError;
            }
        }
    }

    bool SecureSocket::IsHandshaked() const
    {
        return m_handshaked;
    }

    std::string SecureSocket::GetNegotiatedProtocol() const
    {
        return m_negotiatedProtocol;
    }

    int32_t SecureSocket::Receive(char* buf, int32_t len, int32_t /*flags*/)
    {
        if (!m_handshaked)
        {
            int32_t hs = Handshake();
            if (hs != 0)
            {
                return hs;
            }
        }
        if (m_tlsFailed)
        {
            return m_lastTlsError;
        }
        UseSocketBIO();
        for (;;)
        {
            int result = SSL_read(m_impl->m_ssl, buf, len);
            if (result > 0)
            {
                return result;
            }
            int tlsError = SSL_get_error(m_impl->m_ssl, result);
            if (tlsError == SSL_ERROR_ZERO_RETURN)
            {
                return 0;
            }
            if (tlsError == SSL_ERROR_WANT_READ || tlsError == SSL_ERROR_WANT_WRITE)
            {
                continue;
            }
            RecordTlsError(tlsError);
            return m_lastTlsError;
        }
    }

    int32_t SecureSocket::Send(const char* Buffer, int32_t iLen)
    {
        if (!m_handshaked)
        {
            int32_t hs = Handshake();
            if (hs != 0)
            {
                return hs;
            }
        }
        if (m_tlsFailed)
        {
            return m_lastTlsError;
        }
        UseSocketBIO();
        for (;;)
        {
            int result = SSL_write(m_impl->m_ssl, Buffer, iLen);
            if (result > 0)
            {
                return result;
            }
            int tlsError = SSL_get_error(m_impl->m_ssl, result);
            if (tlsError == SSL_ERROR_WANT_READ || tlsError == SSL_ERROR_WANT_WRITE)
            {
                continue;
            }
            RecordTlsError(tlsError);
            return m_lastTlsError;
        }
    }

    task<int32_t> SecureSocket::AsyncReceive(const async::Interface& ioContext, char* pBuffer, int32_t iLen)
    {
        if (!m_handshaked)
        {
            int32_t hs = co_await HandshakeAsync(ioContext);
            if (hs != 0)
            {
                co_return hs;
            }
        }
        if (m_tlsFailed)
        {
            co_return m_lastTlsError;
        }
        UseMemoryBIO();
        for (;;)
        {
            int result = SSL_read(m_impl->m_ssl, pBuffer, iLen);
            if (result > 0)
            {
                co_return result;
            }
            int tlsError = SSL_get_error(m_impl->m_ssl, result);
            if (tlsError == SSL_ERROR_ZERO_RETURN)
            {
                co_return 0;
            }
            if (tlsError == SSL_ERROR_WANT_READ)
            {
                if (BIO_pending(m_impl->m_netOut) > 0 && !co_await FlushCiphertext(ioContext))
                {
                    RecordTlsError(SSL_ERROR_SYSCALL);
                    co_return m_lastTlsError;
                }
                int n = co_await m_innerSocket->AsyncReceive(ioContext, m_netBuf.data(), static_cast<int>(m_netBuf.size()));
                if (n <= 0)
                {
                    RecordTlsError(SSL_ERROR_SYSCALL);
                    co_return m_lastTlsError;
                }
                BIO_write(m_impl->m_netIn, m_netBuf.data(), n);
            }
            else if (tlsError == SSL_ERROR_WANT_WRITE)
            {
                if (!co_await FlushCiphertext(ioContext))
                {
                    RecordTlsError(SSL_ERROR_SYSCALL);
                    co_return m_lastTlsError;
                }
            }
            else
            {
                RecordTlsError(tlsError);
                co_return m_lastTlsError;
            }
        }
    }

    task<int32_t> SecureSocket::AsyncSend(const async::Interface& ioContext, const char* Buffer, int32_t iLen)
    {
        if (!m_handshaked)
        {
            int32_t hs = co_await HandshakeAsync(ioContext);
            if (hs != 0)
            {
                co_return hs;
            }
        }
        if (m_tlsFailed)
        {
            co_return m_lastTlsError;
        }
        UseMemoryBIO();
        for (;;)
        {
            int result = SSL_write(m_impl->m_ssl, Buffer, iLen);
            if (result > 0)
            {
                if (!co_await FlushCiphertext(ioContext))
                {
                    RecordTlsError(SSL_ERROR_SYSCALL);
                    co_return m_lastTlsError;
                }
                co_return result;
            }
            int tlsError = SSL_get_error(m_impl->m_ssl, result);
            if (tlsError == SSL_ERROR_WANT_WRITE)
            {
                if (!co_await FlushCiphertext(ioContext))
                {
                    RecordTlsError(SSL_ERROR_SYSCALL);
                    co_return m_lastTlsError;
                }
            }
            else if (tlsError == SSL_ERROR_WANT_READ)
            {
                int n = co_await m_innerSocket->AsyncReceive(ioContext, m_netBuf.data(), static_cast<int>(m_netBuf.size()));
                if (n <= 0)
                {
                    RecordTlsError(SSL_ERROR_SYSCALL);
                    co_return m_lastTlsError;
                }
                BIO_write(m_impl->m_netIn, m_netBuf.data(), n);
            }
            else
            {
                RecordTlsError(tlsError);
                co_return m_lastTlsError;
            }
        }
    }

    int32_t SecureSocket::Shutdown(sockets::eShutdown how)
    {
        if (m_innerSocket.IsNull())
        {
            return -1;
        }
        if (how & sockets::eShutdown::ShutdownWrite)
        {
            SendCloseNotify();
        }
        return m_innerSocket->Shutdown(how);
    }

    task<int32_t> SecureSocket::AsyncShutdown(const async::Interface& ioContext, sockets::eShutdown how)
    {
        if (m_innerSocket.IsNull())
        {
            co_return -1;
        }
        if (how & sockets::eShutdown::ShutdownWrite)
        {
            co_await SendCloseNotifyAsync(ioContext);
        }
        co_return co_await m_innerSocket->AsyncShutdown(ioContext, how);
    }

    ref_of<Socket>::type SecureSocket::Accept(Address& Address)
    {
        if (m_innerSocket.IsNull())
        {
            ref_of<Socket>::type nullref;
            return nullref;
        }
        ref_of<Socket>::type innerSocket = m_innerSocket->Accept(Address);
        if (innerSocket.IsNull())
        {
            return innerSocket;
        }
        TlsConfig config = m_config;
        Role role = Role::Server;
        return new_ref<SecureSocket>(innerSocket, config, role).AsRef<Socket>();
    }

    ref_of<Socket>::type SecureSocket::Accept(const async::Interface& ioContext, Address& Address, CancellationToken ct)
    {
        //The inner socket's base Accept creates the client socket and enrolls
        //it with the io context; we only wrap it in the TLS layer.
        if (m_innerSocket.IsNull())
        {
            ref_of<Socket>::type nullref;
            return nullref;
        }
        ref_of<Socket>::type innerSocket = m_innerSocket->Accept(ioContext, Address, ct);
        if (innerSocket.IsNull())
        {
            return innerSocket;
        }
        TlsConfig config = m_config;
        Role role = Role::Server;
        return new_ref<SecureSocket>(innerSocket, config, role).AsRef<Socket>();
    }

    int32_t SecureSocket::Connect(const Address& Address)
    {
        return m_innerSocket.IsNull() ? -1 : m_innerSocket->Connect(Address);
    }

    int32_t SecureSocket::Bind(const Address& Address)
    {
        return m_innerSocket.IsNull() ? -1 : m_innerSocket->Bind(Address);
    }

    int32_t SecureSocket::Bind(const async::Interface& ioContext, const Address& Address)
    {
        return m_innerSocket.IsNull() ? -1 : m_innerSocket->Bind(ioContext, Address);
    }

    int32_t SecureSocket::Listen(int32_t iBacklog)
    {
        return m_innerSocket.IsNull() ? -1 : m_innerSocket->Listen(iBacklog);
    }

    int32_t SecureSocket::Listen(const async::Interface& ioContext, int32_t iBacklog)
    {
        return m_innerSocket.IsNull() ? -1 : m_innerSocket->Listen(ioContext, iBacklog);
    }

    int32_t SecureSocket::GetPeerName(Address& Address)
    {
        return m_innerSocket.IsNull() ? -1 : m_innerSocket->GetPeerName(Address);
    }

    int32_t SecureSocket::GetSockName(Address& Address)
    {
        return m_innerSocket.IsNull() ? -1 : m_innerSocket->GetSockName(Address);
    }

    int32_t SecureSocket::GetSockOpt(int32_t iLevel, int32_t iOptName, char* pOptVal, int32_t* pOptLen)
    {
        return m_innerSocket.IsNull() ? -1 : m_innerSocket->GetSockOpt(iLevel, iOptName, pOptVal, pOptLen);
    }

    int32_t SecureSocket::SetSockOpt(int32_t iLevel, int32_t iOptName, const char* pOptVal, int32_t iOptLen)
    {
        return m_innerSocket.IsNull() ? -1 : m_innerSocket->SetSockOpt(iLevel, iOptName, pOptVal, iOptLen);
    }

    std::size_t SecureSocket::ID(void)
    {
        return m_innerSocket.IsNull() ? static_cast<std::size_t>(-1) : m_innerSocket->ID();
    }

    int32_t SecureSocket::GetLastError(void)
    {
        if (m_tlsFailed)
        {
            return m_lastTlsError;
        }
        return m_innerSocket.IsNull() ? -1 : m_innerSocket->GetLastError();
    }

    bool SecureSocket::SetNonBlocking(bool nonBlocking)
    {
        return !m_innerSocket.IsNull() && m_innerSocket->SetNonBlocking(nonBlocking);
    }

    bool SecureSocket::IsAlive()
    {
        return !m_innerSocket.IsNull() && m_innerSocket->IsAlive();
    }

    bool SecureSocket::SetRecvTimeout(time_t readTimeoutSec, time_t readTimeoutuSec)
    {
        return !m_innerSocket.IsNull() && m_innerSocket->SetRecvTimeout(readTimeoutSec, readTimeoutuSec);
    }

}}}//qor::io::network
