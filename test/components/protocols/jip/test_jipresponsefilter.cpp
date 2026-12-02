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

#include "src/components/protocols/jip/jipresponsefilter.h"

#include "../../formats/json/jsoncompare.h"
#include "src/components/data/formats/json/model/object.h"
#include "src/components/data/formats/json/model/member.h"
#include "src/components/data/formats/json/model/string.h"
#include "src/components/data/formats/json/model/number.h"

using namespace qor;
using namespace qor::components::protocols::jip;

struct JipResponseFilterSuite{};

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

//Build the expected model for {"jsonrpc":"2.0","result":<result>,"id":<id>}
//with a numeric result, in parse order.
static qor::ref_of<qor::data::model::json::Value>::type MakeNumericResultResponse(double result, double id)
{
    namespace jsonmodel = qor::data::model::json;

    qor::ref_of<jsonmodel::Object>::type expectedObject = qor::new_ref<jsonmodel::Object>();

    jsonmodel::String jsonrpc;
    jsonrpc.SetValue("2.0");
    AppendMember(expectedObject, "jsonrpc", qor::polymorphic<jsonmodel::ValueModel>(jsonrpc));

    jsonmodel::Number resultNumber;
    resultNumber.SetValue(result);
    AppendMember(expectedObject, "result", qor::polymorphic<jsonmodel::ValueModel>(resultNumber));

    jsonmodel::Number idNumber;
    idNumber.SetValue(id);
    AppendMember(expectedObject, "id", qor::polymorphic<jsonmodel::ValueModel>(idNumber));

    qor::ref_of<jsonmodel::Value>::type expectedValue = qor::new_ref<jsonmodel::Value>();
    expectedValue->SetValue(qor::polymorphic<jsonmodel::ValueModel>(*expectedObject));
    return expectedValue;
}

qor_pp_test_suite_case(JipResponseFilterSuite, parsesOneResponseIntoTheModel)
{
    JipResponseFilter filter;

    const std::string responseText = R"({"jsonrpc":"2.0","result":{"a":1},"id":7})";

    //Feed the bytes as the client pipeline would: write into the filter's
    //source buffer, then acknowledge to run the filter.
    size_t itemCount = responseText.size();
    byte* space = filter.WriteRequest(itemCount);
    qor_pp_assert_that(space != nullptr).isTrue();
    if(space == nullptr) return;
    memcpy(space, responseText.data(), itemCount);
    filter.WriteAcknowledge(itemCount);

    qor_pp_assert_that(filter.IsComplete()).isTrue();

    auto response = filter.GetLastResponse();
    qor_pp_assert_that(response.IsNotNull()).isTrue();
    if(response.IsNull()) return;

    auto model = response->GetValue();
    qor_pp_assert_that(model.IsNotNull()).isTrue();
    if(model.IsNull()) return;

    //The expected model for the same text, built in parse order and compared
    //with the jsoncompare helpers.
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

    //The filter forwards the wire bytes to the sink unchanged, so a caller
    //pipeline still sees the response on the stream.
    size_t sinkCount = responseText.size();
    byte* forwarded = filter.ReadRequest(sinkCount);
    qor_pp_assert_that(forwarded != nullptr).isTrue();
    qor_pp_assert_that(sinkCount == responseText.size()).isTrue();
    if(forwarded != nullptr && sinkCount == responseText.size())
    {
        qor_pp_assert_that(memcmp(forwarded, responseText.data(), sinkCount) == 0).isTrue();
    }
    filter.ReadAcknowledge(sinkCount);
}

qor_pp_test_suite_case(JipResponseFilterSuite, reArmsForSuccessiveResponses)
{
    JipResponseFilter filter;

    const std::string firstText = R"({"jsonrpc":"2.0","result":1,"id":1})";
    const std::string secondText = R"({"jsonrpc":"2.0","result":2,"id":2})";

    size_t itemCount = firstText.size();
    byte* space = filter.WriteRequest(itemCount);
    qor_pp_assert_that(space != nullptr).isTrue();
    if(space == nullptr) return;
    memcpy(space, firstText.data(), itemCount);
    filter.WriteAcknowledge(itemCount);

    qor_pp_assert_that(filter.IsComplete()).isTrue();
    auto first = filter.GetLastResponse();
    qor_pp_assert_that(first.IsNotNull()).isTrue();
    if(first.IsNull()) return;

    //A second response on the same connection: the re-arm must parse it and
    //replace the first.
    itemCount = secondText.size();
    space = filter.WriteRequest(itemCount);
    qor_pp_assert_that(space != nullptr).isTrue();
    if(space == nullptr) return;
    memcpy(space, secondText.data(), itemCount);
    filter.WriteAcknowledge(itemCount);

    auto second = filter.GetLastResponse();
    qor_pp_assert_that(second.IsNotNull()).isTrue();
    if(second.IsNull()) return;

    qor_pp_assert_that(second.operator->() != first.operator->()).isTrue();

    auto expectedSecond = MakeNumericResultResponse(2.0, 2.0);
    auto expectedFirst = MakeNumericResultResponse(1.0, 1.0);

    qor_pp_assert_that(CompareValue(second->GetValue().operator->(), expectedSecond.operator->())).isTrue();
    qor_pp_assert_that(CompareValue(second->GetValue().operator->(), expectedFirst.operator->())).isFalse();
}
