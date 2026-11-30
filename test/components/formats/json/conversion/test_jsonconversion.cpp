// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>
#include <utility>

#include "src/qor/memory/reference/newref.h"
#include "src/qor/property/property.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/error/handler.h"
#include "src/components/data/formats/json/conversion/conversion.h"
#include "src/components/data/formats/json/model/array.h"
#include "src/components/data/formats/json/model/member.h"
#include "src/components/data/formats/json/model/number.h"
#include "src/components/data/formats/json/model/object.h"
#include "src/components/data/formats/json/model/string.h"
#include "src/components/data/formats/json/model/value.h"
#include "src/components/data/formats/json/model/_false.h"
#include "src/components/data/formats/json/model/_null.h"
#include "src/components/data/formats/json/model/_true.h"

namespace qor {

    //Unresolved warnings escalate to continuable then serious and throw, and an
    //unresolved continuable escalates to serious and throws, so tests that
    //deliberately raise them install a scoped handler that resolves and counts.
    class CountWarnings : public IssueHandler<Warning>
    {
    public:
        int count = 0;
        virtual bool Handle(const Warning&) override { ++count; return true; }
    };

    class CountContinuables : public IssueHandler<Continuable>
    {
    public:
        int count = 0;
        virtual bool Handle(const Continuable&) override { ++count; return true; }
    };

    namespace jsonmodel = qor::data::model::json;

    qor_pp_test_case(jsonConversionNullValueCanBePropertyConverted)
    {
        qor::data::model::json::Value value;

        qor_pp_assert_that(qor::data::model::json::canBePropertyConverted(value)).isTrue();
    }

    qor_pp_test_case(jsonConversionTrueValueCanBePropertyConverted)
    {
        qor::data::model::json::_True trueModel;
        qor::data::model::json::Value value;
        value.SetValue(polymorphic<qor::data::model::json::ValueModel>(trueModel));

        qor_pp_assert_that(qor::data::model::json::canBePropertyConverted(value)).isTrue();
    }

    qor_pp_test_case(jsonConversionFalseValueCanBePropertyConverted)
    {
        qor::data::model::json::_False falseModel;
        qor::data::model::json::Value value;
        value.SetValue(polymorphic<qor::data::model::json::ValueModel>(falseModel));

        qor_pp_assert_that(qor::data::model::json::canBePropertyConverted(value)).isTrue();
    }

    qor_pp_test_case(jsonConversionNumberValueCanBePropertyConverted)
    {
        qor::data::model::json::Number number;
        number.SetValue(1.0);

        qor::data::model::json::Value value;
        value.SetValue(polymorphic<qor::data::model::json::ValueModel>(number));

        qor_pp_assert_that(qor::data::model::json::canBePropertyConverted(value)).isTrue();
    }

    qor_pp_test_case(jsonConversionStringValueCanBePropertyConverted)
    {
        qor::data::model::json::String text;
        text.SetValue("hi");

        qor::data::model::json::Value value;
        value.SetValue(polymorphic<qor::data::model::json::ValueModel>(text));

        qor_pp_assert_that(qor::data::model::json::canBePropertyConverted(value)).isTrue();
    }

    qor_pp_test_case(jsonConversionArrayCanBePropertyConverted)
    {
        qor::data::model::json::Array array;
        array.m_values.push_back(new_ref<qor::data::model::json::Value>());

        qor::data::model::json::Value value;
        value.SetValue(polymorphic<qor::data::model::json::ValueModel>(array));

        qor_pp_assert_that(qor::data::model::json::canBePropertyConverted(value)).isTrue();
    }

    qor_pp_test_case(jsonConversionObjectCanBePropertyConverted)
    {
        qor::data::model::json::Object object;
        auto member = new_ref<qor::data::model::json::Member>();
        member->SetName("a");
        object.m_members.push_back(member);

        qor::data::model::json::Value value;
        value.SetValue(polymorphic<qor::data::model::json::ValueModel>(object));

        qor_pp_assert_that(qor::data::model::json::canBePropertyConverted(value)).isTrue();
    }

