// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <utility>

#include "src/qor/tdd/tdd.h"

#include "src/components/data/formats/css/css.h"

#include "cssreader.h"
#include "csswriter.h"

using namespace qor::data::model::css;

namespace
{
    static bool RoundTrip(const std::u32string& css)
    {
        CSSReader reader;
        auto first = reader(css);
        std::u32string text = CSSWriter()(first.operator->());
        auto second = reader(text);
        return *first == *second;
    }
}

qor_pp_test_case(cssRoundTripQualifiedRuleImportant)
{
    qor_pp_assert_that(RoundTrip(U"a { color: red !important; }")).isTrue();
}

qor_pp_test_case(cssRoundTripAtRuleBlock)
{
    qor_pp_assert_that(RoundTrip(U"@media screen { color: green; h1 { color: blue; } }")).isTrue();
}

qor_pp_test_case(cssRoundTripAtRuleWithoutBlock)
{
    qor_pp_assert_that(RoundTrip(U"@import url(x);")).isTrue();
}

qor_pp_test_case(cssRoundTripCommentsDiscarded)
{
    qor_pp_assert_that(RoundTrip(U"/* lead */ h1 /* mid */ { color: blue; /* trail */ }")).isTrue();
}

qor_pp_test_case(cssRoundTripPreservedWhitespace)
{
    qor_pp_assert_that(RoundTrip(U"h1 , h2 { color : red ; }")).isTrue();
}

qor_pp_test_case(cssRoundTripNonAsciiNameAndValue)
{
    qor_pp_assert_that(RoundTrip(U"a { caf\u00e9: na\u00efve; }")).isTrue();
}

qor_pp_test_case(cssRoundTripHexEscapeInSource)
{
    qor_pp_assert_that(RoundTrip(U"a { a\\41 b: value; }")).isTrue();
}

qor_pp_test_case(cssRoundTripHexEscapeAdjacency)
{
    qor_pp_assert_that(RoundTrip(U"a { \\e9 x: value; }")).isTrue();
}

qor_pp_test_case(cssRoundTripIdentLeadingDigit)
{
    qor_pp_assert_that(RoundTrip(U"a { \\31 23: value; }")).isTrue();
}

qor_pp_test_case(cssRoundTripCharsetLossyButEqual)
{
    qor_pp_assert_that(RoundTrip(U"@charset \"utf-8\";")).isTrue();
}

qor_pp_test_case(cssRoundTripConstructedModel)
{
    Stylesheet built;

    auto qualified = std::make_unique<QualifiedRule>();
    qualified->m_selector = U"a";
    qualified->m_declarations.emplace_back(U"color", U"red", false);
    built.m_rules.push_back(std::move(qualified));

    auto atRule = std::make_unique<AtRule>();
    atRule->m_name = U"@media";
    atRule->m_prelude = U"screen";
    atRule->m_declarations.emplace_back(U"color", U"green", false);

    auto nested = std::make_unique<QualifiedRule>();
    nested->m_selector = U"h1";
    nested->m_declarations.emplace_back(U"color", U"blue", false);
    atRule->m_rules.push_back(std::move(nested));

    built.m_rules.push_back(std::move(atRule));

    CSSReader reader;
    std::u32string text = CSSWriter()(&built);
    auto reparsed = reader(text);

    qor_pp_assert_that(*reparsed == built).isTrue();
}

qor_pp_test_case(cssDeclarationListRoundTrip)
{
    //D137: parseDeclarationList -> serializeDeclarationList -> parseDeclarationList
    //keeps the model equal (D118 shape).
    auto first = qor::data::css::parseDeclarationList(U"color: red; margin: 0; padding: 1px !important");
    std::u32string text = qor::data::css::serializeDeclarationList(first);
    auto second = qor::data::css::parseDeclarationList(text);
    qor_pp_assert_that(first == second).isTrue();
}

qor_pp_test_case(cssDeclarationListRoundTripEmpty)
{
    auto first = qor::data::css::parseDeclarationList(U"");
    std::u32string text = qor::data::css::serializeDeclarationList(first);
    qor_pp_assert_that(text.empty()).isTrue();
    auto second = qor::data::css::parseDeclarationList(text);
    qor_pp_assert_that(first == second).isTrue();
}

qor_pp_test_case(cssDeclarationListRoundTripNonAscii)
{
    auto first = qor::data::css::parseDeclarationList(U"caf\u00e9: na\u00efve");
    std::u32string text = qor::data::css::serializeDeclarationList(first);
    auto second = qor::data::css::parseDeclarationList(text);
    qor_pp_assert_that(first == second).isTrue();
}
