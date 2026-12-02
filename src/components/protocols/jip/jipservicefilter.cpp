// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/jip/jipservicefilter.md

#include "src/configuration/configuration.h"
#include "jipservicefilter.h"
#include "src/components/data/formats/json/parser/states/_4/value.h"
#include "src/components/data/formats/json/parser/nodes/value.h"
#include "src/components/data/formats/json/model/object.h"
#include "src/components/data/formats/json/model/member.h"
#include "src/components/data/formats/json/model/string.h"
#include "src/components/data/formats/json/model/number.h"
#include "src/components/data/formats/json/model/_null.h"
#include "src/components/data/formats/json/generator/states/_value.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/informative.h"

using namespace qor;
using namespace qor::components;
using namespace qor::data::parser;

namespace qor { namespace components { namespace protocols { namespace jip {

    //Server side protocol filter

    JipServiceFilter::JipServiceFilter(size_t itemCount, ref_of<JipMethodRegistry>::type handlers) :
        qor::pipeline::InlineFilter<qor::byte>(itemCount),
        m_codeBuffer(itemCount),
        m_codeContext(&m_codeBuffer),
        m_requestParser(&m_codeContext),
        m_handlers(handlers)
    {
        //D87: a self-delimiting JSON value is the message boundary, so the
        //initial step accepts any JSON value (batch arrays ride through too).
        ref_of<json::value>::type valueState = new_ref<json::value>(&m_requestParser);
        m_requestParser.SetInitialStep(valueState);
    }

    JipServiceFilter::~JipServiceFilter() = default;

    size_t JipServiceFilter::WriteAcknowledge(size_t& itemCount)
    {
        m_sourceBuffer.WriteAcknowledge(itemCount);

        FeedParser();

        //Handle every complete JSON value sitting in the code buffer, not
        //just the first: one TCP segment can carry several messages, and the
        //parser must not wait for another Receive to see them.
        for(;;)
        {
            //A pipelined request is not handled while a response is still
            //streaming to the sink (httpservicefilter.cpp:54-57 shape).
            if(m_generator.IsNotNull())
            {
                break;
            }

            m_requestParser.Parse();

            if(!m_requestParser.IsComplete())
            {
                m_requestParser.DrainParse();

                //The JSON grammar's end-object/end-array carry a trailing ws
                //that parks in MORE_DATA when the value ends exactly at the
                //last fed code point, and ZeroOrMore only unwinds on
                //HasData() || IsFinal(). With the code buffer drained the
                //only thing left to resolve is that lookahead ambiguity, so
                //drive a final parse - a genuinely partial document stays
                //parked and is picked up by the next Parse, which clears the
                //final flag.
                bool finalParseAttempted = false;
                if(!m_requestParser.IsComplete() && !m_codeContext.HasData())
                {
                    m_requestParser.FinalParse();
                    finalParseAttempted = true;
                }

                //D91: a parse error gets exactly one -32700 with id null and
                //then the connection closes - the stream has no discoverable
                //boundary past the error. The grammar signals a hard failure
                //by throwing (IsInError), and a document that still has not
                //completed once the drained buffer has been final-parsed has
                //no parseable continuation either.
                if(m_requestParser.IsInError() || (finalParseAttempted && !m_requestParser.IsComplete()))
                {
                    EmitParseError();
                    break;
                }

                if(!m_requestParser.IsComplete())
                {
                    break;
                }
            }

            auto popped = m_requestParser.PopNode();
            auto valueNode = popped.IsNotNull() ? popped.template AsRef<json::ValueNode>() : ref_of<json::ValueNode>::type();

            //A completed parse that does not yield a JSON value node is a
            //malformed document: final-parse can fabricate completion for a
            //truncated object, leaving a non-value node on the stack.
            if(valueNode.IsNull())
            {
                EmitParseError();
                break;
            }

            ref_of<JipRequest>::type request = new_ref<JipRequest>();
            request->SetValue(valueNode->GetObject());
            m_lastRequest = request;
            HandleRequest(request);

            //D65: re-arm for the next message.
            m_requestParser.Reset();
            ref_of<json::value>::type valueState = new_ref<json::value>(&m_requestParser);
            m_requestParser.SetInitialStep(valueState);

            if(!m_codeContext.HasData())
            {
                break;
            }
        }

        //The InlineFilter contract reports through itemCount how many units the
        //filter placed in the sink buffer, so the pipeline pushes the response
        //size to the socket rather than the request size it read.
        itemCount = m_sinkBuffer.UnreadCount();

        return m_sourceBuffer.WriteCapacity();
    }

