// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/protocol.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_PROTOCOL
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_PROTOCOL

#include <string>
#include <vector>

#include "src/framework/data/pipeline/protocol.h"
#include "server/httpservicefilter.h"
#include "server/handler/handlerregistry.h"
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
        qor_pp_module_interface(QOR_HTTP) void SetRequestBufferSize(size_t itemCount);

        //Construction-time registration: complete before the first accept so
        //the shared registry stays read-only on the hot path.
        qor_pp_module_interface(QOR_HTTP) void AddHandler(const std::string& path, const std::vector<std::string>& verbs, ref_of<IHTTPHandler>::type handler);
        qor_pp_module_interface(QOR_HTTP) void SetFallbackHandler(ref_of<IHTTPHandler>::type handler);

        qor_pp_module_interface(QOR_HTTP) static std::string GetReasonPhrase(unsigned int statusCode);

    private:

        HttpScheme m_scheme;
        ref_of<HTTPHandlerRegistry>::type m_handlers;
        size_t m_requestBufferSize{16384};
    };
}}}}

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_PROTOCOL
