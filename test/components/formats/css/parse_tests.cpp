// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <string>

#include "src/qor/tdd/tdd.h"

#include "src/components/data/formats/css/css.h"
#include "src/components/data/formats/css/cssparser.h"

#include "cssreader.h"

using namespace qor::data::model::css;

qor_pp_test_case(cssParseQualifiedRuleShape)
{
    CSSReader reader;
    auto sheet = reader(U"h1 { color: blue; }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    qor_pp_assert_that(sheet->m_rules[0]->GetType() == RuleType::qualified).isTrue();
    QualifiedRule* rule = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(rule->m_selector == U"h1").isTrue();
    qor_pp_assert_that(rule->m_declarations.size() == 1).isTrue();
    if(rule->m_declarations.size() != 1) return;

    qor_pp_assert_that(rule->m_declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(rule->m_declarations[0].m_value == U"blue").isTrue();
    qor_pp_assert_that(rule->m_declarations[0].m_important == false).isTrue();
}

qor_pp_test_case(cssParseSeveralRulesAndDeclarations)
{
    CSSReader reader;
    auto sheet = reader(U"p { margin: 0; padding: 1px; }\nh2 { color: red; }");
    qor_pp_assert_that(sheet->m_rules.size() == 2).isTrue();
    if(sheet->m_rules.size() != 2) return;

    qor_pp_assert_that(sheet->m_rules[0]->GetType() == RuleType::qualified).isTrue();
    qor_pp_assert_that(sheet->m_rules[1]->GetType() == RuleType::qualified).isTrue();

    QualifiedRule* first = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    QualifiedRule* second = static_cast<QualifiedRule*>(sheet->m_rules[1].get());

    qor_pp_assert_that(first->m_selector == U"p").isTrue();
    qor_pp_assert_that(first->m_declarations.size() == 2).isTrue();
    if(first->m_declarations.size() == 2)
    {
        qor_pp_assert_that(first->m_declarations[0].m_name == U"margin").isTrue();
        qor_pp_assert_that(first->m_declarations[0].m_value == U"0").isTrue();
        qor_pp_assert_that(first->m_declarations[1].m_name == U"padding").isTrue();
        qor_pp_assert_that(first->m_declarations[1].m_value == U"1px").isTrue();
    }

    qor_pp_assert_that(second->m_selector == U"h2").isTrue();
    qor_pp_assert_that(second->m_declarations.size() == 1).isTrue();
    if(second->m_declarations.size() == 1)
    {
        qor_pp_assert_that(second->m_declarations[0].m_name == U"color").isTrue();
        qor_pp_assert_that(second->m_declarations[0].m_value == U"red").isTrue();
    }
}

qor_pp_test_case(cssParseAtRuleBlock)
{
    CSSReader reader;
    auto sheet = reader(U"@media screen { color: green; h1 { color: blue; } }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    qor_pp_assert_that(sheet->m_rules[0]->GetType() == RuleType::at).isTrue();
    AtRule* atRule = static_cast<AtRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(atRule->m_name == U"@media").isTrue();
    qor_pp_assert_that(atRule->m_prelude == U"screen").isTrue();

    //D121 vectors: the declaration and the nested qualified rule.
    qor_pp_assert_that(atRule->m_declarations.size() == 1).isTrue();
    if(atRule->m_declarations.size() == 1)
    {
        qor_pp_assert_that(atRule->m_declarations[0].m_name == U"color").isTrue();
        qor_pp_assert_that(atRule->m_declarations[0].m_value == U"green").isTrue();
    }

    qor_pp_assert_that(atRule->m_rules.size() == 1).isTrue();
    if(atRule->m_rules.size() == 1)
    {
        qor_pp_assert_that(atRule->m_rules[0]->GetType() == RuleType::qualified).isTrue();
        QualifiedRule* nested = static_cast<QualifiedRule*>(atRule->m_rules[0].get());
        qor_pp_assert_that(nested->m_selector == U"h1").isTrue();
        qor_pp_assert_that(nested->m_declarations.size() == 1).isTrue();
        if(nested->m_declarations.size() == 1)
        {
            qor_pp_assert_that(nested->m_declarations[0].m_name == U"color").isTrue();
            qor_pp_assert_that(nested->m_declarations[0].m_value == U"blue").isTrue();
        }
    }
}

qor_pp_test_case(cssParseImportantFlag)
{
    CSSReader reader;
    auto sheet = reader(U"a { color: red !important; }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    QualifiedRule* rule = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(rule->m_declarations.size() == 1).isTrue();
    if(rule->m_declarations.size() != 1) return;

    qor_pp_assert_that(rule->m_declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(rule->m_declarations[0].m_value == U"red").isTrue();
    qor_pp_assert_that(rule->m_declarations[0].m_important == true).isTrue();
}

qor_pp_test_case(cssParseCommentsDiscarded)
{
    CSSReader reader;
    auto sheet = reader(U"/* lead */ h1 /* mid */ { color: blue; /* trail */ }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    QualifiedRule* rule = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(rule->m_selector == U"h1").isTrue();
    qor_pp_assert_that(rule->m_declarations.size() == 1).isTrue();
    if(rule->m_declarations.size() != 1) return;

    qor_pp_assert_that(rule->m_declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(rule->m_declarations[0].m_value == U"blue").isTrue();
}

qor_pp_test_case(cssParseWhitespacePreserved)
{
    CSSReader reader;
    auto sheet = reader(U"h1   span { color :  red   blue ; }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    QualifiedRule* rule = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(rule->m_selector == U"h1   span").isTrue();
    qor_pp_assert_that(rule->m_declarations.size() == 1).isTrue();
    if(rule->m_declarations.size() != 1) return;

    qor_pp_assert_that(rule->m_declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(rule->m_declarations[0].m_value == U"red   blue").isTrue();
}

qor_pp_test_case(cssParseDropRuleRecovery)
{
    //D125: the malformed @ ; between two well-formed rules is dropped, the
    //model keeps both good rules, and parsing is not a fatal failure.
    CSSReader reader;
    auto sheet = reader(U"h1 { color: blue; } @ ; h2 { color: red; }");
    qor_pp_assert_that(sheet->m_rules.size() == 2).isTrue();
    if(sheet->m_rules.size() != 2) return;

    qor_pp_assert_that(sheet->m_rules[0]->GetType() == RuleType::qualified).isTrue();
    qor_pp_assert_that(sheet->m_rules[1]->GetType() == RuleType::qualified).isTrue();

    QualifiedRule* first = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    QualifiedRule* second = static_cast<QualifiedRule*>(sheet->m_rules[1].get());
    qor_pp_assert_that(first->m_selector == U"h1").isTrue();
    qor_pp_assert_that(second->m_selector == U"h2").isTrue();
}

qor_pp_test_case(cssParseDeclarationListPlain)
{
    //D137: a bare declaration list parses through the exported entry.
    auto declarations = qor::data::css::parseDeclarationList(U"color: red; margin: 0");
    qor_pp_assert_that(declarations.size() == 2).isTrue();
    if(declarations.size() != 2) return;

    qor_pp_assert_that(declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(declarations[0].m_value == U"red").isTrue();
    qor_pp_assert_that(declarations[0].m_important == false).isTrue();
    qor_pp_assert_that(declarations[1].m_name == U"margin").isTrue();
    qor_pp_assert_that(declarations[1].m_value == U"0").isTrue();
}

qor_pp_test_case(cssParseDeclarationListImportant)
{
    auto declarations = qor::data::css::parseDeclarationList(U"color: red !important");
    qor_pp_assert_that(declarations.size() == 1).isTrue();
    if(declarations.size() != 1) return;

    qor_pp_assert_that(declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(declarations[0].m_value == U"red").isTrue();
    qor_pp_assert_that(declarations[0].m_important == true).isTrue();
}

qor_pp_test_case(cssParseDeclarationListCommentsDiscarded)
{
    auto declarations = qor::data::css::parseDeclarationList(U"/* lead */ color: blue; /* trail */");
    qor_pp_assert_that(declarations.size() == 1).isTrue();
    if(declarations.size() != 1) return;

    qor_pp_assert_that(declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(declarations[0].m_value == U"blue").isTrue();
}

qor_pp_test_case(cssParseDeclarationListMalformedDropped)
{
    //D125 over the list: the malformed 123: broken declaration drops, the
    //well-formed neighbours parse.
    auto declarations = qor::data::css::parseDeclarationList(U"color: red; 123: broken; margin: 0");
    qor_pp_assert_that(declarations.size() == 2).isTrue();
    if(declarations.size() != 2) return;

    qor_pp_assert_that(declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(declarations[0].m_value == U"red").isTrue();
    qor_pp_assert_that(declarations[1].m_name == U"margin").isTrue();
    qor_pp_assert_that(declarations[1].m_value == U"0").isTrue();
}

qor_pp_test_case(cssParseDeclarationListEmpty)
{
    auto declarations = qor::data::css::parseDeclarationList(U"");
    qor_pp_assert_that(declarations.empty()).isTrue();
}