    qor_pp_test_case(jsonConversionDuplicateMemberNamesCannotBePropertyConverted)
    {
        qor::data::model::json::Object object;
        auto first = new_ref<qor::data::model::json::Member>();
        auto second = new_ref<qor::data::model::json::Member>();
        first->SetName("a");
        second->SetName("a");
        object.m_members.push_back(first);
        object.m_members.push_back(second);

        qor::data::model::json::Value value;
        value.SetValue(polymorphic<qor::data::model::json::ValueModel>(object));

        qor_pp_assert_that(qor::data::model::json::canBePropertyConverted(value)).isFalse();
    }

    qor_pp_test_case(jsonConversionNullArrayElementCannotBePropertyConverted)
    {
        qor::data::model::json::Array array;
        array.m_values.push_back(ref_of<qor::data::model::json::Value>::type());

        qor::data::model::json::Value value;
        value.SetValue(polymorphic<qor::data::model::json::ValueModel>(array));

        qor_pp_assert_that(qor::data::model::json::canBePropertyConverted(value)).isFalse();
    }

    qor_pp_test_case(jsonConversionNullObjectMemberCannotBePropertyConverted)
    {
        qor::data::model::json::Object object;
        object.m_members.push_back(ref_of<qor::data::model::json::Member>::type());

        qor::data::model::json::Value value;
        value.SetValue(polymorphic<qor::data::model::json::ValueModel>(object));

        qor_pp_assert_that(qor::data::model::json::canBePropertyConverted(value)).isFalse();
    }

    qor_pp_test_case(jsonConversionValuelessModelCannotBePropertyConverted)
    {
        qor::data::model::json::Number number;
        number.SetValue(1.0);

        qor::data::model::json::Value value;
        value.SetValue(polymorphic<qor::data::model::json::ValueModel>(number));
        auto model = std::move(value.GetValue());

        qor_pp_assert_that(qor::data::model::json::canBePropertyConverted(value)).isFalse();
    }

    qor_pp_test_case(jsonConversionTooDeepCannotBePropertyConverted)
    {
        qor::data::model::json::Value value;

        for (std::size_t level = 0; level <= qor::data::model::json::MaxConversionDepth; ++level)
        {
            qor::data::model::json::Array array;
            auto element = new_ref<qor::data::model::json::Value>();
            element->SetValue(value.GetValue());
            array.m_values.push_back(element);
            value.SetValue(polymorphic<qor::data::model::json::ValueModel>(array));
        }

        qor_pp_assert_that(qor::data::model::json::canBePropertyConverted(value)).isFalse();
    }

    qor_pp_test_case(jsonConversionNullPropertyCanBeJSONConverted)
    {
        qor::Property property(PropertyName("Null"));
        property.SetNull();

        qor_pp_assert_that(qor::data::model::json::canBeJSONConverted(property)).isTrue();
    }

    qor_pp_test_case(jsonConversionBoolPropertyCanBeJSONConverted)
    {
        qor::Property property(PropertyName("Bool"));
        property.Set(true);

        qor_pp_assert_that(qor::data::model::json::canBeJSONConverted(property)).isTrue();
    }

    qor_pp_test_case(jsonConversionDoublePropertyCanBeJSONConverted)
    {
        qor::Property property(PropertyName("Double"));
        property.Set(1.0);

        qor_pp_assert_that(qor::data::model::json::canBeJSONConverted(property)).isTrue();
    }

    qor_pp_test_case(jsonConversionStringPropertyCanBeJSONConverted)
    {
        qor::Property property(PropertyName("String"));
        property.Set(std::string("hi"));

        qor_pp_assert_that(qor::data::model::json::canBeJSONConverted(property)).isTrue();
    }

    qor_pp_test_case(jsonConversionIntPropertyCannotBeJSONConverted)
    {
        qor::Property property(PropertyName("Int"));
        property.Set(1);

        qor_pp_assert_that(qor::data::model::json::canBeJSONConverted(property)).isFalse();
    }

    qor_pp_test_case(jsonConversionVectorPropertyCanBeJSONConverted)
    {
        PropertyVector fields;
        Property child(PropertyName("Child"));
        child.Set(1.0);
        fields.push_back(std::move(child));

        Property parent(PropertyName("Parent"));
        parent.Set(std::move(fields));

        qor_pp_assert_that(qor::data::model::json::canBeJSONConverted(parent)).isTrue();
    }