    //The JSON grammar matches uint32_t code points, so widen the byte stream
    //from the source buffer into the code buffer before parsing, as HTTPFilter does.
    void JipServiceFilter::FeedParser()
    {
        for(;;)
        {
            size_t count = m_sourceBuffer.UnreadCount();
            if(count == 0)
            {
                return;
            }
            byte* data = m_sourceBuffer.ReadRequest(count);
            if(data == nullptr || count == 0)
            {
                return;
            }
            size_t moveCount = count;
            uint32_t* write = reinterpret_cast<uint32_t*>(m_codeBuffer.WriteRequest(moveCount));
            if(write != nullptr && moveCount > 0)
            {
                for(size_t i = 0; i < moveCount; ++i)
                {
                    write[i] = static_cast<uint32_t>(static_cast<unsigned char>(data[i]));
                }
                m_codeBuffer.WriteAcknowledge(moveCount);
            }
            m_sourceBuffer.ReadAcknowledge(moveCount);
            if(moveCount == 0)
            {
                //The code buffer is full and the parser has made no room for more.
                return;
            }
        }
    }

    //Find a named member's value in a JSON model object, or null when the
    //object has no such member. The dispatch sibling reuses this.
    static qor::data::model::json::Value* FindMember(const qor::data::model::json::Object& object, const char* name)
    {
        for(auto& member : object.m_members)
        {
            if(member->GetName() == name)
            {
                return &member->GetValue();
            }
        }
        return nullptr;
    }

    //Append a member holding the given model value to a JSON model object.
    static void AppendMember(ref_of<qor::data::model::json::Object>::type object,
                             const char* name,
                             const qor::polymorphic<qor::data::model::json::ValueModel>& value)
    {
        ref_of<qor::data::model::json::Member>::type member = new_ref<qor::data::model::json::Member>();
        member->SetName(name);
        member->GetValue().SetValue(value);
        object->m_members.push_back(member);
    }

    void JipServiceFilter::HandleRequest(ref_of<JipRequest>::type Request)
    {
        //D90: full JSON-RPC 2.0 dispatch. A top-level array is a batch, a
        //top-level object is a single request, anything else is an invalid
        //request answered with -32600 and id null.
        namespace jsonmodel = qor::data::model::json;

        auto requestValue = Request->GetValue();
        if(requestValue.IsNull())
        {
            ref_of<JipResponse>::type response = new_ref<JipResponse>();
            SetError(response, -32600, "Invalid Request", nullptr);
            GenerateResponse(response);
            return;
        }

        jsonmodel::ValueModel* model = requestValue->GetValue().operator->();

        if(jsonmodel::Array* batch = dynamic_cast<jsonmodel::Array*>(model))
        {
            HandleBatch(*batch);
            return;
        }

        if(jsonmodel::Object* object = dynamic_cast<jsonmodel::Object*>(model))
        {
            ref_of<JipResponse>::type response = DispatchRequest(Request, *object);
            if(response.IsNotNull())
            {
                GenerateResponse(response);
            }
            return;
        }

        ref_of<JipResponse>::type response = new_ref<JipResponse>();
        SetError(response, -32600, "Invalid Request", nullptr);
        GenerateResponse(response);
    }

