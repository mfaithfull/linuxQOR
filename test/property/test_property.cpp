// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <string>
#include <utility>

#include "src/qor/property/property.h"
#include "src/qor/reflection/reflection.h"
#include "src/qor/tdd/tdd.h"

using namespace qor;
using namespace qor::test;


struct PropertyTestSuite {};

struct TestPerson
{
    std::string Name;
    std::string DoB;
    unsigned long MembershipNumber;

    friend bool operator==(const TestPerson&, const TestPerson&);
};

bool operator == (const TestPerson& lhs, const TestPerson& rhs)
{
    return lhs.Name == rhs.Name && lhs.DoB == rhs.DoB && lhs.MembershipNumber == rhs.MembershipNumber;
}

struct PrefixTarget
{
    std::string Name;
};

struct TestAddress
{
    std::string City;
    int Number;

    friend bool operator==(const TestAddress&, const TestAddress&);
};

bool operator==(const TestAddress& lhs, const TestAddress& rhs)
{
    return lhs.City == rhs.City && lhs.Number == rhs.Number;
}

struct TestTwoLevel
{
    std::string Name;
    TestAddress Home;

    friend bool operator==(const TestTwoLevel&, const TestTwoLevel&);
};

bool operator==(const TestTwoLevel& lhs, const TestTwoLevel& rhs)
{
    return lhs.Name == rhs.Name && lhs.Home == rhs.Home;
}

struct TestGeo
{
    double Lat;
    double Lon;

    friend bool operator==(const TestGeo&, const TestGeo&);
};

bool operator==(const TestGeo& lhs, const TestGeo& rhs)
{
    return lhs.Lat == rhs.Lat && lhs.Lon == rhs.Lon;
}

struct TestThreeLevel
{
    std::string Label;
    TestTwoLevel Inner;
    TestGeo Where;

    friend bool operator==(const TestThreeLevel&, const TestThreeLevel&);
};

bool operator==(const TestThreeLevel& lhs, const TestThreeLevel& rhs)
{
    return lhs.Label == rhs.Label && lhs.Inner == rhs.Inner && lhs.Where == rhs.Where;
}

static const Property* FindField(const PropertyVector& fields, const PropertyName& name)
{
    auto it = std::find_if(fields.cbegin(), fields.cend(), [&name](const Property& prop)
        {
            return prop.GetName() == name;
        });
    return it == fields.cend() ? nullptr : &*it;
}

qor_pp_test_suite_case(PropertyTestSuite, defaultValueIsNull)
{
    PropertyValue value;

    qor_pp_assert_that(value.IsNull()).isTrue();
    qor_pp_assert_that(value.IsValue()).isFalse();
    qor_pp_assert_that(value.IsVector()).isFalse();
    qor_pp_assert_that(value.IsMap()).isFalse();
    qor_pp_assert_that(value.IsProperty()).isFalse();
    qor_pp_assert_that(value.GetType() == PVT_Null).isTrue();

    Property empty(PropertyName("Empty"));
    empty.SetNull();

    qor_pp_assert_that(empty.IsNull()).isTrue();
    qor_pp_assert_that(empty.GetType() == PVT_Null).isTrue();
}

qor_pp_test_suite_case(PropertyTestSuite, canSetAndReadAScalarValue)
{
    Property membership(PropertyName("MembershipNumber"));
    membership.Set(122004ul);

    qor_pp_assert_that(membership.IsValue()).isTrue();
    qor_pp_assert_that(membership.GetType() == PVT_Value).isTrue();
    qor_pp_assert_that(membership.CheckValueType<unsigned long>()).isTrue();
    qor_pp_assert_that(membership.CheckValueType<std::string>()).isFalse();
    qor_pp_assert_that(membership.Get<unsigned long>()).isEqualTo(122004ul);
    qor_pp_assert_that(membership.GetName()).isEqualTo("MembershipNumber");

    //The legacy SetValue(PropertyValue().Set(x)) path stays equivalent
    Property legacy(PropertyName("Legacy"));
    legacy.SetValue(PropertyValue().Set(std::string("John Smith")));

    qor_pp_assert_that(legacy.Value().Get<std::string>()).isEqualTo("John Smith");
}

qor_pp_test_suite_case(PropertyTestSuite, mismatchedGetThrows)
{
    Property age(PropertyName("Age"));
    age.Set(41);

    bool badAnyCast = false;
    try
    {
        [[maybe_unused]] auto name = age.Get<std::string>();
    }
    catch (const std::bad_any_cast&)
    {
        badAnyCast = true;
    }
    qor_pp_assert_that(badAnyCast).isTrue();

    Property empty(PropertyName("Empty"));
    bool badVariantAccess = false;
    try
    {
        [[maybe_unused]] auto value = empty.Get<int>();
    }
    catch (const std::bad_variant_access&)
    {
        badVariantAccess = true;
    }
    qor_pp_assert_that(badVariantAccess).isTrue();
}

