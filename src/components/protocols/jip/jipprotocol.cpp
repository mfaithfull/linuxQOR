// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/jip/jipprotocol.md

#include "src/configuration/configuration.h"
#include "jipprotocol.h"
#include "jipservicefilter.h"
#include "jipresponsefilter.h"

namespace qor { namespace components { namespace protocols { namespace jip {

    JipProtocol::JipProtocol() : qor::pipeline::Protocol(), m_handlers(new_ref<JipMethodRegistry>()){ }

    JipProtocol::~JipProtocol() = default;

    io::network::sockets::eAddressFamily JipProtocol::GetAddressFamily() const
    {
        return io::network::sockets::eAddressFamily::AF_INet;
    }

    size_t JipProtocol::GetRequestBufferSize() const
    {
        return m_requestBufferSize;
    }

    void JipProtocol::SetRequestBufferSize(size_t itemCount)
    {
        m_requestBufferSize = itemCount;
    }

    void JipProtocol::AddMethod(const std::string& name, ref_of<IJipHandler>::type handler)
    {
        m_handlers->AddMethod(name, handler);
    }

    ref_of<pipeline::InlineFilter<byte>>::type JipProtocol::GetNewRequestFilter() const
    {
        return new_ref<JipServiceFilter>(GetRequestBufferSize(), m_handlers);
    }

    ref_of<pipeline::InlineFilter<byte>>::type JipProtocol::GetNewResponseFilter() const
    {
        return new_ref<JipResponseFilter>();
    }

}}}}//qor::components::protocols::jip