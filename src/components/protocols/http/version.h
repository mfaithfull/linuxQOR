// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/version.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_VERSION
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_VERSION

namespace qor { namespace components { namespace protocols { namespace http {

    struct HTTPVersion
    {
        unsigned int major = 1;
        unsigned int minor = 1;
    };
    
}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_VERSION

