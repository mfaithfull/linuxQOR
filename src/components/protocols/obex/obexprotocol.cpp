// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/obex/obexprotocol.md

#include "src/configuration/configuration.h"
#include "obexprotocol.h"
#include "obexservicefilter.h"

namespace qor { namespace components { namespace protocols { namespace obex {

    ObExProtocol::ObExProtocol() : qor::pipeline::Protocol() { }

    ObExProtocol::~ObExProtocol() = default;

    qor::io::network::sockets::eAddressFamily ObExProtocol::GetAddressFamily() const
    {
        return qor::io::network::sockets::eAddressFamily::AF_Bth;
    }

    qor::io::network::sockets::eType ObExProtocol::FramingType() const
    {
        return qor::io::network::sockets::eType::Sock_Stream;
    }

    qor::io::network::sockets::eProtocol ObExProtocol::ProtocolType() const
    {
        return qor::io::network::sockets::eProtocol::BTHProto_RFCOMM;
    }

    size_t ObExProtocol::GetRequestBufferSize() const
    {
        return m_requestBufferSize;
    }

    void ObExProtocol::SetRequestBufferSize(size_t itemCount)
    {
        m_requestBufferSize = itemCount;
    }

    void ObExProtocol::AddHandler(qor::ref_of<IOBexHandler>::type handler)
    {
        m_handler = handler;
    }

    qor::ref_of<qor::pipeline::InlineFilter<qor::byte>>::type ObExProtocol::GetNewRequestFilter() const
    {
        return new_ref<ObExServiceFilter>(GetRequestBufferSize(), m_handler);
    }

}}}}//qor::components::protocols::obex