// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "handlers.h"
#include "src/framework/app/application/builder.h"

#include "src/components/data/formats/json/model/object.h"
#include "src/components/data/formats/json/model/member.h"
#include "src/components/data/formats/json/model/string.h"
#include "src/components/data/formats/json/model/_null.h"

#include "httpserver.h"
#include "httpserverfeature.h"
#include "httpsserverfeature.h"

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

void StopHandler::Handle(ref_of<JipRequest>::type Request, ref_of<JipResponse>::type Response)
{
    //Intended to stop the HTTP and HTTPS server Features
    //answers {"jsonrpc":"2.0","id":<request id>, "result":null}.
    jsonmodel::Value* idValue = nullptr;
    auto requestValue = Request->GetValue();
    if(requestValue.IsNotNull())
    {
        auto requestObject = dynamic_cast<jsonmodel::Object*>(requestValue->GetValue().operator->());
        if(requestObject != nullptr)
        {
            idValue = FindMember(*requestObject, "id");
        }
    }

    ref_of<jsonmodel::Object>::type responseObject = new_ref<jsonmodel::Object>();
    jsonmodel::String version;
    version.SetValue("2.0");
    AppendMember(responseObject, "jsonrpc", polymorphic<jsonmodel::ValueModel>(version));

    if(idValue != nullptr)
    {
        AppendMember(responseObject, "id", idValue->GetValue());
    }
    else
    {
        jsonmodel::_Null nullValue;
        AppendMember(responseObject, "id", polymorphic<jsonmodel::ValueModel>(nullValue));
    }

    auto role = AppBuilder().TheApplication()(qor_shared).GetRole();
    auto httpServer = role(qor_shared).GetFeature<HTTPServer>();
    httpServer(qor_shared).Stop();
    auto httpsServer = role(qor_shared).GetFeature<HTTPSServer>();
    httpsServer(qor_shared).Stop();

    jsonmodel::_Null result;
    AppendMember(responseObject, "result", polymorphic<jsonmodel::ValueModel>(result));

    ref_of<jsonmodel::Value>::type responseValue = new_ref<jsonmodel::Value>();
    responseValue->SetValue(polymorphic<jsonmodel::ValueModel>(*responseObject));
    Response->SetValue(responseValue);
    AppBuilder().TheApplication()(qor_shared).StopWorkflow();
}