    qor_pp_test_case(jsonConversionMapPropertyCanBeJSONConverted)
    {
        PropertyMap entries;
        Property child(PropertyName("Child"));
        child.Set(std::string("hi"));
        entries.emplace(child.GetName(), child);

        Property parent(PropertyName("Parent"));
        parent.Set(entries);

        qor_pp_assert_that(qor::data::model::json::canBeJSONConverted(parent)).isTrue();
    }

    qor_pp_test_case(jsonConversionNestedPropertyCanBeJSONConverted)
    {
        Property inner(PropertyName("Inner"));
        inner.Set(false);

        Property outer(PropertyName("Outer"));
        outer.Set(inner);

        qor_pp_assert_that(qor::data::model::json::canBeJSONConverted(outer)).isTrue();
    }

    qor_pp_test_case(jsonConversionTooDeepCannotBeJSONConverted)
    {
        Property current(PropertyName("Leaf"));
        current.SetNull();

        for (std::size_t level = 0; level <= qor::data::model::json::MaxConversionDepth; ++level)
        {
            Property parent(PropertyName("Level"));
            PropertyVector fields;
            fields.push_back(std::move(current));
            parent.Set(std::move(fields));
            current = std::move(parent);
        }

        qor_pp_assert_that(qor::data::model::json::canBeJSONConverted(current)).isFalse();
    }

    qor_pp_test_case(jsonConversionFromPropertyNullBecomesJSONNull)
    {
        qor::Property property(PropertyName("Null"));
        property.SetNull();

        auto value = jsonmodel::Value::FromProperty(property);

        qor_pp_assert_that(value->GetType() == jsonmodel::ValueType::_null).isTrue();
    }

    qor_pp_test_case(jsonConversionFromPropertyTrueBecomesJSONTrue)
    {
        qor::Property property(PropertyName("Bool"));
        property.Set(true);

        auto value = jsonmodel::Value::FromProperty(property);

        qor_pp_assert_that(value->GetType() == jsonmodel::ValueType::_true).isTrue();
    }

    qor_pp_test_case(jsonConversionFromPropertyFalseBecomesJSONFalse)
    {
        qor::Property property(PropertyName("Bool"));
        property.Set(false);

        auto value = jsonmodel::Value::FromProperty(property);

        qor_pp_assert_that(value->GetType() == jsonmodel::ValueType::_false).isTrue();
    }

    qor_pp_test_case(jsonConversionFromPropertyDoubleBecomesJSONNumber)
    {
        qor::Property property(PropertyName("Double"));
        property.Set(2.5);

        auto value = jsonmodel::Value::FromProperty(property);

        jsonmodel::Number* number = dynamic_cast<jsonmodel::Number*>(value->GetValue().operator->());
        qor_pp_assert_that(number != nullptr && number->GetValue() == 2.5).isTrue();
    }

    qor_pp_test_case(jsonConversionFromPropertyStringBecomesJSONString)
    {
        qor::Property property(PropertyName("String"));
        property.Set(std::string("hi"));

        auto value = jsonmodel::Value::FromProperty(property);

        jsonmodel::String* text = dynamic_cast<jsonmodel::String*>(value->GetValue().operator->());
        qor_pp_assert_that(text != nullptr && text->GetValue() == "hi").isTrue();
    }

    qor_pp_test_case(jsonConversionFromPropertyVectorBecomesJSONArray)
    {
        PropertyVector fields;
        Property first(PropertyName("First"));
        first.Set(1.0);
        Property second(PropertyName("Second"));
        second.Set(std::string("hi"));
        fields.push_back(std::move(first));
        fields.push_back(std::move(second));

        qor::Property parent(PropertyName("Parent"));
        parent.Set(std::move(fields));

        auto value = jsonmodel::Value::FromProperty(parent);

        jsonmodel::Array* array = dynamic_cast<jsonmodel::Array*>(value->GetValue().operator->());
        qor_pp_assert_that(array != nullptr && array->m_values.size() == 2).isTrue();
        qor_pp_assert_that(array->m_values[0]->GetType() == jsonmodel::ValueType::number).isTrue();
        qor_pp_assert_that(array->m_values[1]->GetType() == jsonmodel::ValueType::string).isTrue();
    }

