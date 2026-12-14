// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/obex/obexprotocol.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXPROTOCOL
#define QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXPROTOCOL

#include "src/configuration/configuration.h"
#include "src/framework/data/pipeline/protocol.h"
#include "obexhandler.h"

namespace qor { namespace components { namespace protocols { namespace obex {

    //OBEX protocol factory. OBEX is a connection-oriented, length-prefixed
    //protocol carried over a byte-stream transport, so the framing type is
    //stream and the declared address family is Bluetooth RFCOMM. The factory is
    //stateless: one instance is shared by all sessions and each session gets
    //its own ObExServiceFilter. Handler registration completes before the
    //first accept, so the handler is read-only on the hot path.
    //
    //The declared address family is informational until the AF_BTH socket layer
    //exists; the module never touches sockets and is testable by driving the
    //filter directly. Responses are generated inside the service filter, so no
    //separate response filter is produced for the first cut.

    class qor_pp_module_interface_gcc(QOR_OBEX) ObExProtocol : public qor::pipeline::Protocol
    {
    public:

        qor_pp_module_interface(QOR_OBEX) ObExProtocol();
        qor_pp_module_interface(QOR_OBEX) virtual ~ObExProtocol();
        qor_pp_module_interface(QOR_OBEX) virtual qor::io::network::sockets::eAddressFamily GetAddressFamily() const;
        qor_pp_module_interface(QOR_OBEX) virtual qor::io::network::sockets::eType FramingType() const;
        qor_pp_module_interface(QOR_OBEX) virtual qor::io::network::sockets::eProtocol ProtocolType() const;
        qor_pp_module_interface(QOR_OBEX) virtual qor::ref_of<qor::pipeline::InlineFilter<qor::byte>>::type GetNewRequestFilter() const override;
        qor_pp_module_interface(QOR_OBEX) virtual size_t GetRequestBufferSize() const;
        qor_pp_module_interface(QOR_OBEX) virtual void SetRequestBufferSize(size_t itemCount);

        //Construction-time registration of the single server handler. Complete
        //before the first accept so the handler is read-only on the hot path.
        qor_pp_module_interface(QOR_OBEX) void AddHandler(qor::ref_of<IOBexHandler>::type handler);

    private:

        qor::ref_of<IOBexHandler>::type m_handler;
        size_t m_requestBufferSize{16384};
    };

}}}}//qor::components::protocols::obex

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXPROTOCOL