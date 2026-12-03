// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "handlers.h"

#include "src/components/data/formats/json/model/object.h"
#include "src/components/data/formats/json/model/array.h"
#include "src/components/data/formats/json/model/member.h"
#include "src/components/data/formats/json/model/string.h"
#include "src/components/data/formats/json/model/number.h"
#include "src/components/data/formats/json/model/_null.h"

using namespace qor;
using namespace qor::components::protocols::jip;

namespace jsonmodel = qor::data::model::json;

static void AppendMember(ref_of<jsonmodel::Object>::type object,
                         const char* name,
                         const polymorphic<jsonmodel::ValueModel>& value)
{
    ref_of<jsonmodel::Member>::type member = new_ref<jsonmodel::Member>();
    member->SetName(name);
    member->GetValue().SetValue(value);
    object->m_members.push_back(member);
}

static jsonmodel::Value* FindMember(const jsonmodel::Object& object, const char* name)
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

//Start the response object every handler returns: {"jsonrpc":"2.0"} with the
//request's id carried over, or null when the request had none.
static ref_of<jsonmodel::Object>::type BeginResponse(ref_of<JipRequest>::type Request, jsonmodel::Value** IdValue)
{
    *IdValue = nullptr;
    auto requestValue = Request->GetValue();
    if(requestValue.IsNotNull())
    {
        auto requestObject = dynamic_cast<jsonmodel::Object*>(requestValue->GetValue().operator->());
        if(requestObject != nullptr)
        {
            *IdValue = FindMember(*requestObject, "id");
        }
    }

    ref_of<jsonmodel::Object>::type responseObject = new_ref<jsonmodel::Object>();
    jsonmodel::String version;
    version.SetValue("2.0");
    AppendMember(responseObject, "jsonrpc", polymorphic<jsonmodel::ValueModel>(version));
    return responseObject;
}

static void FinishResponse(ref_of<JipResponse>::type Response, ref_of<jsonmodel::Object>::type ResponseObject, jsonmodel::Value* IdValue)
{
    if(IdValue != nullptr)
    {
        AppendMember(ResponseObject, "id", IdValue->GetValue());
    }
    else
    {
        jsonmodel::_Null nullValue;
        AppendMember(ResponseObject, "id", polymorphic<jsonmodel::ValueModel>(nullValue));
    }

    ref_of<jsonmodel::Value>::type responseValue = new_ref<jsonmodel::Value>();
    responseValue->SetValue(polymorphic<jsonmodel::ValueModel>(*ResponseObject));
    Response->SetValue(responseValue);
}

void EchoHandler::Handle(ref_of<JipRequest>::type Request, ref_of<JipResponse>::type Response)
{
    jsonmodel::Value* idValue = nullptr;
    ref_of<jsonmodel::Object>::type responseObject = BeginResponse(Request, &idValue);

    //result = params verbatim; a request with no params answers null.
    jsonmodel::Value* paramsValue = nullptr;
    auto requestValue = Request->GetValue();
    if(requestValue.IsNotNull())
    {
        auto requestObject = dynamic_cast<jsonmodel::Object*>(requestValue->GetValue().operator->());
        if(requestObject != nullptr)
        {
            paramsValue = FindMember(*requestObject, "params");
        }
    }

    if(paramsValue != nullptr)
    {
        AppendMember(responseObject, "result", paramsValue->GetValue());
    }
    else
    {
        jsonmodel::_Null nullValue;
        AppendMember(responseObject, "result", polymorphic<jsonmodel::ValueModel>(nullValue));
    }

    FinishResponse(Response, responseObject, idValue);
}

void AddHandler::Handle(ref_of<JipRequest>::type Request, ref_of<JipResponse>::type Response)
{
    jsonmodel::Value* idValue = nullptr;
    ref_of<jsonmodel::Object>::type responseObject = BeginResponse(Request, &idValue);

    //params must be an array of numbers; anything else is -32602 (D92).
    jsonmodel::Value* paramsValue = nullptr;
    auto requestValue = Request->GetValue();
    if(requestValue.IsNotNull())
    {
        auto requestObject = dynamic_cast<jsonmodel::Object*>(requestValue->GetValue().operator->());
        if(requestObject != nullptr)
        {
            paramsValue = FindMember(*requestObject, "params");
        }
    }

    auto paramsArray = paramsValue != nullptr
        ? dynamic_cast<jsonmodel::Array*>(paramsValue->GetValue().operator->())
        : nullptr;
    if(paramsArray == nullptr)
    {
        throw JipRpcError(-32602, "Invalid params");
    }

    double sum = 0.0;
    for(auto& element : paramsArray->m_values)
    {
        auto number = dynamic_cast<jsonmodel::Number*>(element->GetValue().operator->());
        if(number == nullptr)
        {
            throw JipRpcError(-32602, "Invalid params");
        }
        sum += number->GetValue();
    }

    jsonmodel::Number result;
    result.SetValue(sum);
    AppendMember(responseObject, "result", polymorphic<jsonmodel::ValueModel>(result));

    FinishResponse(Response, responseObject, idValue);
}