    qor_pp_test_case(jsonConversionFromPropertyMapBecomesJSONObject)
    {
        PropertyMap entries;
        Property child(PropertyName("Child"));
        child.Set(std::string("hi"));
        entries.emplace(child.GetName(), child);

        qor::Property parent(PropertyName("Parent"));
        parent.Set(entries);

        auto value = jsonmodel::Value::FromProperty(parent);

        jsonmodel::Object* object = dynamic_cast<jsonmodel::Object*>(value->GetValue().operator->());
        qor_pp_assert_that(object != nullptr && object->m_members.size() == 1).isTrue();
        qor_pp_assert_that(object->m_members[0]->GetName() == "Child").isTrue();
        qor_pp_assert_that(object->m_members[0]->GetValue().GetType() == jsonmodel::ValueType::string).isTrue();
    }

    qor_pp_test_case(jsonConversionFromPropertyNestedBecomesSingleMemberObject)
    {
        qor::Property inner(PropertyName("Inner"));
        inner.Set(1.0);

        qor::Property outer(PropertyName("Outer"));
        outer.Set(inner);

        auto value = jsonmodel::Value::FromProperty(outer);

        jsonmodel::Object* object = dynamic_cast<jsonmodel::Object*>(value->GetValue().operator->());
        qor_pp_assert_that(object != nullptr && object->m_members.size() == 1).isTrue();
        qor_pp_assert_that(object->m_members[0]->GetName() == "Inner").isTrue();
        qor_pp_assert_that(object->m_members[0]->GetValue().GetType() == jsonmodel::ValueType::number).isTrue();
    }

    qor_pp_test_case(jsonConversionFromPropertyFullyConvertibleRaisesNoWarning)
    {
        PropertyVector fields;
        Property child(PropertyName("Child"));
        child.Set(1.0);
        fields.push_back(std::move(child));

        qor::Property parent(PropertyName("Parent"));
        parent.Set(std::move(fields));

        CountWarnings warnings;
        auto value = jsonmodel::Value::FromProperty(parent);

        qor_pp_assert_that(warnings.count == 0).isTrue();
        qor_pp_assert_that(value->GetType() == jsonmodel::ValueType::array).isTrue();
    }

    qor_pp_test_case(jsonConversionFromPropertyUnsupportedScalarRaisesContinuable)
    {
        qor::Property property(PropertyName("Int"));
        property.Set(1);

        CountContinuables continuables;
        auto value = jsonmodel::Value::FromProperty(property);

        qor_pp_assert_that(continuables.count >= 1).isTrue();
        qor_pp_assert_that(value->GetType() == jsonmodel::ValueType::_null).isTrue();
    }

    qor_pp_test_case(jsonConversionFromPropertyPartialVectorRaisesWarning)
    {
        PropertyVector fields;
        Property good(PropertyName("Good"));
        good.Set(1.0);
        Property bad(PropertyName("Bad"));
        bad.Set(1);
        fields.push_back(std::move(good));
        fields.push_back(std::move(bad));

        qor::Property parent(PropertyName("Parent"));
        parent.Set(std::move(fields));

        CountWarnings warnings;
        auto value = jsonmodel::Value::FromProperty(parent);

        qor_pp_assert_that(warnings.count >= 1).isTrue();
        jsonmodel::Array* array = dynamic_cast<jsonmodel::Array*>(value->GetValue().operator->());
        qor_pp_assert_that(array != nullptr && array->m_values.size() == 2).isTrue();
        qor_pp_assert_that(array->m_values[0]->GetType() == jsonmodel::ValueType::number).isTrue();
        qor_pp_assert_that(array->m_values[1]->GetType() == jsonmodel::ValueType::_null).isTrue();
    }