qor_pp_test_suite_case(PropertyTestSuite, canMakeAPropertyVector)
{
    PropertyVector fields;

    Property account(PropertyName("Account"));
    account.Set(3456);

    Property name(PropertyName("Name"));
    name.Set(std::string("John Smith"));

    fields.push_back(std::move(account));
    fields.push_back(std::move(name));

    Property customer(PropertyName("Customer"));
    customer.Set(fields);

    qor_pp_assert_that(customer.IsVector()).isTrue();
    qor_pp_assert_that(customer.GetType() == PVT_Vector).isTrue();

    const PropertyVector readBack = customer.GetVector();
    qor_pp_assert_that(readBack.size()).isEqualTo(2);
    qor_pp_assert_that(readBack[0].GetName()).isEqualTo("Account");
    qor_pp_assert_that(readBack[0].Get<int>()).isEqualTo(3456);
    qor_pp_assert_that(readBack[1].GetName()).isEqualTo("Name");
    qor_pp_assert_that(readBack[1].Get<std::string>()).isEqualTo("John Smith");
}

qor_pp_test_suite_case(PropertyTestSuite, canMakeAMapValue)
{
    PropertyMap entries;

    Property alpha(PropertyName("Alpha"));
    alpha.Set(1);
    Property beta(PropertyName("Beta"));
    beta.Set(std::string("two"));

    entries.emplace(alpha.GetName(), alpha);
    entries.emplace(beta.GetName(), beta);

    Property group(PropertyName("Group"));
    group.Set(entries);

    qor_pp_assert_that(group.IsMap()).isTrue();
    qor_pp_assert_that(group.GetType() == PVT_Map).isTrue();

    const PropertyMap readBack = group.GetMap();
    qor_pp_assert_that(readBack.size()).isEqualTo(2);

    auto found = readBack.find("Beta");
    qor_pp_assert_that(found != readBack.end()).isTrue();
    qor_pp_assert_that(found->second.GetName()).isEqualTo("Beta");
    qor_pp_assert_that(found->second.Get<std::string>()).isEqualTo("two");
}

qor_pp_test_suite_case(PropertyTestSuite, canNestAPropertyInAValue)
{
    Property inner(PropertyName("Inner"));
    inner.Set(std::string("leaf"));

    Property outer(PropertyName("Outer"));
    outer.Set(inner);

    qor_pp_assert_that(outer.IsProperty()).isTrue();
    qor_pp_assert_that(outer.GetType() == PVT_Property).isTrue();

    const Property* nested = outer.GetProperty();
    qor_pp_assert_that(nested != nullptr).isTrue();
    qor_pp_assert_that(nested->GetName()).isEqualTo("Inner");
    qor_pp_assert_that(nested->Get<std::string>()).isEqualTo("leaf");

    //the nested copy is independent of the original
    inner.Set(99);
    qor_pp_assert_that(nested->CheckValueType<std::string>()).isTrue();
}

qor_pp_test_suite_case(PropertyTestSuite, copiesAreDeepAndMovesLeaveNull)
{
    Property original(PropertyName("Original"));
    PropertyVector fields;
    Property child(PropertyName("Child"));
    child.Set(1);
    fields.push_back(std::move(child));
    original.Set(std::move(fields));

    Property copy(original);

    qor_pp_assert_that(copy.GetVector().size()).isEqualTo(1);
    qor_pp_assert_that(copy.GetVector()[0].GetName()).isEqualTo("Child");
    qor_pp_assert_that(copy.GetVector()[0].Get<int>()).isEqualTo(1);

    PropertyVector replacement;
    Property other(PropertyName("Other"));
    other.Set(2);
    replacement.push_back(std::move(other));
    copy.Set(std::move(replacement));

    qor_pp_assert_that(copy.GetVector()[0].GetName()).isEqualTo("Other");
    qor_pp_assert_that(original.GetVector()[0].GetName()).isEqualTo("Child");

    Property moved(std::move(copy));

    qor_pp_assert_that(moved.GetVector()[0].Get<int>()).isEqualTo(2);
    qor_pp_assert_that(copy.IsNull()).isTrue();
    qor_pp_assert_that(copy.GetType() == PVT_Null).isTrue();
}

