// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/json/conversion/conversion.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>
#include <unordered_set>

#include "src/components/data/formats/json/conversion/conversion.h"
#include "src/components/data/formats/json/model/object.h"
#include "src/components/data/formats/json/model/array.h"
#include "src/components/data/formats/json/model/string.h"
#include "src/components/data/formats/json/model/number.h"
#include "src/components/data/formats/json/model/member.h"
#include "src/components/data/formats/json/model/_null.h"
#include "src/components/data/formats/json/model/_true.h"
#include "src/components/data/formats/json/model/_false.h"
#include "src/qor/flyers/error/error.h"

namespace qor { namespace data { namespace model { namespace json {

namespace {

    //JSON -> Property feasibility walk.
    bool CanValue(Value& value, std::size_t depth)
    {
        if (depth > MaxConversionDepth)
        {
            return false;
        }

        polymorphic<ValueModel>& model = value.GetValue();
        if (model.valueless_after_move())
        {
            return false;
        }

        switch (value.GetType())
        {
        case ValueType::_null:
        case ValueType::_true:
        case ValueType::_false:
        case ValueType::number:
        case ValueType::string:
        {
            return true;
        }
        case ValueType::array:
        {
            Array* array = dynamic_cast<Array*>(model.operator->());
            if (array == nullptr)
            {
                return false;
            }
            for (ref_of<Value>::type& element : array->m_values)
            {
                if (!element.IsNotNull())
                {
                    return false;
                }
                if (!CanValue(*element.operator->(), depth + 1))
                {
                    return false;
                }
            }
            return true;
        }
        case ValueType::object:
        {
            Object* object = dynamic_cast<Object*>(model.operator->());
            if (object == nullptr)
            {
                return false;
            }
            std::unordered_set<std::string> names;
            for (ref_of<Member>::type& memberRef : object->m_members)
            {
                if (!memberRef.IsNotNull())
                {
                    return false;
                }
                Member* member = memberRef.operator->();
                if (!names.insert(member->GetName()).second)
                {
                    return false;
                }
                if (!CanValue(member->GetValue(), depth + 1))
                {
                    return false;
                }
            }
            return true;
        }
        default:
        {
            return false;
        }
        }
    }

    //Property -> JSON feasibility walk.
    bool CanProperty(const qor::Property& property, std::size_t depth)
    {
        if (depth > MaxConversionDepth)
        {
            return false;
        }

        switch (property.GetType())
        {
        case PVT::Null:
        {
            return true;
        }
        case PVT::Value:
        {
            return property.CheckValueType<bool>()
                || property.CheckValueType<double>()
                || property.CheckValueType<std::string>();
        }
        case PVT::Vector:
        {
            const PropertyVector& elements = property.GetVector();
            for (const qor::Property& element : elements)
            {
                if (!CanProperty(element, depth + 1))
                {
                    return false;
                }
            }
            return true;
        }
        case PVT::Map:
        {
            const PropertyMap& entries = property.GetMap();
            for (const auto& entry : entries)
            {
                if (!CanProperty(entry.second, depth + 1))
                {
                    return false;
                }
            }
            return true;
        }
        case PVT::Property:
        {
            const qor::Property* nested = property.GetProperty();
            return nested != nullptr && CanProperty(*nested, depth + 1);
        }
        default:
        {
            return false;
        }
        }
    }

    //True when the root node itself has no JSON counterpart: an unsupported
    //scalar value or a nested Property that is null. Containers, null and the
    //supported scalars are always representable at the root, so a tree rooted
    //in one of those is at worst only partially convertible.
    bool RootHasNoJSONCounterpart(const qor::Property& property)
    {
        switch (property.GetType())
        {
        case PVT::Value:
        {
            return !(property.CheckValueType<bool>()
                || property.CheckValueType<double>()
                || property.CheckValueType<std::string>());
        }
        case PVT::Property:
        {
            return property.GetProperty() == nullptr;
        }
        default:
        {
            return false;
        }
        }
    }

