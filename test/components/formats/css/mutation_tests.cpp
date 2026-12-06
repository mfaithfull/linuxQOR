// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <functional>
#include <memory>
#include <string>
#include <utility>

#include "src/qor/tdd/tdd.h"
#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/css/css.h"

using namespace qor::data::model::css;

namespace {

    bool throwsSerious(const std::function<void()>& action)
    {
        try
        {
            action();
        }
        catch(const qor::Serious&)
        {
            return true;
        }
        return false;
    }

}

qor_pp_test_case(cssMutationParseSerializeRoundTrip)
{
    //D145: the exported entries are the single whole-stylesheet wiring.
    const std::u32string source = U"p { color: red } @media screen { h1 { size: 1 } }";
    Stylesheet sheet = qor::data::css::parseStylesheet(source);
    qor_pp_assert_that(sheet.m_rules.size() == 2).isTrue();

    const std::u32string text = qor::data::css::serializeStylesheet(sheet);
    Stylesheet reparsed = qor::data::css::parseStylesheet(text);
    qor_pp_assert_that(reparsed == sheet).isTrue();
}

qor_pp_test_case(cssMutationStylesheetRuleVectors)
{
    Stylesheet sheet = qor::data::css::parseStylesheet(U"a { x: 1 } b { y: 2 }");
    qor_pp_assert_that(sheet.m_rules.size() == 2).isTrue();

    Stylesheet donor = qor::data::css::parseStylesheet(U"c { z: 3 }");
    qor_pp_assert_that(donor.m_rules.size() == 1).isTrue();
    sheet.appendRule(std::move(donor.m_rules[0]));
    qor_pp_assert_that(sheet.m_rules.size() == 3).isTrue();
    qor_pp_assert_that(donor.m_rules[0] == nullptr).isTrue();

    Stylesheet second = qor::data::css::parseStylesheet(U"d { w: 4 }");
    sheet.insertRule(std::move(second.m_rules[0]), 1);
    qor_pp_assert_that(sheet.m_rules.size() == 4).isTrue();

    sheet.deleteRule(0);
    qor_pp_assert_that(sheet.m_rules.size() == 3).isTrue();

    qor_pp_assert_that(throwsSerious([&] { sheet.deleteRule(3); })).isTrue();
    qor_pp_assert_that(throwsSerious([&] { sheet.insertRule(std::unique_ptr<Rule>(), 0); })).isTrue();
    qor_pp_assert_that(throwsSerious([&] { sheet.insertRule(std::make_unique<QualifiedRule>(), 9); })).isTrue();

    sheet.clearRules();
    qor_pp_assert_that(sheet.m_rules.empty()).isTrue();
}

qor_pp_test_case(cssMutationNestedBlocks)
{
    //D141/D142: the mutation API reaches the nested vectors of both owners.
    Stylesheet sheet = qor::data::css::parseStylesheet(U"@media screen { p { color: red } q { color: blue } }");
    qor_pp_assert_that(sheet.m_rules.size() == 1).isTrue();
    AtRule* media = dynamic_cast<AtRule*>(sheet.m_rules[0].get());
    qor_pp_assert_that(media != nullptr).isTrue();
    if(media == nullptr) return;
    qor_pp_assert_that(media->m_rules.size() == 2).isTrue();

    Stylesheet donor = qor::data::css::parseStylesheet(U"r { color: green }");
    media->insertRule(std::move(donor.m_rules[0]), 1);
    qor_pp_assert_that(media->m_rules.size() == 3).isTrue();
    media->deleteRule(0);
    qor_pp_assert_that(media->m_rules.size() == 2).isTrue();
    qor_pp_assert_that(throwsSerious([&] { media->deleteRule(2); })).isTrue();

    Stylesheet nested = qor::data::css::parseStylesheet(U"p { color: red; @media print { q { size: 1 } } }");
    qor_pp_assert_that(nested.m_rules.size() == 1).isTrue();
    QualifiedRule* outer = dynamic_cast<QualifiedRule*>(nested.m_rules[0].get());
    qor_pp_assert_that(outer != nullptr).isTrue();
    if(outer == nullptr) return;
    qor_pp_assert_that(outer->m_rules.size() == 1).isTrue();

    Stylesheet inner = qor::data::css::parseStylesheet(U"@media all { s { size: 2 } }");
    outer->appendRule(std::move(inner.m_rules[0]));
    qor_pp_assert_that(outer->m_rules.size() == 2).isTrue();
    outer->clearRules();
    qor_pp_assert_that(outer->m_rules.empty()).isTrue();
}

qor_pp_test_case(cssMutationTextInsertRule)
{
    Stylesheet sheet = qor::data::css::parseStylesheet(U"a { x: 1 }");
    sheet.insertRule(U"b { y: 2 }", 0);
    qor_pp_assert_that(sheet.m_rules.size() == 2).isTrue();

    const std::u32string text = qor::data::css::serializeStylesheet(sheet);
    Stylesheet reparsed = qor::data::css::parseStylesheet(text);
    qor_pp_assert_that(reparsed == sheet).isTrue();

    //not exactly one rule: empty text and two rules both throw.
    qor_pp_assert_that(throwsSerious([&] { sheet.insertRule(U"", 0); })).isTrue();
    qor_pp_assert_that(throwsSerious([&] { sheet.insertRule(U"c { z: 3 } d { w: 4 }", 0); })).isTrue();
    qor_pp_assert_that(throwsSerious([&] { sheet.insertRule(U"e { v: 5 }", 99); })).isTrue();
    qor_pp_assert_that(sheet.m_rules.size() == 2).isTrue();
}