    //Dispatch one request object. Returns the response to emit, or null when
    //no response is due (a notification, valid or not, never gets one).
    ref_of<JipResponse>::type JipServiceFilter::DispatchRequest(ref_of<JipRequest>::type Request, qor::data::model::json::Object& RequestObject)
    {
        namespace jsonmodel = qor::data::model::json;

        jsonmodel::Value* versionValue = FindMember(RequestObject, "jsonrpc");
        jsonmodel::Value* methodValue = FindMember(RequestObject, "method");
        jsonmodel::Value* idValue = FindMember(RequestObject, "id");

        bool versionOk = false;
        if(versionValue != nullptr)
        {
            auto version = dynamic_cast<jsonmodel::String*>(versionValue->GetValue().operator->());
            versionOk = version != nullptr && version->GetValue() == "2.0";
        }

        bool methodOk = false;
        if(methodValue != nullptr)
        {
            methodOk = dynamic_cast<jsonmodel::String*>(methodValue->GetValue().operator->()) != nullptr;
        }

        //D93: an id that is present must be string, number or null; a bad id
        //answers -32600 with id null.
        bool idOk = true;
        if(idValue != nullptr)
        {
            jsonmodel::ValueType idType = idValue->GetValue()->GetType();
            idOk = idType == jsonmodel::ValueType::string
                || idType == jsonmodel::ValueType::number
                || idType == jsonmodel::ValueType::_null;
        }

        bool isNotification = (idValue == nullptr);

        if(!versionOk || !methodOk || !idOk)
        {
            if(isNotification)
            {
                return ref_of<JipResponse>::type();
            }
            ref_of<JipResponse>::type response = new_ref<JipResponse>();
            SetError(response, -32600, "Invalid Request", idOk ? idValue : nullptr);
            return response;
        }

        jsonmodel::String* method = static_cast<jsonmodel::String*>(methodValue->GetValue().operator->());
        ref_of<IJipHandler>::type handler = m_handlers.IsNotNull() ? m_handlers->Lookup(method->GetValue()) : ref_of<IJipHandler>::type();

        if(handler.IsNull())
        {
            if(isNotification)
            {
                return ref_of<JipResponse>::type();
            }
            ref_of<JipResponse>::type response = new_ref<JipResponse>();
            SetError(response, -32601, "Method not found", idValue);
            return response;
        }

        ref_of<JipResponse>::type response = new_ref<JipResponse>();
        try
        {
            //D73: the handler fills the response model; the filter owns
            //framing and generation.
            handler->Handle(Request, response);
        }
        catch(const JipRpcError& error)
        {
            //D92: a handler's own error code and message.
            if(isNotification)
            {
                return ref_of<JipResponse>::type();
            }
            ref_of<JipResponse>::type errorResponse = new_ref<JipResponse>();
            SetError(errorResponse, error.GetCode(), error.GetMessage(), idValue);
            return errorResponse;
        }
        catch(...)
        {
            //D92: anything else is an internal error.
            if(isNotification)
            {
                return ref_of<JipResponse>::type();
            }
            ref_of<JipResponse>::type errorResponse = new_ref<JipResponse>();
            SetError(errorResponse, -32603, "Internal error", idValue);
            return errorResponse;
        }

        if(isNotification)
        {
            return ref_of<JipResponse>::type();
        }

        if(response->GetValue().IsNull())
        {
            //A handler that took a request with an id but filled no response
            //model is an implementation fault.
            SetError(response, -32603, "Internal error", idValue);
        }
        return response;
    }

    //D90: a top-level array is a batch. Each member runs the single-request
    //path; a member that is itself an array (no nested batches) or a scalar
    //is an invalid request element. Responses are collected and emitted as
    //one array only when at least one member was a request: a batch of only
    //notifications gets no response bytes.
    void JipServiceFilter::HandleBatch(qor::data::model::json::Array& BatchArray)
    {
        namespace jsonmodel = qor::data::model::json;

        std::vector<ref_of<JipResponse>::type> responses;

        for(auto& member : BatchArray.m_values)
        {
            if(member.IsNull())
            {
                continue;
            }
            jsonmodel::ValueModel* model = member->GetValue().operator->();
            if(jsonmodel::Object* object = dynamic_cast<jsonmodel::Object*>(model))
            {
                ref_of<JipRequest>::type request = new_ref<JipRequest>();
                request->SetValue(member);
                ref_of<JipResponse>::type response = DispatchRequest(request, *object);
                if(response.IsNotNull())
                {
                    responses.push_back(response);
                }
            }
            else
            {
                ref_of<JipResponse>::type response = new_ref<JipResponse>();
                SetError(response, -32600, "Invalid Request", nullptr);
                responses.push_back(response);
            }
        }

        if(responses.empty())
        {
            return;
        }

        ref_of<jsonmodel::Array>::type batchResponse = new_ref<jsonmodel::Array>();
        for(auto& response : responses)
        {
            batchResponse->m_values.push_back(response->GetValue());
        }

        ref_of<jsonmodel::Value>::type responseValue = new_ref<jsonmodel::Value>();
        responseValue->SetValue(qor::polymorphic<jsonmodel::ValueModel>(*batchResponse));

        ref_of<JipResponse>::type response = new_ref<JipResponse>();
        response->SetValue(responseValue);

        GenerateResponse(response);
    }

