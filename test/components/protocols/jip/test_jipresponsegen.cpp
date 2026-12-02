// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/test/test.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"

#include <string>
#include <cstring>
#include <exception>

#include "src/components/protocols/jip/jipservicefilter.h"
#include "src/components/protocols/jip/jipmethodregistry.h"

#include "../../formats/json/jsoncompare.h"
#include "src/components/data/formats/json/model/object.h"
#include "src/components/data/formats/json/model/member.h"
#include "src/components/data/formats/json/model/string.h"
#include "src/components/data/formats/json/model/number.h"
#include "src/components/data/formats/json/model/_null.h"

using namespace qor;
using namespace qor::components::protocols::jip;

struct JipResponseGenSuite{};

static void AppendMember(qor::ref_of<qor::data::model::json::Object>::type object,
                         const char* name,
                         const qor::polymorphic<qor::data::model::json::ValueModel>& value);

//The dispatch sibling made a null registry answer -32601, so this test
//registers its own echo handler: result is the request's params verbatim
//and id is copied from the request.
class TestEchoHandler : public IJipHandler
{
public:

    virtual void Handle(ref_of<JipRequest>::type Request, ref_of<JipResponse>::type Response) override
    {
        namespace jsonmodel = qor::data::model::json;

        ref_of<jsonmodel::Object>::type responseObject = new_ref<jsonmodel::Object>();

        jsonmodel::String version;
        version.SetValue("2.0");
        AppendMember(responseObject, "jsonrpc", qor::polymorphic<jsonmodel::ValueModel>(version));

        jsonmodel::Value* paramsValue = nullptr;
        jsonmodel::Value* idValue = nullptr;
        auto requestValue = Request->GetValue();
        if(requestValue.IsNotNull())
        {
            auto requestObject = dynamic_cast<jsonmodel::Object*>(requestValue->GetValue().operator->());
            if(requestObject != nullptr)
            {
                for(auto& member : requestObject->m_members)
                {
                    if(member->GetName() == "params") paramsValue = &member->GetValue();
                    else if(member->GetName() == "id") idValue = &member->GetValue();
                }
            }
        }

        if(paramsValue != nullptr)
        {
            AppendMember(responseObject, "result", paramsValue->GetValue());
        }
        else
        {
            jsonmodel::_Null nullValue;
            AppendMember(responseObject, "result", qor::polymorphic<jsonmodel::ValueModel>(nullValue));
        }

        if(idValue != nullptr)
        {
            AppendMember(responseObject, "id", idValue->GetValue());
        }

        ref_of<jsonmodel::Value>::type responseValue = new_ref<jsonmodel::Value>();
        responseValue->SetValue(qor::polymorphic<jsonmodel::ValueModel>(*responseObject));
        Response->SetValue(responseValue);
    }
};

//Drive the filter the way the pipeline does: write the request bytes into the
//filter's source side, acknowledge them (which parses and generates the
//response), then read whatever the filter placed in its sink side, draining
//any streamed remainder through the pending-output hooks.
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

static void AppendMember(qor::ref_of<qor::data::model::json::Object>::type object,
                         const char* name,
                         const qor::polymorphic<qor::data::model::json::ValueModel>& value)
{
    qor::ref_of<qor::data::model::json::Member>::type member = qor::new_ref<qor::data::model::json::Member>();
    member->SetName(name);
    member->GetValue().SetValue(value);
    object->m_members.push_back(member);
}

qor_pp_test_suite_case(JipResponseGenSuite, generatesEchoResponseForRequest)
{
    ref_of<JipMethodRegistry>::type registry = new_ref<JipMethodRegistry>();
    registry->AddMethod("echo", new_ref<TestEchoHandler>());
    JipServiceFilter filter(16384, registry);

    const std::string requestText = R"({"jsonrpc":"2.0","method":"echo","params":{"a":1},"id":7})";
    const std::string responseText = RunFilter(filter, requestText);

    qor_pp_assert_that(!responseText.empty()).isTrue();
    if(responseText.empty()) return;

    //Decode the generated bytes with the same parse path the server uses, so
    //the assertion is a generate -> parse round trip over the model.
    JipServiceFilter decoder;
    size_t itemCount = responseText.size();
    byte* space = decoder.WriteRequest(itemCount);
    qor_pp_assert_that(space != nullptr).isTrue();
    if(space == nullptr) return;
    memcpy(space, responseText.data(), itemCount);
    decoder.WriteAcknowledge(itemCount);

    auto parsed = decoder.GetLastRequest();
    qor_pp_assert_that(parsed.IsNotNull()).isTrue();
    if(parsed.IsNull()) return;
    auto model = parsed->GetValue();
    qor_pp_assert_that(model.IsNotNull()).isTrue();
    if(model.IsNull()) return;

    //The interim echo semantics: result is the request's params verbatim and
    //id is copied from the request.
    namespace jsonmodel = qor::data::model::json;

    qor::ref_of<jsonmodel::Object>::type result = qor::new_ref<jsonmodel::Object>();
    {
        jsonmodel::Number aNumber;
        aNumber.SetValue(1.0);
        AppendMember(result, "a", qor::polymorphic<jsonmodel::ValueModel>(aNumber));
    }

    qor::ref_of<jsonmodel::Object>::type expectedObject = qor::new_ref<jsonmodel::Object>();

    jsonmodel::String jsonrpc;
    jsonrpc.SetValue("2.0");
    AppendMember(expectedObject, "jsonrpc", qor::polymorphic<jsonmodel::ValueModel>(jsonrpc));

    AppendMember(expectedObject, "result", qor::polymorphic<jsonmodel::ValueModel>(*result));

    jsonmodel::Number id;
    id.SetValue(7.0);
    AppendMember(expectedObject, "id", qor::polymorphic<jsonmodel::ValueModel>(id));

    qor::ref_of<jsonmodel::Value>::type expectedValue = qor::new_ref<jsonmodel::Value>();
    expectedValue->SetValue(qor::polymorphic<jsonmodel::ValueModel>(*expectedObject));

    qor_pp_assert_that(CompareValue(model.operator->(), expectedValue.operator->())).isTrue();
}
