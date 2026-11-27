// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/bodytoken.md

#include "src/configuration/configuration.h"
#include "src/components/data/parser/parser.h"
#include "bodytoken.h"
#include "nodes/status_linenode.h"
#include "../../server/requestparser/nodes/field_linenode.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/debug.h"

#include <algorithm>
#include <cctype>
#include <limits>
#include <vector>

using namespace qor;
using namespace qor::data::parser;

namespace qor { namespace components { namespace protocols { namespace http {

    body::body(data::Parser* parser) : ParserState(parser, static_cast<uint64_t>(httpResponseToken::body))
    {
        Enter = [this]()
        {
            Prepare();
            auto context = static_cast<pipeline::BufferContext<uint32_t>*>(GetContext());
            switch(m_framing)
            {
            case Framing::Forbidden:
                m_result.code = Result::SUCCESS;
                m_result.length = 0;
                m_result.token = m_token;
                Workflow()->PopStep();
                break;
            case Framing::UntilEOS:
            {
                size_t budget = std::numeric_limits<size_t>::max();
                AppendItems(context, budget);
                if(GetParser()->IsFinal())
                {
                    m_result.code = Result::SUCCESS;
                    m_result.token = m_token;
                    Workflow()->PopStep();
                }
                else
                {
                    m_result.code = Result::MORE_DATA;
                }
                break;
            }
            case Framing::Length:
            {
                AppendItems(context, m_remaining);
                if(m_remaining == 0)
                {
                    m_result.code = Result::SUCCESS;
                    m_result.token = m_token;
                    Workflow()->PopStep();
                }
                else if(GetParser()->IsFinal())
                {
                    continuable("Response body truncated: fewer octets than Content-Length declared.");
                    m_result.code = Result::FAILURE;
                    m_result.length = 0;
                    Workflow()->PopStep();
                }
                else
                {
                    m_result.code = Result::MORE_DATA;
                }
                break;
            }
            case Framing::Chunked:
            {
                bool settled = false;
                while(!settled)
                {
                    switch(m_phase)
                    {
                    case ChunkPhase::Size:
                    {
                        uint32_t* item = nullptr;
                        if(!context->GetItem(item))
                        {
                            m_result.code = GetParser()->IsFinal() ? Result::FAILURE : Result::MORE_DATA;
                            if(GetParser()->IsFinal())
                            {
                                m_result.length = 0;
                                Workflow()->PopStep();
                            }
                            settled = true;
                        }
                        else
                        {
                            size_t digit = 0;
                            if(HexDigit(*item, digit))
                            {
                                context->ConsumeItem();
                                m_chunkSize = m_chunkSize * 16 + digit;
                            }
                            else if(*item == 0x0D)
                            {
                                context->ConsumeItem();
                                m_phase = ChunkPhase::SizeCR;
                            }
                            else
                            {
                                context->RejectItem();
                                continuable("Invalid character in chunk size.");
                                m_result.code = Result::FAILURE;
                                m_result.length = 0;
                                Workflow()->PopStep();
                                settled = true;
                            }
                        }
                        break;
                    }
                    case ChunkPhase::SizeCR:
                    {
                        auto result = TakeItem(context, 0x0A);
                        if(result == ItemResult::Matched)
                        {
                            if(m_chunkSize == 0)
                            {
                                m_phase = ChunkPhase::LastCR;
                            }
                            else
                            {
                                m_remaining = m_chunkSize;
                                m_chunkSize = 0;
                                m_phase = ChunkPhase::Data;
                            }
                        }
                        else if(result == ItemResult::Mismatch)
                        {
                            continuable("Chunk size line not terminated by CRLF.");
                            m_result.code = Result::FAILURE;
                            m_result.length = 0;
                            Workflow()->PopStep();
                            settled = true;
                        }
                        else
                        {
                            m_result.code = GetParser()->IsFinal() ? Result::FAILURE : Result::MORE_DATA;
                            if(GetParser()->IsFinal())
                            {
                                m_result.length = 0;
                                Workflow()->PopStep();
                            }
                            settled = true;
                        }
                        break;
                    }
                    case ChunkPhase::Data:
                    {
                        AppendItems(context, m_remaining);
                        if(m_remaining == 0)
                        {
                            m_phase = ChunkPhase::DataCR;
                        }
                        else
                        {
                            m_result.code = GetParser()->IsFinal() ? Result::FAILURE : Result::MORE_DATA;
                            if(GetParser()->IsFinal())
                            {
                                m_result.length = 0;
                                Workflow()->PopStep();
                            }
                            settled = true;
                        }
                        break;
                    }
                    case ChunkPhase::DataCR:
                    {
                        auto result = TakeItem(context, 0x0D);
                        if(result == ItemResult::Matched)
                        {
                            m_phase = ChunkPhase::DataCRLF;
                        }
                        else if(result == ItemResult::Mismatch)
                        {
                            continuable("Chunk data not terminated by CRLF.");
                            m_result.code = Result::FAILURE;
                            m_result.length = 0;
                            Workflow()->PopStep();
                            settled = true;
                        }
                        else
                        {
                            m_result.code = GetParser()->IsFinal() ? Result::FAILURE : Result::MORE_DATA;
                            if(GetParser()->IsFinal())
                            {
                                m_result.length = 0;
                                Workflow()->PopStep();
                            }
                            settled = true;
                        }
                        break;
                    }
                    case ChunkPhase::DataCRLF:
                    {
                        auto result = TakeItem(context, 0x0A);
                        if(result == ItemResult::Matched)
                        {
                            m_phase = ChunkPhase::Size;
                        }
                        else if(result == ItemResult::Mismatch)
                        {
                            continuable("Chunk data not terminated by CRLF.");
                            m_result.code = Result::FAILURE;
                            m_result.length = 0;
                            Workflow()->PopStep();
                            settled = true;
                        }
                        else
                        {
                            m_result.code = GetParser()->IsFinal() ? Result::FAILURE : Result::MORE_DATA;
                            if(GetParser()->IsFinal())
                            {
                                m_result.length = 0;
                                Workflow()->PopStep();
                            }
                            settled = true;
                        }
                        break;
                    }
                    case ChunkPhase::LastCR:
                    {
                        auto result = TakeItem(context, 0x0D);
                        if(result == ItemResult::Matched)
                        {
                            m_phase = ChunkPhase::LastCRLF;
                        }
                        else if(result == ItemResult::Mismatch)
                        {
                            continuable("Last chunk not terminated by CRLF.");
                            m_result.code = Result::FAILURE;
                            m_result.length = 0;
                            Workflow()->PopStep();
                            settled = true;
                        }
                        else
                        {
                            m_result.code = GetParser()->IsFinal() ? Result::FAILURE : Result::MORE_DATA;
                            if(GetParser()->IsFinal())
                            {
                                m_result.length = 0;
                                Workflow()->PopStep();
                            }
                            settled = true;
                        }
                        break;
                    }
                    case ChunkPhase::LastCRLF:
                    {
                        auto result = TakeItem(context, 0x0A);
                        if(result == ItemResult::Matched)
                        {
                            m_result.code = Result::SUCCESS;
                            m_result.token = m_token;
                            Workflow()->PopStep();
                            settled = true;
                        }
                        else if(result == ItemResult::Mismatch)
                        {
                            continuable("Last chunk not terminated by CRLF.");
                            m_result.code = Result::FAILURE;
                            m_result.length = 0;
                            Workflow()->PopStep();
                            settled = true;
                        }
                        else
                        {
                            m_result.code = GetParser()->IsFinal() ? Result::FAILURE : Result::MORE_DATA;
                            if(GetParser()->IsFinal())
                            {
                                m_result.length = 0;
                                Workflow()->PopStep();
                            }
                            settled = true;
                        }
                        break;
                    }
                    }
                }
                break;
            }
            default:
                serious("Response body state entered before framing was decided.");
                break;
            }
        };
    }