    qor_pp_test_case(jsonConversionFromPropertyPartialMapRaisesWarning)
    {
        PropertyMap entries;
        Property child(PropertyName("Child"));
        child.Set(1);
        entries.emplace(child.GetName(), child);

        qor::Property parent(PropertyName("Parent"));
        parent.Set(entries);

        CountWarnings warnings;
        auto value = jsonmodel::Value::FromProperty(parent);

        qor_pp_assert_that(warnings.count >= 1).isTrue();
        jsonmodel::Object* object = dynamic_cast<jsonmodel::Object*>(value->GetValue().operator->());
        qor_pp_assert_that(object != nullptr && object->m_members.size() == 1).isTrue();
        qor_pp_assert_that(object->m_members[0]->GetValue().GetType() == jsonmodel::ValueType::_null).isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyNullBecomesNullProperty)
    {
        jsonmodel::Value value;

        auto property = value.ToProperty();

        qor_pp_assert_that(property->GetType() == PVT::Null).isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyTrueBecomesBoolProperty)
    {
        jsonmodel::_True trueModel;
        jsonmodel::Value value;
        value.SetValue(polymorphic<jsonmodel::ValueModel>(trueModel));

        auto property = value.ToProperty();

        qor_pp_assert_that(property->GetType() == PVT::Value).isTrue();
        qor_pp_assert_that(property->CheckValueType<bool>() && property->Get<bool>()).isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyFalseBecomesBoolProperty)
    {
        jsonmodel::_False falseModel;
        jsonmodel::Value value;
        value.SetValue(polymorphic<jsonmodel::ValueModel>(falseModel));

        auto property = value.ToProperty();

        qor_pp_assert_that(property->GetType() == PVT::Value).isTrue();
        qor_pp_assert_that(property->CheckValueType<bool>() && !property->Get<bool>()).isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyNumberBecomesDoubleProperty)
    {
        jsonmodel::Number number;
        number.SetValue(2.5);

        jsonmodel::Value value;
        value.SetValue(polymorphic<jsonmodel::ValueModel>(number));

        auto property = value.ToProperty();

        qor_pp_assert_that(property->CheckValueType<double>() && property->Get<double>() == 2.5).isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyStringBecomesStringProperty)
    {
        jsonmodel::String text;
        text.SetValue("hi");

        jsonmodel::Value value;
        value.SetValue(polymorphic<jsonmodel::ValueModel>(text));

        auto property = value.ToProperty();

        qor_pp_assert_that(property->CheckValueType<std::string>() && property->Get<std::string>() == "hi").isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyArrayBecomesVectorProperty)
    {
        jsonmodel::Array array;
        auto first = new_ref<jsonmodel::Value>();
        jsonmodel::Number number;
        number.SetValue(1.0);
        first->SetValue(polymorphic<jsonmodel::ValueModel>(number));
        auto second = new_ref<jsonmodel::Value>();
        jsonmodel::String text;
        text.SetValue("hi");
        second->SetValue(polymorphic<jsonmodel::ValueModel>(text));
        array.m_values.push_back(first);
        array.m_values.push_back(second);

        jsonmodel::Value value;
        value.SetValue(polymorphic<jsonmodel::ValueModel>(array));

        auto property = value.ToProperty();

        qor_pp_assert_that(property->IsVector()).isTrue();
        PropertyVector elements = property->GetVector();
        qor_pp_assert_that(elements.size() == 2).isTrue();
        qor_pp_assert_that(elements[0].CheckValueType<double>() && elements[0].Get<double>() == 1.0).isTrue();
        qor_pp_assert_that(elements[1].CheckValueType<std::string>() && elements[1].Get<std::string>() == "hi").isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyObjectBecomesMapProperty)
    {
        jsonmodel::Object object;
        auto member = new_ref<jsonmodel::Member>();
        member->SetName("Child");
        jsonmodel::String text;
        text.SetValue("hi");
        member->GetValue().SetValue(polymorphic<jsonmodel::ValueModel>(text));
        auto other = new_ref<jsonmodel::Member>();
        other->SetName("Other");
        jsonmodel::Number number;
        number.SetValue(1.0);
        other->GetValue().SetValue(polymorphic<jsonmodel::ValueModel>(number));
        object.m_members.push_back(member);
        object.m_members.push_back(other);

        jsonmodel::Value value;
        value.SetValue(polymorphic<jsonmodel::ValueModel>(object));

        auto property = value.ToProperty();

        qor_pp_assert_that(property->IsMap()).isTrue();
        PropertyMap entries = property->GetMap();
        auto it = entries.find(PropertyName("Child"));
        qor_pp_assert_that(it != entries.end() && it->second.CheckValueType<std::string>() && it->second.Get<std::string>() == "hi").isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertySingleMemberObjectBecomesNestedProperty)
    {
        jsonmodel::Object object;
        auto member = new_ref<jsonmodel::Member>();
        member->SetName("Inner");
        jsonmodel::Number number;
        number.SetValue(1.0);
        member->GetValue().SetValue(polymorphic<jsonmodel::ValueModel>(number));
        object.m_members.push_back(member);

        jsonmodel::Value value;
        value.SetValue(polymorphic<jsonmodel::ValueModel>(object));

        auto property = value.ToProperty();

        qor_pp_assert_that(property->IsProperty()).isTrue();
        const qor::Property* nested = property->GetProperty();
        qor_pp_assert_that(nested != nullptr && nested->GetName() == "Inner").isTrue();
        qor_pp_assert_that(nested != nullptr && nested->CheckValueType<double>() && nested->Get<double>() == 1.0).isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyFullyConvertibleRaisesNoWarning)
    {
        jsonmodel::Object object;
        auto member = new_ref<jsonmodel::Member>();
        member->SetName("Child");
        jsonmodel::Number number;
        number.SetValue(1.0);
        member->GetValue().SetValue(polymorphic<jsonmodel::ValueModel>(number));
        auto other = new_ref<jsonmodel::Member>();
        other->SetName("Other");
        jsonmodel::String text;
        text.SetValue("hi");
        other->GetValue().SetValue(polymorphic<jsonmodel::ValueModel>(text));
        object.m_members.push_back(member);
        object.m_members.push_back(other);

        jsonmodel::Value value;
        value.SetValue(polymorphic<jsonmodel::ValueModel>(object));

        CountWarnings warnings;
        auto property = value.ToProperty();

        qor_pp_assert_that(warnings.count == 0).isTrue();
        qor_pp_assert_that(property->IsMap()).isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyValuelessModelRaisesContinuable)
    {
        jsonmodel::Number number;
        number.SetValue(1.0);

        jsonmodel::Value value;
        value.SetValue(polymorphic<jsonmodel::ValueModel>(number));
        auto model = std::move(value.GetValue());

        CountContinuables continuables;
        auto property = value.ToProperty();

        qor_pp_assert_that(continuables.count >= 1).isTrue();
        qor_pp_assert_that(property->GetType() == PVT::Null).isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyNullArrayElementRaisesWarning)
    {
        jsonmodel::Array array;
        auto good = new_ref<jsonmodel::Value>();
        jsonmodel::Number number;
        number.SetValue(1.0);
        good->SetValue(polymorphic<jsonmodel::ValueModel>(number));
        array.m_values.push_back(good);
        array.m_values.push_back(ref_of<jsonmodel::Value>::type());

        jsonmodel::Value value;
        value.SetValue(polymorphic<jsonmodel::ValueModel>(array));

        CountWarnings warnings;
        auto property = value.ToProperty();

        qor_pp_assert_that(warnings.count >= 1).isTrue();
        qor_pp_assert_that(property->IsVector()).isTrue();
        PropertyVector elements = property->GetVector();
        qor_pp_assert_that(elements.size() == 2).isTrue();
        qor_pp_assert_that(elements[0].CheckValueType<double>()).isTrue();
        qor_pp_assert_that(elements[1].GetType() == PVT::Null).isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyNullObjectMemberRaisesWarning)
    {
        jsonmodel::Object object;
        object.m_members.push_back(ref_of<jsonmodel::Member>::type());

        jsonmodel::Value value;
        value.SetValue(polymorphic<jsonmodel::ValueModel>(object));

        CountWarnings warnings;
        auto property = value.ToProperty();

        qor_pp_assert_that(warnings.count >= 1).isTrue();
        qor_pp_assert_that(property->IsMap()).isTrue();
        PropertyMap entries = property->GetMap();
        qor_pp_assert_that(entries.size() == 1).isTrue();
        qor_pp_assert_that(entries.begin()->second.GetType() == PVT::Null).isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyDuplicateMemberNamesRaisesWarning)
    {
        jsonmodel::Object object;
        auto first = new_ref<jsonmodel::Member>();
        auto second = new_ref<jsonmodel::Member>();
        first->SetName("a");
        second->SetName("a");
        jsonmodel::Number number;
        number.SetValue(1.0);
        first->GetValue().SetValue(polymorphic<jsonmodel::ValueModel>(number));
        jsonmodel::String text;
        text.SetValue("hi");
        second->GetValue().SetValue(polymorphic<jsonmodel::ValueModel>(text));
        object.m_members.push_back(first);
        object.m_members.push_back(second);

        jsonmodel::Value value;
        value.SetValue(polymorphic<jsonmodel::ValueModel>(object));

        CountWarnings warnings;
        auto property = value.ToProperty();

        qor_pp_assert_that(warnings.count >= 1).isTrue();
        qor_pp_assert_that(property->IsMap()).isTrue();
        PropertyMap entries = property->GetMap();
        qor_pp_assert_that(entries.size() == 1).isTrue();
        qor_pp_assert_that(entries.begin()->second.CheckValueType<double>()).isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyPartialArrayRaisesWarning)
    {
        jsonmodel::Array array;
        auto good = new_ref<jsonmodel::Value>();
        jsonmodel::Number number;
        number.SetValue(1.0);
        good->SetValue(polymorphic<jsonmodel::ValueModel>(number));
        auto bad = new_ref<jsonmodel::Value>();
        jsonmodel::String text;
        text.SetValue("hi");
        bad->SetValue(polymorphic<jsonmodel::ValueModel>(text));
        auto model = std::move(bad->GetValue());
        array.m_values.push_back(good);
        array.m_values.push_back(bad);

        jsonmodel::Value value;
        value.SetValue(polymorphic<jsonmodel::ValueModel>(array));

        CountWarnings warnings;
        auto property = value.ToProperty();

        qor_pp_assert_that(warnings.count >= 1).isTrue();
        qor_pp_assert_that(property->IsVector()).isTrue();
        PropertyVector elements = property->GetVector();
        qor_pp_assert_that(elements.size() == 2).isTrue();
        qor_pp_assert_that(elements[0].CheckValueType<double>()).isTrue();
        qor_pp_assert_that(elements[1].GetType() == PVT::Null).isTrue();
    }