    //Best-effort Property -> JSON conversion. A node the model cannot carry is
    //replaced by JSON null and reported with a warning, so the surrounding
    //container keeps its shape. The root case that has no counterpart at all is
    //handled by FromProperty, not here.
    ref_of<Value>::type ConvertProperty(const qor::Property& property, std::size_t depth)
    {
        auto value = new_ref<Value>();

        if (depth > MaxConversionDepth)
        {
            warning("Property tree deeper than the conversion limit at '{0}': converted to null", property.GetName());
            value->SetValue(polymorphic<ValueModel>(_Null()));
            return value;
        }

        switch (property.GetType())
        {
        case PVT::Null:
        {
            value->SetValue(polymorphic<ValueModel>(_Null()));
            break;
        }
        case PVT::Value:
        {
            if (property.CheckValueType<bool>())
            {
                if (property.Get<bool>())
                {
                    value->SetValue(polymorphic<ValueModel>(_True()));
                }
                else
                {
                    value->SetValue(polymorphic<ValueModel>(_False()));
                }
            }
            else if (property.CheckValueType<double>())
            {
                Number number;
                number.SetValue(property.Get<double>());
                value->SetValue(polymorphic<ValueModel>(number));
            }
            else if (property.CheckValueType<std::string>())
            {
                String text;
                text.SetValue(property.Get<std::string>());
                value->SetValue(polymorphic<ValueModel>(text));
            }
            else
            {
                warning("Property value of an unsupported type at '{0}': converted to null", property.GetName());
                value->SetValue(polymorphic<ValueModel>(_Null()));
            }
            break;
        }
        case PVT::Vector:
        {
            Array array;
            for (const qor::Property& element : property.GetVector())
            {
                array.m_values.push_back(ConvertProperty(element, depth + 1));
            }
            value->SetValue(polymorphic<ValueModel>(array));
            break;
        }
        case PVT::Map:
        {
            Object object;
            for (const auto& entry : property.GetMap())
            {
                auto member = new_ref<Member>();
                member->SetName(entry.first);
                auto child = ConvertProperty(entry.second, depth + 1);
                member->GetValue().SetValue(child->GetValue());
                object.m_members.push_back(member);
            }
            value->SetValue(polymorphic<ValueModel>(object));
            break;
        }
        case PVT::Property:
        {
            const qor::Property* nested = property.GetProperty();
            if (nested == nullptr)
            {
                warning("Property with a null nested value at '{0}': converted to null", property.GetName());
                value->SetValue(polymorphic<ValueModel>(_Null()));
            }
            else
            {
                Object object;
                auto member = new_ref<Member>();
                member->SetName(nested->GetName());
                auto child = ConvertProperty(*nested, depth + 1);
                member->GetValue().SetValue(child->GetValue());
                object.m_members.push_back(member);
                value->SetValue(polymorphic<ValueModel>(object));
            }
            break;
        }
        default:
        {
            value->SetValue(polymorphic<ValueModel>(_Null()));
            break;
        }
        }

        return value;
    }

    //True when the root JSON Value itself has no Property counterpart: a
    //valueless polymorphic handle or a model type the switch does not cover.
    //Null, the scalars, arrays and objects are always representable at the
    //root, so a tree rooted in one of those is at worst only partially
    //convertible.
    bool RootHasNoPropertyCounterpart(Value& value)
    {
        polymorphic<ValueModel>& model = value.GetValue();
        if (model.valueless_after_move())
        {
            return true;
        }
        switch (value.GetType())
        {
        case ValueType::_null:
        case ValueType::_true:
        case ValueType::_false:
        case ValueType::number:
        case ValueType::string:
        case ValueType::array:
        case ValueType::object:
        {
            return false;
        }
        default:
        {
            return true;
        }
        }
    }

