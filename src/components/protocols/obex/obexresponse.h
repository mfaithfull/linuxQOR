// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/obex/obexresponse.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXRESPONSE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXRESPONSE

#include <vector>

#include "src/configuration/configuration.h"
#include "obexheaders.h"

namespace qor { namespace components { namespace protocols { namespace obex {

    //An OBEX response that the handler fills. responseCode is the HTTP status
    //in the low 7 bits; the filter sets the Final bit when the packet is
    //emitted. headers describe the object and body is the inline object
    //payload. Plain value type; no dependency on the JSON model.

    struct ObExResponse
    {
        unsigned char responseCode{0xA0};
        std::vector<ObExHeader> headers;
        std::vector<byte> body;
    };

}}}}//qor::components::protocols::obex

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_OBEX_OBEXRESPONSE