// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/nodes/bodynode.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_BODYNODE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_BODYNODE

#include <string>
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/components/data/parser/node.h"
#include "../tokendefs.h"

namespace qor { namespace components { namespace protocols { namespace http {

    struct BodyContent
    {
        std::string m_body;
    };

    class BodyNode : public data::parser::NodeAdapter<BodyContent>
    {
    public:

        BodyNode() : data::parser::NodeAdapter<BodyContent>(static_cast<uint64_t>(httpResponseToken::body))
        {
        }

        BodyNode(qor::ref_of<BodyContent>::type body) : data::parser::NodeAdapter<BodyContent>(body, static_cast<uint64_t>(httpResponseToken::body))
        {
        }

        virtual ~BodyNode() = default;

    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_BODYNODE
