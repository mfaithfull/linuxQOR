// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/nodes/status_linenode.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_STATUS_LINENODE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_STATUS_LINENODE

#include <string>

#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/rfc5234.h"
#include "src/components/data/parser/states/oneormore.h"
#include "src/components/data/parser/nodes/char.h"
#include "../tokendefs.h"
#include "../../../version.h"

namespace qor { namespace components { namespace protocols { namespace http {

    struct StatusLine
    {
        HTTPVersion m_version;
        unsigned int m_statusCode;
        std::string m_reasonPhrase;
    };

    class StatusLineNode : public data::parser::NodeAdapter<StatusLine>
    {
    public:

        StatusLineNode() : data::parser::NodeAdapter<StatusLine>(static_cast<uint64_t>(httpResponseToken::status_line))
        {
        }

        StatusLineNode(ref_of<StatusLine>::type status_line) : data::parser::NodeAdapter<StatusLine>(status_line, static_cast<uint64_t>(httpResponseToken::status_line))
        {
        }

        virtual ~StatusLineNode() = default;

    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_STATUS_LINENODE