    //Build the filter-internal error object {"jsonrpc":"2.0","error":
    //{"code":..,"message":..},"id":..} on the response. Handlers signal their
    //own errors by throwing JipRpcError (D92); this is for validation and
    //parse failures the filter detects itself.
    void JipServiceFilter::SetError(ref_of<JipResponse>::type Response, int Code, const char* Message, qor::data::model::json::Value* IdValue)
    {
        namespace jsonmodel = qor::data::model::json;

        ref_of<jsonmodel::Object>::type responseObject = new_ref<jsonmodel::Object>();

        jsonmodel::String version;
        version.SetValue("2.0");
        AppendMember(responseObject, "jsonrpc", qor::polymorphic<jsonmodel::ValueModel>(version));

        ref_of<jsonmodel::Object>::type errorObject = new_ref<jsonmodel::Object>();

        jsonmodel::Number code;
        code.SetValue(static_cast<double>(Code));
        AppendMember(errorObject, "code", qor::polymorphic<jsonmodel::ValueModel>(code));

        jsonmodel::String message;
        message.SetValue(Message);
        AppendMember(errorObject, "message", qor::polymorphic<jsonmodel::ValueModel>(message));

        AppendMember(responseObject, "error", qor::polymorphic<jsonmodel::ValueModel>(*errorObject));

        if(IdValue != nullptr)
        {
            AppendMember(responseObject, "id", IdValue->GetValue());
        }
        else
        {
            jsonmodel::_Null nullValue;
            AppendMember(responseObject, "id", qor::polymorphic<jsonmodel::ValueModel>(nullValue));
        }

        ref_of<jsonmodel::Value>::type responseValue = new_ref<jsonmodel::Value>();
        responseValue->SetValue(qor::polymorphic<jsonmodel::ValueModel>(*responseObject));

        Response->SetValue(responseValue);
    }

    //D91: emit the single parse-error response and mark the connection closed.
    void JipServiceFilter::EmitParseError()
    {
        ref_of<JipResponse>::type parseErrorResponse = new_ref<JipResponse>();
        SetError(parseErrorResponse, -32700, "Parse error", nullptr);
        GenerateResponse(parseErrorResponse);
        m_keepAlive = false;
        m_requestParser.Reset();
    }

    //Generate the response into the sink buffer. When it does not fit in one
    //window the generator is kept so ProducePendingOutput can continue it
    //after the session has flushed what was produced (D76/D77).
    void JipServiceFilter::GenerateResponse(ref_of<JipResponse>::type Response)
    {
        size_t writeCount = m_sinkBuffer.WriteCapacity();
        byte* space = m_sinkBuffer.WriteRequest(writeCount);
        if(space != nullptr && writeCount > 0)
        {
            m_genContext = new_ref<qor::components::generator::Context>(space, writeCount);
            m_generator = new_ref<qor::components::generator::Generator>(m_genContext);
            qor::components::generator::Generator* generator = m_generator;
            qor::data::model::json::Value* responseModel = Response->GetValue();
            ref_of<qor::data::generator::json::_value>::type valueState = new_ref<qor::data::generator::json::_value>(generator, responseModel);
            m_generator->SetInitialState(valueState);
            m_generator->Run();
            size_t written = m_genContext->GetPosition();
            m_sinkBuffer.WriteAcknowledge(written);
            if(m_generator->IsComplete())
            {
                m_generator = ref_of<qor::components::generator::Generator>::type();
                m_genContext = ref_of<qor::components::generator::Context>::type();
            }
        }
    }

    size_t JipServiceFilter::ProducePendingOutput()
    {
        if(m_generator.IsNull())
        {
            return 0;
        }
        size_t writeCount = m_sinkBuffer.WriteCapacity();
        byte* space = m_sinkBuffer.WriteRequest(writeCount);
        if(space == nullptr || writeCount == 0)
        {
            return 0;
        }
        m_genContext->SetSpace(space, writeCount);
        m_generator->Run();
        size_t written = m_genContext->GetPosition();
        m_sinkBuffer.WriteAcknowledge(written);
        if(m_generator->IsComplete())
        {
            m_generator = ref_of<qor::components::generator::Generator>::type();
            m_genContext = ref_of<qor::components::generator::Context>::type();
        }
        return written;
    }

}}}}//qor::components::protocols::jip
