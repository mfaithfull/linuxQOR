// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/nodes/status_codenode.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_STATUS_CODENODE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_STATUS_CODENODE

#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/rfc5234.h"
#include "src/components/data/parser/states/oneormore.h"
#include "src/components/data/parser/nodes/char.h"
#include "../tokendefs.h"

namespace qor { namespace components { namespace protocols { namespace http {

    struct StatusCode
    {
        unsigned int m_statusCode;
    };

    class StatusCodeNode : public data::parser::NodeAdapter<StatusCode>
    {
    public:

        StatusCodeNode() : data::parser::NodeAdapter<StatusCode>(static_cast<uint64_t>(httpResponseToken::status_code))
        {
        }

        StatusCodeNode(ref_of<StatusCode>::type status_code) : data::parser::NodeAdapter<StatusCode>(status_code, static_cast<uint64_t>(httpResponseToken::status_code))
        {
        }

        virtual ~StatusCodeNode() = default;

    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_STATUS_CODENODE
