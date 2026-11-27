// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/tokendefs.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_TOKENDEFS
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_TOKENDEFS

#include <map>
#include <cstdint>
#include "src/components/data/parser/tokens.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //Offset well past httpRequestToken's values so both token sets can
    //appear in the same parse (the response parser reuses field_line).
    enum class httpResponseToken : uint64_t
    {
        fobst = static_cast<uint64_t>(qor::data::parser::eToken::Max) + 100ull,
        version,
        status_code,
        reason_phrase,
        status_line,
        body,
        response,
    };

    inline const std::map<const httpResponseToken, const std::string> httpResponseTokenNames = {{
        {httpResponseToken::fobst, "fobst"},
        {httpResponseToken::version, "version"},
        {httpResponseToken::status_code, "status_code"},
        {httpResponseToken::reason_phrase, "reason_phrase"},
        {httpResponseToken::status_line, "status_line"},
        {httpResponseToken::body, "body"},
        {httpResponseToken::response, "response"},
    }};

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_TOKENDEFS
