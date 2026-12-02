// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"

#include <string>
#include <cstring>
#include <stdexcept>

#include "src/components/protocols/jip/jipservicefilter.h"
#include "src/components/protocols/jip/jipmethodregistry.h"

#include "../../formats/json/jsoncompare.h"
#include "src/components/data/formats/json/model/object.h"
#include "src/components/data/formats/json/model/array.h"
#include "src/components/data/formats/json/model/member.h"
#include "src/components/data/formats/json/model/string.h"
#include "src/components/data/formats/json/model/number.h"
#include "src/components/data/formats/json/model/_null.h"

using namespace qor;
using namespace qor::components::protocols::jip;

namespace jsonmodel = qor::data::model::json;

struct JipDispatchSuite{};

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

//Handlers used by the dispatch cases.

class EchoHandler : public IJipHandler
{
public:

    virtual void Handle(ref_of<JipRequest>::type Request, ref_of<JipResponse>::type Response) override
    {
        ref_of<jsonmodel::Object>::type responseObject = new_ref<jsonmodel::Object>();

        jsonmodel::String version;
        version.SetValue("2.0");
        AppendMember(responseObject, "jsonrpc", polymorphic<jsonmodel::ValueModel>(version));

        jsonmodel::Value* paramsValue = nullptr;
        jsonmodel::Value* idValue = nullptr;
        auto requestValue = Request->GetValue();
        if(requestValue.IsNotNull())
        {
            auto requestObject = dynamic_cast<jsonmodel::Object*>(requestValue->GetValue().operator->());
            if(requestObject != nullptr)
            {
                paramsValue = FindMember(*requestObject, "params");
                idValue = FindMember(*requestObject, "id");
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

        if(idValue != nullptr)
        {
            AppendMember(responseObject, "id", idValue->GetValue());
        }

        ref_of<jsonmodel::Value>::type responseValue = new_ref<jsonmodel::Value>();
        responseValue->SetValue(polymorphic<jsonmodel::ValueModel>(*responseObject));
        Response->SetValue(responseValue);
    }
};

class RpcErrorHandler : public IJipHandler
{
public:

    virtual void Handle(ref_of<JipRequest>::type, ref_of<JipResponse>::type) override
    {
        throw JipRpcError(-32602, "Invalid params");
    }
};

class StdErrorHandler : public IJipHandler
{
public:

    virtual void Handle(ref_of<JipRequest>::type, ref_of<JipResponse>::type) override
    {
        throw std::runtime_error("boom");
    }
};

static ref_of<JipMethodRegistry>::type MakeRegistry()
{
    ref_of<JipMethodRegistry>::type registry = new_ref<JipMethodRegistry>();
    registry->AddMethod("echo", new_ref<EchoHandler>());
    registry->AddMethod("rpcerror", new_ref<RpcErrorHandler>());
    registry->AddMethod("stderror", new_ref<StdErrorHandler>());
    return registry;
}

//Drive the filter the way the pipeline does and collect everything it places
//in its sink buffer, draining any streamed remainder.
static std::string RunFilter(JipServiceFilter& filter, const std::string& input)
{
    size_t itemCount = input.size();
    byte* space = filter.WriteRequest(itemCount);
    if(space == nullptr) return std::string();
    memcpy(space, input.data(), itemCount);
    filter.WriteAcknowledge(itemCount);

    std::string out;
    for(int guard = 0; guard < 1000; ++guard)
    {
        size_t readCount = filter.ReadCapacity();
        if(readCount > 0)
        {
            byte* read = filter.ReadRequest(readCount);
            if(read != nullptr && readCount > 0)
            {
                out.append(reinterpret_cast<char*>(read), readCount);
            }
            filter.ReadAcknowledge(readCount);
        }
        if(!filter.HasPendingOutput())
        {
            break;
        }
        filter.ProducePendingOutput();
    }
    return out;
}

//Parse response bytes back into a model with a second filter.
static ref_of<JipRequest>::type DecodeResponse(const std::string& text)
{
    if(text.empty()) return ref_of<JipRequest>::type();
    JipServiceFilter decoder;
    size_t itemCount = text.size();
    byte* space = decoder.WriteRequest(itemCount);
    if(space == nullptr) return ref_of<JipRequest>::type();
    memcpy(space, text.data(), itemCount);
    decoder.WriteAcknowledge(itemCount);
    return decoder.GetLastRequest();
}

//True when the decoded response is an error object carrying the expected
//code, and its id member is null when expectNullId is set.
static bool IsErrorResponse(const std::string& text, int expectedCode, bool expectNullId)
{
    auto parsed = DecodeResponse(text);
    if(parsed.IsNull()) return false;
    auto model = parsed->GetValue();
    if(model.IsNull()) return false;
    auto object = dynamic_cast<jsonmodel::Object*>(model->GetValue().operator->());
    if(object == nullptr) return false;

    jsonmodel::Value* errorValue = FindMember(*object, "error");
    if(errorValue == nullptr) return false;
    auto errorObject = dynamic_cast<jsonmodel::Object*>(errorValue->GetValue().operator->());
    if(errorObject == nullptr) return false;

    jsonmodel::Value* codeValue = FindMember(*errorObject, "code");
    if(codeValue == nullptr) return false;
    auto codeNumber = dynamic_cast<jsonmodel::Number*>(codeValue->GetValue().operator->());
    if(codeNumber == nullptr) return false;
    if(static_cast<int>(codeNumber->GetValue()) != expectedCode) return false;

    if(expectNullId)
    {
        jsonmodel::Value* idValue = FindMember(*object, "id");
        if(idValue == nullptr || idValue->GetValue()->GetType() != jsonmodel::ValueType::_null) return false;
    }
    return true;
}

qor_pp_test_suite_case(JipDispatchSuite, registeredMethodHitEchoesParams)
{
    JipServiceFilter filter(16384, MakeRegistry());

    const std::string responseText = RunFilter(filter, R"({"jsonrpc":"2.0","method":"echo","params":{"a":1},"id":7})");
    qor_pp_assert_that(!responseText.empty()).isTrue();
    if(responseText.empty()) return;

    auto parsed = DecodeResponse(responseText);
    qor_pp_assert_that(parsed.IsNotNull()).isTrue();
    if(parsed.IsNull()) return;

    ref_of<jsonmodel::Object>::type result = new_ref<jsonmodel::Object>();
    {
        jsonmodel::Number aNumber;
        aNumber.SetValue(1.0);
        AppendMember(result, "a", polymorphic<jsonmodel::ValueModel>(aNumber));
    }

    ref_of<jsonmodel::Object>::type expectedObject = new_ref<jsonmodel::Object>();
    jsonmodel::String jsonrpc;
    jsonrpc.SetValue("2.0");
    AppendMember(expectedObject, "jsonrpc", polymorphic<jsonmodel::ValueModel>(jsonrpc));
    AppendMember(expectedObject, "result", polymorphic<jsonmodel::ValueModel>(*result));
    jsonmodel::Number id;
    id.SetValue(7.0);
    AppendMember(expectedObject, "id", polymorphic<jsonmodel::ValueModel>(id));

    ref_of<jsonmodel::Value>::type expectedValue = new_ref<jsonmodel::Value>();
    expectedValue->SetValue(polymorphic<jsonmodel::ValueModel>(*expectedObject));

    qor_pp_assert_that(CompareValue(parsed->GetValue().operator->(), expectedValue.operator->())).isTrue();
}

qor_pp_test_suite_case(JipDispatchSuite, unknownMethodGivesMinus32601)
{
    JipServiceFilter filter(16384, MakeRegistry());

    const std::string responseText = RunFilter(filter, R"({"jsonrpc":"2.0","method":"nosuch","id":1})");
    qor_pp_assert_that(IsErrorResponse(responseText, -32601, false)).isTrue();
}

qor_pp_test_suite_case(JipDispatchSuite, missingMethodGivesMinus32600)
{
    JipServiceFilter filter(16384, MakeRegistry());

    const std::string responseText = RunFilter(filter, R"({"jsonrpc":"2.0","id":1})");
    qor_pp_assert_that(IsErrorResponse(responseText, -32600, false)).isTrue();
}

qor_pp_test_suite_case(JipDispatchSuite, notificationGetsNoResponse)
{
    JipServiceFilter filter(16384, MakeRegistry());

    const std::string responseText = RunFilter(filter, R"({"jsonrpc":"2.0","method":"echo","params":{}})");
    qor_pp_assert_that(responseText.empty()).isTrue();
}

qor_pp_test_suite_case(JipDispatchSuite, batchAnswersOnlyRequestMembers)
{
    JipServiceFilter filter(16384, MakeRegistry());

    const std::string responseText = RunFilter(filter,
        R"([{"jsonrpc":"2.0","method":"echo","params":{"a":1},"id":1},)"
        R"({"jsonrpc":"2.0","method":"echo","params":{}},)"
        R"({"jsonrpc":"2.0","id":2}])");

    auto parsed = DecodeResponse(responseText);
    qor_pp_assert_that(parsed.IsNotNull()).isTrue();
    if(parsed.IsNull()) return;
    auto array = dynamic_cast<jsonmodel::Array*>(parsed->GetValue()->GetValue().operator->());
    qor_pp_assert_that(array != nullptr).isTrue();
    if(array == nullptr) return;
    qor_pp_assert_that(array->m_values.size() == 2).isTrue();
    if(array->m_values.size() != 2) return;

    //First element: the echo result for id 1.
    auto first = dynamic_cast<jsonmodel::Object*>(array->m_values[0]->GetValue().operator->());
    qor_pp_assert_that(first != nullptr && FindMember(*first, "result") != nullptr).isTrue();

    //Second element: the invalid request (no method) for id 2.
    auto second = dynamic_cast<jsonmodel::Object*>(array->m_values[1]->GetValue().operator->());
    qor_pp_assert_that(second != nullptr && FindMember(*second, "error") != nullptr).isTrue();
}

qor_pp_test_suite_case(JipDispatchSuite, badIdTypeGivesMinus32600WithNullId)
{
    JipServiceFilter filter(16384, MakeRegistry());

    const std::string responseText = RunFilter(filter, R"({"jsonrpc":"2.0","method":"echo","id":{}})");
    qor_pp_assert_that(IsErrorResponse(responseText, -32600, true)).isTrue();
}

qor_pp_test_suite_case(JipDispatchSuite, topLevelScalarGivesMinus32600WithNullId)
{
    JipServiceFilter filter(16384, MakeRegistry());

    const std::string responseText = RunFilter(filter, "42");
    qor_pp_assert_that(IsErrorResponse(responseText, -32600, true)).isTrue();
}

qor_pp_test_suite_case(JipDispatchSuite, nestedBatchArrayGivesMinus32600Element)
{
    JipServiceFilter filter(16384, MakeRegistry());

    const std::string responseText = RunFilter(filter, R"([["not","a","request"]])");

    auto parsed = DecodeResponse(responseText);
    qor_pp_assert_that(parsed.IsNotNull()).isTrue();
    if(parsed.IsNull()) return;
    auto array = dynamic_cast<jsonmodel::Array*>(parsed->GetValue()->GetValue().operator->());
    qor_pp_assert_that(array != nullptr && array->m_values.size() == 1).isTrue();
    if(array == nullptr || array->m_values.size() != 1) return;

    auto element = dynamic_cast<jsonmodel::Object*>(array->m_values[0]->GetValue().operator->());
    qor_pp_assert_that(element != nullptr && FindMember(*element, "error") != nullptr).isTrue();
}

qor_pp_test_suite_case(JipDispatchSuite, handlerRpcErrorKeepsCodeAndId)
{
    JipServiceFilter filter(16384, MakeRegistry());

    const std::string responseText = RunFilter(filter, R"({"jsonrpc":"2.0","method":"rpcerror","id":9})");
    qor_pp_assert_that(IsErrorResponse(responseText, -32602, false)).isTrue();

    auto parsed = DecodeResponse(responseText);
    qor_pp_assert_that(parsed.IsNotNull()).isTrue();
    if(parsed.IsNull()) return;
    auto object = dynamic_cast<jsonmodel::Object*>(parsed->GetValue()->GetValue().operator->());
    qor_pp_assert_that(object != nullptr).isTrue();
    if(object == nullptr) return;
    jsonmodel::Value* idValue = FindMember(*object, "id");
    auto idNumber = idValue != nullptr ? dynamic_cast<jsonmodel::Number*>(idValue->GetValue().operator->()) : nullptr;
    qor_pp_assert_that(idNumber != nullptr && static_cast<int>(idNumber->GetValue()) == 9).isTrue();
}

qor_pp_test_suite_case(JipDispatchSuite, handlerStdExceptionGivesMinus32603)
{
    JipServiceFilter filter(16384, MakeRegistry());

    const std::string responseText = RunFilter(filter, R"({"jsonrpc":"2.0","method":"stderror","id":3})");
    qor_pp_assert_that(IsErrorResponse(responseText, -32603, false)).isTrue();
}

qor_pp_test_suite_case(JipDispatchSuite, malformedBytesGiveMinus32700AndClose)
{
    JipServiceFilter filter(16384, MakeRegistry());

    const std::string responseText = RunFilter(filter, R"({"jsonrpc":)");
    qor_pp_assert_that(IsErrorResponse(responseText, -32700, true)).isTrue();
    qor_pp_assert_that(filter.KeepAlive()).isFalse();
}
