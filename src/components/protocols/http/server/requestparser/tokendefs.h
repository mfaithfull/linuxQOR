// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/server/requestparser/tokendefs.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_REQUESTPARSER_TOKENDEFS
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_REQUESTPARSER_TOKENDEFS

#include <map>
#include <cstdint>
#include "src/components/data/parser/tokens.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/debug.h"

namespace qor { namespace components { namespace protocols { namespace http {

    enum class httpRequestToken : uint64_t
    {
        requestChar = static_cast<uint64_t>(qor::data::parser::eToken::Max) + 1ull,
        tchar,
        unreserved,
        pct_encoded,
        sub_delims,
        pchar,
        token,
        query,
        segment_nz,
        method,
        scheme,
        uri_absolute_path,
        uri_origin_form,
        segment,
        path_abempty,
        path_rootless,
        dec_octet,
        IPv4address,
        reg_name,
        IP_literal,
        host,
        port,
        userinfo,
        authority,
        heir_part,
        uri_absolute_form,
        uri_authority_form,
        uri_asterisk_form,
        target,
        protocol,
        protocol_name,
        protocol_version,
        request_line,
        field_vchar,
        field_name,
        field_content,
        field_value,
        field_line,
        request,
        body,
    };

    static const std::map<const httpRequestToken, const std::string> httpRequestTokenNames = {{
        {httpRequestToken::requestChar, "requestChar"},
        {httpRequestToken::tchar, "tchar"},
        {httpRequestToken::unreserved, "unreserved"},
        {httpRequestToken::pct_encoded, "pct_encoded"},
        {httpRequestToken::sub_delims, "sub_delims"},
        {httpRequestToken::pchar, "pchar"},
        {httpRequestToken::token, "token"},
        {httpRequestToken::query, "query"},
        {httpRequestToken::segment_nz, "segment_nz"},
        {httpRequestToken::method, "method"},
        {httpRequestToken::scheme, "scheme"},
        {httpRequestToken::uri_absolute_path, "uri_absolute_path"},
        {httpRequestToken::uri_origin_form, "uri_origin_form"},
        {httpRequestToken::segment, "segment"},
        {httpRequestToken::path_abempty, "path_abempty"},
        {httpRequestToken::path_rootless, "path_rootless"},
        {httpRequestToken::dec_octet, "dec_octet"},
        {httpRequestToken::IPv4address, "IPv4address"},
        {httpRequestToken::reg_name, "reg_name"},
        {httpRequestToken::IP_literal, "IP_literal"},
        {httpRequestToken::host, "host"},
        {httpRequestToken::port, "port"},
        {httpRequestToken::userinfo, "userinfo"},
        {httpRequestToken::authority, "authority"},
        {httpRequestToken::heir_part, "heir_part"},
        {httpRequestToken::uri_absolute_form, "uri_absolute_form"},
        {httpRequestToken::uri_authority_form, "uri_authority_form"},
        {httpRequestToken::uri_asterisk_form, "uri_asterisk_form"},
        {httpRequestToken::target, "target"},
        {httpRequestToken::protocol, "protocol"},
        {httpRequestToken::protocol_name, "protocol_name"},
        {httpRequestToken::protocol_version, "protocol_version"},
        {httpRequestToken::request_line, "request_line"},
        {httpRequestToken::field_vchar, "field_vchar"},
        {httpRequestToken::field_name, "field_name"},
        {httpRequestToken::field_content, "field_content"},
        {httpRequestToken::field_value, "field_value"},
        {httpRequestToken::field_line, "field_line"},
        {httpRequestToken::request, "request"},
        {httpRequestToken::body, "body"},
    }};

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_REQUESTPARSER_TOKENDEFS
