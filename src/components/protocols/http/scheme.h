// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/scheme.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_SCHEME
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_SCHEME

namespace qor { namespace components { namespace protocols { namespace http {

    //The URI scheme this protocol instance serves. It carries no framing
    //meaning: it only lets the filter build scheme-correct Location headers
    //and label request logs for the endpoint (plain or TLS) it is attached to.
    enum class HttpScheme
    {
        Http,
        Https,
    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_SCHEME