    //Best-effort JSON -> Property conversion, the reverse of ConvertProperty.
    //A node the Property tree cannot carry is replaced by a null Property and
    //reported with a warning, so the surrounding container keeps its shape.
    //The root case that has no counterpart at all is handled by ToProperty,
    //not here. name is the Property name the node is reached under, used only
    //to locate the warning: empty for the root and for array elements, which
    //JSON leaves unnamed.
    ref_of<qor::Property>::type ConvertValue(Value& value, const std::string& name, std::size_t depth)
    {
        auto property = new_ref<qor::Property>(name);

        if (depth > MaxConversionDepth)
        {
            warning("JSON tree deeper than the conversion limit at '{0}': converted to null", name);
            property->SetNull();
            return property;
        }

        polymorphic<ValueModel>& model = value.GetValue();
        if (model.valueless_after_move())
        {
            warning("JSON value with a valueless model at '{0}': converted to null", name);
            property->SetNull();
            return property;
        }

        switch (value.GetType())
        {
        case ValueType::_null:
        {
            property->SetNull();
            break;
        }
        case ValueType::_true:
        {
            property->Set(true);
            break;
        }
        case ValueType::_false:
        {
            property->Set(false);
            break;
        }
        case ValueType::number:
        {
            Number* number = dynamic_cast<Number*>(model.operator->());
            if (number == nullptr)
            {
                warning("JSON number with an inconsistent model at '{0}': converted to null", name);
                property->SetNull();
            }
            else
            {
                property->Set(number->GetValue());
            }
            break;
        }
        case ValueType::string:
        {
            String* text = dynamic_cast<String*>(model.operator->());
            if (text == nullptr)
            {
                warning("JSON string with an inconsistent model at '{0}': converted to null", name);
                property->SetNull();
            }
            else
            {
                property->Set(text->GetValue());
            }
            break;
        }
        case ValueType::array:
        {
            Array* array = dynamic_cast<Array*>(model.operator->());
            if (array == nullptr)
            {
                warning("JSON array with an inconsistent model at '{0}': converted to null", name);
                property->SetNull();
            }
            else
            {
                PropertyVector elements;
                for (ref_of<Value>::type& element : array->m_values)
                {
                    if (!element.IsNotNull())
                    {
                        warning("JSON array with a null element at '{0}': element converted to null", name);
                        auto nullElement = new_ref<qor::Property>(std::string());
                        nullElement->SetNull();
                        elements.push_back(std::move(nullElement));
                    }
                    else
                    {
                        //JSON array elements carry no name, so the Property
                        //for each is unnamed.
                        elements.push_back(ConvertValue(*element.operator->(), std::string(), depth + 1));
                    }
                }
                property->Set(std::move(elements));
            }
            break;
        }
        case ValueType::object:
        {
            Object* object = dynamic_cast<Object*>(model.operator->());
            if (object == nullptr)
            {
                warning("JSON object with an inconsistent model at '{0}': converted to null", name);
                property->SetNull();
            }
            else
            {
                //Mirror FromProperty: a single-member object is the JSON form
                //of a nested Property, so it rebuilds one rather than a
                //one-entry map. A genuinely single-entry map is ambiguous with
                //this shape and comes back as a nested Property.
                if (object->m_members.size() == 1 && object->m_members[0].IsNotNull())
                {
                    Member* member = object->m_members[0].operator->();
                    auto nested = ConvertValue(member->GetValue(), member->GetName(), depth + 1);
                    property->Set(std::move(*nested));
                }
                else
                {
                    PropertyMap entries;
                    std::unordered_set<std::string> names;
                    for (ref_of<Member>::type& memberRef : object->m_members)
                    {
                        if (!memberRef.IsNotNull())
                        {
                            warning("JSON object with a null member at '{0}': member converted to null", name);
                            auto nullMember = new_ref<qor::Property>(std::string());
                            nullMember->SetNull();
                            entries.emplace(nullMember->GetName(), std::move(nullMember));
                        }
                        else
                        {
                            Member* member = memberRef.operator->();
                            if (!names.insert(member->GetName()).second)
                            {
                                warning("JSON object with a duplicate member name '{0}' at '{1}': duplicate dropped", member->GetName(), name);
                            }
                            else
                            {
                                entries.emplace(member->GetName(), ConvertValue(member->GetValue(), member->GetName(), depth + 1));
                            }
                        }
                    }
                    property->Set(std::move(entries));
                }
            }
            break;
        }
        default:
        {
            warning("JSON value of an unknown kind at '{0}': converted to null", name);
            property->SetNull();
            break;
        }
        }

        return property;
    }

}//anonymous namespace

bool canBePropertyConverted(Value& value)
{
    return CanValue(value, 0);
}

bool canBeJSONConverted(const qor::Property& property)
{
    return CanProperty(property, 0);
}

ref_of<Value>::type Value::FromProperty(const qor::Property& property)
{
    if (RootHasNoJSONCounterpart(property))
    {
        continuable("Property '{0}' has no JSON counterpart and cannot be converted", property.GetName());
        auto value = new_ref<Value>();
        value->SetValue(polymorphic<ValueModel>(_Null()));
        return value;
    }
    return ConvertProperty(property, 0);
}

ref_of<qor::Property>::type Value::ToProperty()
{
    if (RootHasNoPropertyCounterpart(*this))
    {
        continuable("JSON Value has no Property counterpart and cannot be converted");
        auto property = new_ref<qor::Property>(std::string());
        property->SetNull();
        return property;
    }
    return ConvertValue(*this, std::string(), 0);
}

}}}}//qor::data::model::json
