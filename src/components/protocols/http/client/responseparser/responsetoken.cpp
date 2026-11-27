// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/responsetoken.md

#include "src/configuration/configuration.h"
#include "responsenode.h"
#include "responsetoken.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/debug.h"

using namespace qor;
using namespace qor::data::parser;

namespace qor { namespace components { namespace protocols { namespace http {

    response::response(data::Parser* parser) :
            data::parser::Sequence( parser,
                new_ref<status_line>(parser),
                new_ref<data::parser::Sequence>( parser,
                    new_ref<data::parser::Sequence>( parser,
                        new_ref<data::parser::ZeroOrMore>( parser,
                            new_ref<field_line>(parser)
                        ),
                        new_ref<data::parser::CRLF<uint32_t>>(parser)
                    ),
                    new_ref<body>(parser)
                ),
                static_cast<uint64_t>(httpResponseToken::response)
            )
    { }

    response::~response() = default;

    void response::Prepare()
    {
        log::debug("Expecting an HTTP response.");
        GetParser()->PushNode(new_ref<ResponseNode>());
    }

    void response::Emit()
    {
        log::debug("Emitting an HTTP response.");
        HTTPVersion version;
        unsigned int statusCode = 0;
        std::string reasonPhrase;
        std::string bodyText;
        std::vector<std::pair<std::string, std::vector<std::string>>> headerFields;

        auto node = GetParser()->PopNode();
        while(node.IsNotNull() && node->GetToken() != m_token)
        {
            uint64_t token = node->GetToken();

            if(token == static_cast<uint64_t>(httpResponseToken::status_line))
            {
                auto statusLineNode = node.AsRef<StatusLineNode>();
                if(statusLineNode.IsNotNull())
                {
                    version = statusLineNode->GetObject()->m_version;
                    statusCode = statusLineNode->GetObject()->m_statusCode;
                    reasonPhrase = statusLineNode->GetObject()->m_reasonPhrase;
                }
            }
            else if(token == static_cast<uint64_t>(httpRequestToken::field_line))
            {
                auto fieldlineNode = node.AsRef<FieldLineNode>();
                if(fieldlineNode.IsNotNull())
                {
                    headerFields.emplace_back(fieldlineNode->GetObject()->m_fieldName,
                        fieldlineNode->GetObject()->m_fieldValues);
                }
            }
            else if(token == static_cast<uint64_t>(data::parser::eToken::CarriageReturnLineFeed))
            {
                log::debug("Reached the end of the header.");
            }
            else if(token == static_cast<uint64_t>(httpResponseToken::body))
            {
                auto bodyNode = node.AsRef<BodyNode>();
                if(bodyNode.IsNotNull())
                {
                    bodyText = bodyNode->GetObject()->m_body;
                }
            }
            else
            {
                continuable("Response parsing failed. Unexpected token.");
            }

            node = GetParser()->PopNode();
        }

        if(node.IsNotNull())
        {
            auto responseNode = node.AsRef<ResponseNode>();
            if(responseNode.IsNotNull())
            {
                auto httpResponse = responseNode->GetObject();

                httpResponse->SetVersion(version);
                httpResponse->SetStatus(statusCode);
                httpResponse->SetReasonPhrase(reasonPhrase);
                httpResponse->SetBody(bodyText);

                for(auto it = headerFields.rbegin(); it != headerFields.rend(); ++it)
                {
                    for(const std::string& fieldValue : it->second)
                    {
                        httpResponse->AddHeader(it->first, fieldValue);
                    }
                }
            }
            GetParser()->PushNode(node);
            log::debug("Parsed an HTTP response.");
        }
    }

    void response::Fail()
    {
        UnwindNodes();
    }

}}}}//qor::components::protocols::http