qor_pp_test_suite_case(PropertyTestSuite, canBuildPropertyModelFromStruct)
{
    TestPerson person{ "charlie", "06/08/1988", 10745 };
    Property model = Property::FromStruct(person);

    //the struct-derived property is named by the demangled type name
    qor_pp_assert_that(model.GetName()).isEqualTo("TestPerson");
    qor_pp_assert_that(model.IsVector()).isTrue();

    const PropertyVector fields = model.GetVector();
    qor_pp_assert_that(fields.size()).isEqualTo(3);

    const Property* name = FindField(fields, "Name");
    qor_pp_assert_that(name != nullptr).isTrue();
    qor_pp_assert_that(name->Get<std::string>()).isEqualTo("charlie");

    const Property* dateOfBirth = FindField(fields, "DoB");
    qor_pp_assert_that(dateOfBirth != nullptr).isTrue();
    qor_pp_assert_that(dateOfBirth->Get<std::string>()).isEqualTo("06/08/1988");

    const Property* membershipNumber = FindField(fields, "MembershipNumber");
    qor_pp_assert_that(membershipNumber != nullptr).isTrue();
    qor_pp_assert_that(membershipNumber->Get<unsigned long>()).isEqualTo(10745ul);

    TestPerson copy = model.ToStruct<TestPerson>();

    qor_pp_assert_that(copy == person).isTrue();
}

qor_pp_test_suite_case(PropertyTestSuite, toStructDoesNotBindPrefixNameMatches)
{
    //field Name must not bind to property Namespace (prefix match)
    PropertyVector fields;
    Property ns(PropertyName("Namespace"));
    ns.Set(std::string("example"));
    fields.push_back(std::move(ns));

    Property model(PropertyName("Model"));
    model.Set(fields);

    PrefixTarget result = model.ToStruct<PrefixTarget>();
    qor_pp_assert_that(result.Name.empty()).isTrue();
}

qor_pp_test_suite_case(PropertyTestSuite, nestedStructBecomesANestedProperty)
{
    TestTwoLevel person{ "ada", { "York", 42 } };
    Property model = Property::FromStruct(person);

    qor_pp_assert_that(model.GetName()).isEqualTo("TestTwoLevel");
    qor_pp_assert_that(model.IsVector()).isTrue();

    const PropertyVector fields = model.GetVector();
    qor_pp_assert_that(fields.size()).isEqualTo(2);

    const Property* home = FindField(fields, "Home");
    qor_pp_assert_that(home != nullptr).isTrue();
    if (home == nullptr) return;

    //the nested struct is a nested Property, not an opaque scalar value
    qor_pp_assert_that(home->IsProperty()).isTrue();
    qor_pp_assert_that(home->IsValue()).isFalse();
    qor_pp_assert_that(home->GetType() == PVT_Property).isTrue();

    const Property* address = home->GetProperty();
    qor_pp_assert_that(address != nullptr).isTrue();
    if (address == nullptr) return;

    qor_pp_assert_that(address->GetName()).isEqualTo("TestAddress");
    qor_pp_assert_that(address->IsVector()).isTrue();

    const PropertyVector inner = address->GetVector();
    qor_pp_assert_that(inner.size()).isEqualTo(2);

    const Property* city = FindField(inner, "City");
    qor_pp_assert_that(city != nullptr).isTrue();
    if (city != nullptr)
    {
        qor_pp_assert_that(city->Get<std::string>()).isEqualTo("York");
    }

    const Property* number = FindField(inner, "Number");
    qor_pp_assert_that(number != nullptr).isTrue();
    if (number != nullptr)
    {
        qor_pp_assert_that(number->Get<int>()).isEqualTo(42);
    }
}

qor_pp_test_suite_case(PropertyTestSuite, nestedStructRoundTripsBackToAStruct)
{
    TestTwoLevel person{ "ada", { "York", 42 } };
    Property model = Property::FromStruct(person);

    TestTwoLevel copy = model.ToStruct<TestTwoLevel>();
    qor_pp_assert_that(copy == person).isTrue();
}

qor_pp_test_suite_case(PropertyTestSuite, deeplyNestedStructRoundTripsBackToAStruct)
{
    TestThreeLevel site{ "site", { "Leeds", { "x", 1 } }, { 53.8, -1.5 } };
    Property model = Property::FromStruct(site);

    qor_pp_assert_that(model.GetName()).isEqualTo("TestThreeLevel");

    const PropertyVector fields = model.GetVector();
    qor_pp_assert_that(fields.size()).isEqualTo(3);

    const Property* inner = FindField(fields, "Inner");
    qor_pp_assert_that(inner != nullptr).isTrue();
    if (inner == nullptr) return;
    qor_pp_assert_that(inner->IsProperty()).isTrue();

    const Property* twoLevel = inner->GetProperty();
    qor_pp_assert_that(twoLevel != nullptr).isTrue();
    if (twoLevel == nullptr) return;
    qor_pp_assert_that(twoLevel->GetName()).isEqualTo("TestTwoLevel");

    const PropertyVector twoLevelFields = twoLevel->GetVector();
    const Property* home = FindField(twoLevelFields, "Home");
    qor_pp_assert_that(home != nullptr).isTrue();
    if (home == nullptr) return;
    qor_pp_assert_that(home->IsProperty()).isTrue();

    const Property* address = home->GetProperty();
    qor_pp_assert_that(address != nullptr).isTrue();
    if (address == nullptr) return;
    qor_pp_assert_that(address->GetName()).isEqualTo("TestAddress");

    const PropertyVector addressFields = address->GetVector();
    const Property* city = FindField(addressFields, "City");
    qor_pp_assert_that(city != nullptr).isTrue();
    if (city != nullptr)
    {
        qor_pp_assert_that(city->Get<std::string>()).isEqualTo("x");
    }

    TestThreeLevel copy = model.ToStruct<TestThreeLevel>();
    qor_pp_assert_that(copy == site).isTrue();
}

