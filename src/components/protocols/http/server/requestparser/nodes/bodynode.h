// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/server/requestparser/nodes/bodynode.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_REQUESTPARSER_BODYNODE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_REQUESTPARSER_BODYNODE

#include <string>
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/components/data/parser/node.h"
#include "../tokendefs.h"

namespace qor { namespace components { namespace protocols { namespace http {

    struct RequestBodyContent
    {
        std::string m_body;
    };

    class RequestBodyNode : public data::parser::NodeAdapter<RequestBodyContent>
    {
    public:

        RequestBodyNode() : data::parser::NodeAdapter<RequestBodyContent>(static_cast<uint64_t>(httpRequestToken::body))
        {
        }

        RequestBodyNode(qor::ref_of<RequestBodyContent>::type body) : data::parser::NodeAdapter<RequestBodyContent>(body, static_cast<uint64_t>(httpRequestToken::body))
        {
        }

        virtual ~RequestBodyNode() = default;

    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_REQUESTPARSER_BODYNODE