    qor_pp_test_case(jsonConversionToPropertyTooDeepRaisesWarning)
    {
        jsonmodel::Value value;

        for (std::size_t level = 0; level <= qor::data::model::json::MaxConversionDepth; ++level)
        {
            jsonmodel::Array array;
            auto element = new_ref<jsonmodel::Value>();
            element->SetValue(value.GetValue());
            array.m_values.push_back(element);
            value.SetValue(polymorphic<jsonmodel::ValueModel>(array));
        }

        CountWarnings warnings;
        auto property = value.ToProperty();

        qor_pp_assert_that(warnings.count >= 1).isTrue();
        qor_pp_assert_that(property->IsVector()).isTrue();
    }

    qor_pp_test_case(jsonConversionPropertyJSONPropertyRoundTripPreservesShape)
    {
        PropertyMap entries;
        Property first(PropertyName("First"));
        first.Set(std::string("hi"));
        Property second(PropertyName("Second"));
        second.Set(2.5);
        entries.emplace(first.GetName(), first);
        entries.emplace(second.GetName(), second);

        qor::Property parent(PropertyName("Parent"));
        parent.Set(entries);

        auto value = jsonmodel::Value::FromProperty(parent);
        auto rebuilt = value->ToProperty();

        qor_pp_assert_that(rebuilt->IsMap()).isTrue();
        PropertyMap rebuiltEntries = rebuilt->GetMap();
        auto it = rebuiltEntries.find(PropertyName("First"));
        qor_pp_assert_that(it != rebuiltEntries.end() && it->second.CheckValueType<std::string>() && it->second.Get<std::string>() == "hi").isTrue();
        auto it2 = rebuiltEntries.find(PropertyName("Second"));
        qor_pp_assert_that(it2 != rebuiltEntries.end() && it2->second.CheckValueType<double>() && it2->second.Get<double>() == 2.5).isTrue();
    }

}//qor