qor_pp_test_suite_case(PropertyTestSuite, toStructBindsAHandBuiltVectorToANestedStruct)
{
    //a struct field also binds to a bare PropertyVector of its fields
    PropertyVector inner;
    Property city(PropertyName("City"));
    city.Set(std::string("Hull"));
    Property number(PropertyName("Number"));
    number.Set(7);
    inner.push_back(std::move(city));
    inner.push_back(std::move(number));

    Property home(PropertyName("Home"));
    home.Set(inner);

    PropertyVector fields;
    Property name(PropertyName("Name"));
    name.Set(std::string("grace"));
    fields.push_back(std::move(name));
    fields.push_back(std::move(home));

    Property model(PropertyName("TestTwoLevel"));
    model.Set(fields);

    TestTwoLevel result = model.ToStruct<TestTwoLevel>();
    qor_pp_assert_that(result.Name).isEqualTo("grace");
    qor_pp_assert_that(result.Home.City).isEqualTo("Hull");
    qor_pp_assert_that(result.Home.Number).isEqualTo(7);
}

qor_pp_test_suite_case(PropertyTestSuite, toStructBindsAMapOfFieldsToANestedStruct)
{
    //a struct field also binds to a PropertyMap keyed by field name, at both
    //the top level and the nested level
    PropertyMap inner;
    Property city(PropertyName("City"));
    city.Set(std::string("Hull"));
    Property number(PropertyName("Number"));
    number.Set(7);
    inner.emplace(city.GetName(), city);
    inner.emplace(number.GetName(), number);

    Property home(PropertyName("Home"));
    home.Set(inner);

    PropertyMap entries;
    Property name(PropertyName("Name"));
    name.Set(std::string("grace"));
    entries.emplace(name.GetName(), name);
    entries.emplace(home.GetName(), home);

    Property model(PropertyName("TestTwoLevel"));
    model.Set(entries);

    TestTwoLevel result = model.ToStruct<TestTwoLevel>();
    qor_pp_assert_that(result.Name).isEqualTo("grace");
    qor_pp_assert_that(result.Home.City).isEqualTo("Hull");
    qor_pp_assert_that(result.Home.Number).isEqualTo(7);
}

qor_pp_test_suite_case(PropertyTestSuite, toStructStopsAtTheStructDepthLimit)
{
    //a hand built chain of nested Properties far deeper than any struct type
    //must terminate rather than walk the whole chain
    Property chain(PropertyName("Leaf"));
    chain.SetNull();
    for (int i = 0; i < 300; ++i)
    {
        Property outer(PropertyName("Outer"));
        outer.Set(std::move(chain));
        chain = std::move(outer);
    }

    TestTwoLevel result = chain.ToStruct<TestTwoLevel>();
    qor_pp_assert_that(result.Name.empty()).isTrue();
    qor_pp_assert_that(result.Home.City.empty()).isTrue();
    qor_pp_assert_that(result.Home.Number).isEqualTo(0);
}

qor_pp_test_suite_case(PropertyTestSuite, toStructLeavesUnboundFieldsAtTheirDefault)
{
    PropertyVector fields;
    Property name(PropertyName("Name"));
    name.Set(std::string("only"));
    fields.push_back(std::move(name));

    //a null value and a value of the wrong type both leave the field default
    Property home(PropertyName("Home"));
    home.SetNull();
    fields.push_back(std::move(home));

    Property membership(PropertyName("MembershipNumber"));
    membership.Set(std::string("not a number"));
    fields.push_back(std::move(membership));

    Property model(PropertyName("TestTwoLevel"));
    model.Set(fields);

    TestTwoLevel result = model.ToStruct<TestTwoLevel>();
    qor_pp_assert_that(result.Name).isEqualTo("only");
    qor_pp_assert_that(result.Home.City.empty()).isTrue();
    qor_pp_assert_that(result.Home.Number).isEqualTo(0);
}
