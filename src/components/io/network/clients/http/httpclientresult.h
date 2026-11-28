// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/io/network/clients/http/httpclientresult.md

#ifndef QOR_PP_H_COMPONENTS_NETWORK_CLIENTS_HTTP_HTTPCLIENTRESULT
#define QOR_PP_H_COMPONENTS_NETWORK_CLIENTS_HTTP_HTTPCLIENTRESULT

#include "src/qor/memory/reference/reference.h"
#include "src/components/protocols/http/response/response.h"

namespace qor { namespace io { namespace network { namespace clients {

    //Client-side failure vocabulary distinct from HTTP status codes: a
    //successful exchange always carries a response and Error::None,
    //including 4xx/5xx statuses.
    enum class Error
    {
        None,
        UnsupportedScheme,
        InvalidBaseUrl,
        ConnectionRefused,
        ConnectionClosed,
        TimedOut,
        SendFailed,
        ReceiveFailed,
        ParseFailed
    };

    struct Result
    {
        Error error{Error::None};
        qor::ref_of<qor::components::protocols::http::HTTPResponse>::type response;

        bool IsOk() const
        {
            return error == Error::None;
        }
    };

}}}}//qor::io::network::clients

#endif//QOR_PP_H_COMPONENTS_NETWORK_CLIENTS_HTTP_HTTPCLIENTRESULT
