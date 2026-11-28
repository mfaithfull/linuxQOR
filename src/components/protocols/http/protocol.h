// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/protocol.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_PROTOCOL
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_PROTOCOL

#include "src/framework/data/pipeline/protocol.h"
#include "server/httpservicefilter.h"
#include "scheme.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //Request and response pipeline protocol
    class qor_pp_module_interface_gcc(QOR_HTTP) HTTPProtocol : public qor::pipeline::Protocol
    {
    public:

        qor_pp_module_interface(QOR_HTTP) HTTPProtocol(HttpScheme scheme = HttpScheme::Http);
        qor_pp_module_interface(QOR_HTTP) virtual ~HTTPProtocol();
        qor_pp_module_interface(QOR_HTTP) HttpScheme GetScheme() const;
        qor_pp_module_interface(QOR_HTTP) virtual io::network::sockets::eAddressFamily GetAddressFamily() const override;
        qor_pp_module_interface(QOR_HTTP) virtual ref_of<qor::pipeline::InlineFilter<byte>>::type GetNewRequestFilter() const override;
        qor_pp_module_interface(QOR_HTTP) virtual ref_of<qor::pipeline::InlineFilter<byte>>::type GetNewResponseFilter() const override;
        qor_pp_module_interface(QOR_HTTP) virtual size_t GetRequestBufferSize() const;
        qor_pp_module_interface(QOR_HTTP) virtual size_t GetResponseBufferSize() const;
        qor_pp_module_interface(QOR_HTTP) static std::string GetReasonPhrase(unsigned int statusCode);

    private:

        HttpScheme m_scheme;
    };
}}}}

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_PROTOCOL
