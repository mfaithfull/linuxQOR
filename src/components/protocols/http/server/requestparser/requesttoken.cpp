// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/server/requestparser/requesttoken.md

#include "src/configuration/configuration.h"
#include "nodes/requestnode.h"
#include "requesttoken.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/debug.h"

using namespace qor;
using namespace qor::data::parser;

namespace qor { namespace components { namespace protocols { namespace http {

    request::request(qor::data::Parser* parser) :
            qor::data::parser::Sequence( parser,
                new_ref<request_line>(parser),
                new_ref<qor::data::parser::Sequence>( parser,
                    new_ref<qor::data::parser::Sequence>( parser,
                        new_ref<qor::data::parser::ZeroOrMore>( parser,
                            new_ref<field_line>(parser)
                        ),
                        new_ref<qor::data::parser::CRLF<uint32_t>>(parser)
                    ),
                    new_ref<requestbody>(parser)
                ),
                static_cast<uint64_t>(httpRequestToken::request))
    { }

    request::~request() = default;

    void request::Prepare()
    {
        log::debug("Expecting an HTTP request.");
        GetParser()->PushNode(new_ref<RequestNode>().template AsRef<Node>());
    }

    void request::Emit()
    {
        log::debug("Emitting an HTTP request.");
        std::string method;
        std::string protocolVersion;
        Target uri;
        Headers m_headers;
        std::string bodyText;
        std::vector<std::pair<std::string, std::vector<std::string>>> headerFields;

        auto node = GetParser()->PopNode();
        while(node.IsNotNull() && node->GetToken() != m_token)
        {
            uint64_t token = node->GetToken();

            if(token == static_cast<uint64_t>(httpRequestToken::request_line))
            {
                auto reqlineNode = node.AsRef<RequestLineNode>();
                if(reqlineNode.IsNotNull())
                {
                    method = reqlineNode->GetObject()->m_method;
                    protocolVersion = reqlineNode->GetObject()->m_protocolVersion;
                    uri = reqlineNode->GetObject()->m_target;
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
            else if(token == static_cast<uint64_t>(httpRequestToken::body))
            {
                auto bodyNode = node.AsRef<RequestBodyNode>();
                if(bodyNode.IsNotNull())
                {
                    bodyText = bodyNode->GetObject()->m_body;
                }
            }
            else
            {
                continuable("Request parsing failed. Unexpected token.");
            }

            node = GetParser()->PopNode();
        }

        if(node.IsNotNull())
        {
            auto requestNode = node.AsRef<RequestNode>();
            if(requestNode.IsNotNull())
            {
                auto httpRequest = requestNode->GetObject();

                httpRequest->SetMethod(method);

                unsigned major = 1;
                unsigned minor = 1;
                size_t dot = protocolVersion.find('.');
                if(dot != std::string::npos)
                {
                    std::string majorStr = protocolVersion.substr(0, dot);
                    std::string minorStr = protocolVersion.substr(dot + 1);
                    if(!majorStr.empty())
                    {
                        major = static_cast<unsigned>(std::stoul(majorStr));
                    }
                    if(!minorStr.empty())
                    {
                        minor = static_cast<unsigned>(std::stoul(minorStr));
                    }
                }
                httpRequest->SetVersion(major, minor);

                URIBuilder builder;
                RequestTargetForm targetForm = RequestTargetForm::OriginForm;
                switch(uri.m_form)
                {
                    case form_absolute:
                    {
                        const UriAbsoluteForm& abs = uri.m_absoluteURI;
                        if(!abs.m_scheme.m_scheme.empty())
                        {
                            builder.SetScheme(abs.m_scheme.m_scheme);
                        }
                        if(!abs.m_heirPart.m_authority.m_host.m_host.empty())
                        {
                            builder.SetHost(abs.m_heirPart.m_authority.m_host.m_host);
                        }
                        if(abs.m_heirPart.m_authority.m_port.m_port != 0)
                        {
                            builder.SetPort(static_cast<int>(abs.m_heirPart.m_authority.m_port.m_port));
                        }
                        builder.SetPath(abs.m_heirPart.m_path);
                        builder.SetQuery(abs.m_query.m_query);
                        targetForm = RequestTargetForm::AbsoluteForm;
                    }
                    break;
                    case form_authority:
                    {
                        const UriAuthorityForm& auth = uri.m_authorityURI;
                        builder.SetHost(auth.m_host);
                        if(auth.m_port != 0)
                        {
                            builder.SetPort(static_cast<int>(auth.m_port));
                        }
                        targetForm = RequestTargetForm::AuthorityForm;
                    }
                    break;
                    case form_asterisk:
                    {
                        targetForm = RequestTargetForm::AsteriskForm;
                    }
                    break;
                    default:
                    {
                        builder.SetPath(uri.GetPath());
                        builder.SetQuery(uri.m_originURI.m_query.m_query);
                        targetForm = RequestTargetForm::OriginForm;
                    }
                    break;
                }

                for(auto it = headerFields.rbegin(); it != headerFields.rend(); ++it)
                {
                    for(const std::string& fieldValue : it->second)
                    {
                        m_headers.emplace(it->first, fieldValue);
                    }
                }

                httpRequest->SetURI(builder.Build());
                httpRequest->SetTargetForm(targetForm);
                httpRequest->SetHeaders(m_headers);
                httpRequest->SetBody(bodyText);
            }
            GetParser()->PushNode(node);
            log::debug("Parsed an HTTP request.");
        }
    }

    void request::Fail()
    {
        UnwindNodes();
    }

}}}}//qor::components::protocols::http
