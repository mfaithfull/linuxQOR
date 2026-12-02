// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/jip/jipprotocol.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_PROTOCOL
#define QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_PROTOCOL

#include <string>

#include "src/framework/data/pipeline/protocol.h"
#include "jipmethodregistry.h"

namespace qor { namespace components { namespace protocols { namespace jip {

    class qor_pp_module_interface_gcc(QOR_JIP) JipProtocol : public qor::pipeline::Protocol
    {
    public:

        qor_pp_module_interface(QOR_JIP) JipProtocol();
        qor_pp_module_interface(QOR_JIP) virtual ~JipProtocol();
        qor_pp_module_interface(QOR_JIP) virtual io::network::sockets::eAddressFamily GetAddressFamily() const;
        qor_pp_module_interface(QOR_JIP) virtual ref_of<pipeline::InlineFilter<byte>>::type GetNewRequestFilter() const override;
        qor_pp_module_interface(QOR_JIP) virtual ref_of<pipeline::InlineFilter<byte>>::type GetNewResponseFilter() const override;
        qor_pp_module_interface(QOR_JIP) virtual size_t GetRequestBufferSize() const;
        qor_pp_module_interface(QOR_JIP) virtual void SetRequestBufferSize(size_t itemCount);

        //Construction-time registration: complete before the first accept so
        //the shared registry stays read-only on the hot path (D71).
        qor_pp_module_interface(QOR_JIP) void AddMethod(const std::string& name, ref_of<IJipHandler>::type handler);

    private:

        ref_of<JipMethodRegistry>::type m_handlers;
        size_t m_requestBufferSize{16384};
    };
}}}}

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_PROTOCOL
