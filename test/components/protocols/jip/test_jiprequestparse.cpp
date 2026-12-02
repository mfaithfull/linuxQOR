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

#include "../../formats/json/jsoncompare.h"
#include "src/components/data/formats/json/model/object.h"
#include "src/components/data/formats/json/model/member.h"
#include "src/components/data/formats/json/model/string.h"
#include "src/components/data/formats/json/model/number.h"

using namespace qor;
using namespace qor::components::protocols::jip;

struct JipRequestParseSuite{};

//Build a model Member whose value is the given concrete model, appended to the
//object, so the expected tree mirrors the parser's construction order.
static void AppendMember(qor::ref_of<qor::data::model::json::Object>::type object,
                         const char* name,
                         const qor::polymorphic<qor::data::model::json::ValueModel>& value)
{
    qor::ref_of<qor::data::model::json::Member>::type member = qor::new_ref<qor::data::model::json::Member>();
    member->SetName(name);
    member->GetValue().SetValue(value);
    object->m_members.push_back(member);
}

qor_pp_test_suite_case(JipRequestParseSuite, parsesOneJsonRpcRequestIntoTheModel)
{
    JipServiceFilter filter;

    const std::string requestText = R"({"jsonrpc":"2.0","method":"echo","params":{"a":1},"id":1})";

    //Feed the bytes as the pipeline would: write into the filter's source
    //buffer, then acknowledge to run the filter.
    size_t itemCount = requestText.size();
    byte* space = filter.WriteRequest(itemCount);
    qor_pp_assert_that(space != nullptr).isTrue();
    if(space == nullptr) return;
    memcpy(space, requestText.data(), itemCount);
    filter.WriteAcknowledge(itemCount);

    auto request = filter.GetLastRequest();
    qor_pp_assert_that(request.IsNotNull()).isTrue();
    if(request.IsNull()) return;

    auto model = request->GetValue();
    qor_pp_assert_that(model.IsNotNull()).isTrue();
    if(model.IsNull()) return;

    //The expected model for the same text, built in parse order and compared
    //with the jsoncompare helpers.
    namespace jsonmodel = qor::data::model::json;

    qor::ref_of<jsonmodel::Object>::type params = qor::new_ref<jsonmodel::Object>();
    {
        jsonmodel::Number aNumber;
        aNumber.SetValue(1.0);
        AppendMember(params, "a", qor::polymorphic<jsonmodel::ValueModel>(aNumber));
    }

    qor::ref_of<jsonmodel::Object>::type expectedObject = qor::new_ref<jsonmodel::Object>();

    jsonmodel::String jsonrpc;
    jsonrpc.SetValue("2.0");
    AppendMember(expectedObject, "jsonrpc", qor::polymorphic<jsonmodel::ValueModel>(jsonrpc));

    jsonmodel::String method;
    method.SetValue("echo");
    AppendMember(expectedObject, "method", qor::polymorphic<jsonmodel::ValueModel>(method));

    AppendMember(expectedObject, "params", qor::polymorphic<jsonmodel::ValueModel>(*params));

    jsonmodel::Number id;
    id.SetValue(1.0);
    AppendMember(expectedObject, "id", qor::polymorphic<jsonmodel::ValueModel>(id));

    qor::ref_of<jsonmodel::Value>::type expectedValue = qor::new_ref<jsonmodel::Value>();
    expectedValue->SetValue(qor::polymorphic<jsonmodel::ValueModel>(*expectedObject));

    qor_pp_assert_that(CompareValue(model.operator->(), expectedValue.operator->())).isTrue();
}