    body::~body() = default;

    void body::Prepare()
    {
        if(m_prepared)
        {
            return;
        }
        m_prepared = true;
        log::debug("Expecting a message body.");
        ScanHeaders();
    }

    void body::Emit()
    {
        log::debug("Emitting a message body of {0} octets.", m_body.size());
        auto node = new_ref<BodyNode>();
        node->GetObject()->m_body = m_body;
        GetParser()->PushNode(node);
    }

    //The header section has already been parsed into nodes when the body
    //state is entered: pop the nodes above the ResponseNode, read the
    //framing fields off them, then restore the stack for response::Emit.
    void body::ScanHeaders()
    {
        std::vector<ref_of<data::parser::Node>::type> held;
        auto node = GetParser()->PopNode();
        while(node.IsNotNull() && node->GetToken() != static_cast<uint64_t>(httpResponseToken::response))
        {
            held.push_back(node);
            node = GetParser()->PopNode();
        }

        unsigned int statusCode = 0;
        bool chunked = false;
        bool hasLength = false;
        size_t length = 0;

        for(auto& heldNode : held)
        {
            if(heldNode->GetToken() == static_cast<uint64_t>(httpResponseToken::status_line))
            {
                auto statusLineNode = heldNode.AsRef<StatusLineNode>();
                if(statusLineNode.IsNotNull())
                {
                    statusCode = statusLineNode->GetObject()->m_statusCode;
                }
            }
            else if(heldNode->GetToken() == static_cast<uint64_t>(httpRequestToken::field_line))
            {
                auto fieldLineNode = heldNode.AsRef<FieldLineNode>();
                if(fieldLineNode.IsNotNull())
                {
                    std::string name = fieldLineNode->GetObject()->m_fieldName;
                    std::transform(name.begin(), name.end(), name.begin(),
                        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                    if(name == "content-length")
                    {
                        const auto& values = fieldLineNode->GetObject()->m_fieldValues;
                        if(!values.empty())
                        {
                            try
                            {
                                length = static_cast<size_t>(std::stoull(values.front()));
                                hasLength = true;
                            }
                            catch(const std::exception&)
                            {
                                continuable("Invalid Content-Length value in response headers.");
                            }
                        }
                    }
                    else if(name == "transfer-encoding")
                    {
                        for(const auto& value : fieldLineNode->GetObject()->m_fieldValues)
                        {
                            std::string lower = value;
                            std::transform(lower.begin(), lower.end(), lower.begin(),
                                [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                            if(lower.find("chunked") != std::string::npos)
                            {
                                chunked = true;
                            }
                        }
                    }
                }
            }
        }

        bool forbidsContent = (statusCode >= 100 && statusCode < 200)
            || statusCode == 204 || statusCode == 304;

        if(forbidsContent)
        {
            m_framing = Framing::Forbidden;
        }
        else if(chunked)
        {
            m_framing = Framing::Chunked;
        }
        else if(hasLength)
        {
            m_framing = Framing::Length;
            m_remaining = length;
        }
        else
        {
            m_framing = Framing::UntilEOS;
        }

        if(node.IsNotNull())
        {
            GetParser()->PushNode(node);
        }
        for(auto it = held.rbegin(); it != held.rend(); ++it)
        {
            GetParser()->PushNode(*it);
        }
    }

    bool body::HexDigit(uint32_t item, size_t& value)
    {
        if(item >= U'0' && item <= U'9')
        {
            value = static_cast<size_t>(item - U'0');
            return true;
        }
        if(item >= U'a' && item <= U'f')
        {
            value = static_cast<size_t>(item - U'a' + 10);
            return true;
        }
        if(item >= U'A' && item <= U'F')
        {
            value = static_cast<size_t>(item - U'A' + 10);
            return true;
        }
        return false;
    }

    body::ItemResult body::TakeItem(pipeline::BufferContext<uint32_t>* context, uint32_t expected)
    {
        uint32_t* item = nullptr;
        if(!context->GetItem(item))
        {
            return ItemResult::NoData;
        }
        if(*item == expected)
        {
            context->ConsumeItem();
            return ItemResult::Matched;
        }
        context->RejectItem();
        return ItemResult::Mismatch;
    }

    //Consume up to budget code points into the body, releasing them from the
    //context; budget is reduced by what was actually taken.
    void body::AppendItems(pipeline::BufferContext<uint32_t>* context, size_t& budget)
    {
        while(budget > 0)
        {
            uint32_t* items = nullptr;
            size_t count = budget;
            if(!context->GetItems(items, count) || count == 0)
            {
                break;
            }
            for(size_t i = 0; i < count; ++i)
            {
                m_body.push_back(static_cast<char>(static_cast<unsigned char>(items[i])));
            }
            context->ConsumeItems(count);
            m_result.length += count;
            budget -= count;
        }
    }

}}}}//qor::components::protocols::http
