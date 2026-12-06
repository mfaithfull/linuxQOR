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

    //D141: @media is the typed MediaRule with a typed query list.
    qor_pp_assert_that(atRule->m_kind == AtRuleKind::Media).isTrue();
    MediaRule* media = static_cast<MediaRule*>(atRule);
    qor_pp_assert_that(media->m_queries.size() == 1).isTrue();
    if(media->m_queries.size() == 1)
    {
        qor_pp_assert_that(media->m_queries[0].m_modifier == MediaQuery::Modifier::None).isTrue();
        qor_pp_assert_that(media->m_queries[0].m_type == U"screen").isTrue();
        qor_pp_assert_that(media->m_queries[0].m_condition.empty()).isTrue();
    }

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

qor_pp_test_case(cssParseCommentsPreserved)
{
    CSSReader reader;
    auto sheet = reader(U"/* lead */ h1 /* mid */ { color: blue; /* trail */ }");
    qor_pp_assert_that(sheet->m_rules.size() == 2).isTrue();
    if(sheet->m_rules.size() != 2) return;

    qor_pp_assert_that(sheet->m_rules[0]->GetType() == RuleType::comment).isTrue();
    if(sheet->m_rules[0]->GetType() != RuleType::comment) return;
    Comment* lead = static_cast<Comment*>(sheet->m_rules[0].get());
    qor_pp_assert_that(lead->m_text == U"/* lead */").isTrue();

    qor_pp_assert_that(sheet->m_rules[1]->GetType() == RuleType::qualified).isTrue();
    if(sheet->m_rules[1]->GetType() != RuleType::qualified) return;
    QualifiedRule* rule = static_cast<QualifiedRule*>(sheet->m_rules[1].get());
    qor_pp_assert_that(rule->m_selector == U"h1 /* mid */").isTrue();
    qor_pp_assert_that(rule->m_trailingComment == U"/* trail */").isTrue();
    qor_pp_assert_that(rule->m_declarations.size() == 1).isTrue();
    if(rule->m_declarations.size() != 1) return;

    qor_pp_assert_that(rule->m_declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(rule->m_declarations[0].m_value == U"blue").isTrue();
}

qor_pp_test_case(cssParseCommentBetweenRules)
{
    CSSReader reader;
    auto sheet = reader(U"h1 { color: blue; } /* between */ h2 { color: red; }");
    qor_pp_assert_that(sheet->m_rules.size() == 3).isTrue();
    if(sheet->m_rules.size() != 3) return;

    qor_pp_assert_that(sheet->m_rules[0]->GetType() == RuleType::qualified).isTrue();
    qor_pp_assert_that(sheet->m_rules[1]->GetType() == RuleType::comment).isTrue();
    if(sheet->m_rules[1]->GetType() != RuleType::comment) return;
    Comment* between = static_cast<Comment*>(sheet->m_rules[1].get());
    qor_pp_assert_that(between->m_text == U"/* between */").isTrue();
    qor_pp_assert_that(sheet->m_rules[2]->GetType() == RuleType::qualified).isTrue();
}

qor_pp_test_case(cssParseAtRuleBlockComments)
{
    CSSReader reader;
    auto sheet = reader(U"@media screen { /* lead */ color: green; h1 { color: blue; } /* trail */ }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    qor_pp_assert_that(sheet->m_rules[0]->GetType() == RuleType::at).isTrue();
    if(sheet->m_rules[0]->GetType() != RuleType::at) return;
    AtRule* atRule = static_cast<AtRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(atRule->m_trailingComment == U"/* trail */").isTrue();
    qor_pp_assert_that(atRule->m_declarations.size() == 1).isTrue();
    if(atRule->m_declarations.size() != 1) return;

    qor_pp_assert_that(atRule->m_declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(atRule->m_declarations[0].m_value == U"green").isTrue();
    qor_pp_assert_that(atRule->m_declarations[0].m_comment == U"/* lead */").isTrue();

    qor_pp_assert_that(atRule->m_rules.size() == 1).isTrue();
    if(atRule->m_rules.size() != 1) return;
    qor_pp_assert_that(atRule->m_rules[0]->GetType() == RuleType::qualified).isTrue();
}

qor_pp_test_case(cssParseCommentBetweenDeclarations)
{
    CSSReader reader;
    auto sheet = reader(U"h1 { color: blue; /* between */ padding: 0; }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    QualifiedRule* rule = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(rule->m_declarations.size() == 2).isTrue();
    if(rule->m_declarations.size() != 2) return;

    qor_pp_assert_that(rule->m_declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(rule->m_declarations[0].m_comment.empty()).isTrue();
    qor_pp_assert_that(rule->m_declarations[1].m_name == U"padding").isTrue();
    qor_pp_assert_that(rule->m_declarations[1].m_value == U"0").isTrue();
    qor_pp_assert_that(rule->m_declarations[1].m_comment == U"/* between */").isTrue();
}

qor_pp_test_case(cssParseCommentInAtRulePrelude)
{
    CSSReader reader;
    auto sheet = reader(U"@media /* c */ screen { color: green; }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    AtRule* atRule = static_cast<AtRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(atRule->m_prelude == U"/* c */ screen").isTrue();
}

qor_pp_test_case(cssParseCommentInDeclarationValue)
{
    CSSReader reader;
    auto sheet = reader(U"h1 { color: blue /* c */; }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    QualifiedRule* rule = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(rule->m_declarations.size() == 1).isTrue();
    if(rule->m_declarations.size() != 1) return;

    qor_pp_assert_that(rule->m_declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(rule->m_declarations[0].m_value == U"blue /* c */").isTrue();
}

qor_pp_test_case(cssParseUnterminatedCommentAtEof)
{
    CSSReader reader;
    auto sheet = reader(U"h1 { color: blue; } /* eof");
    qor_pp_assert_that(sheet->m_rules.size() == 2).isTrue();
    if(sheet->m_rules.size() != 2) return;

    qor_pp_assert_that(sheet->m_rules[0]->GetType() == RuleType::qualified).isTrue();
    qor_pp_assert_that(sheet->m_rules[1]->GetType() == RuleType::comment).isTrue();
    if(sheet->m_rules[1]->GetType() != RuleType::comment) return;
    Comment* eof = static_cast<Comment*>(sheet->m_rules[1].get());
    qor_pp_assert_that(eof->m_text == U"/* eof").isTrue();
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

qor_pp_test_case(cssParseNestedQualifiedRule)
{
    //D142: a nested qualified rule parses inside a qualified-rule block.
    CSSReader reader;
    auto sheet = reader(U"h1 { color: blue; h2 { color: red; } }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    QualifiedRule* rule = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(rule->m_declarations.size() == 1).isTrue();
    if(rule->m_declarations.size() != 1) return;

    qor_pp_assert_that(rule->m_declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(rule->m_declarations[0].m_value == U"blue").isTrue();

    qor_pp_assert_that(rule->m_rules.size() == 1).isTrue();
    if(rule->m_rules.size() != 1) return;

    qor_pp_assert_that(rule->m_rules[0]->GetType() == RuleType::qualified).isTrue();
    QualifiedRule* nested = static_cast<QualifiedRule*>(rule->m_rules[0].get());
    qor_pp_assert_that(nested->m_selector == U"h2").isTrue();
    qor_pp_assert_that(nested->m_declarations.size() == 1).isTrue();
    if(nested->m_declarations.size() != 1) return;

    qor_pp_assert_that(nested->m_declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(nested->m_declarations[0].m_value == U"red").isTrue();
}

qor_pp_test_case(cssParseNestedAtRule)
{
    //D142: a nested at-rule parses inside a qualified-rule block.
    CSSReader reader;
    auto sheet = reader(U"h1 { color: blue; @media screen { h2 { color: red; } } }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    QualifiedRule* rule = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(rule->m_rules.size() == 1).isTrue();
    if(rule->m_rules.size() != 1) return;

    qor_pp_assert_that(rule->m_rules[0]->GetType() == RuleType::at).isTrue();
    AtRule* nested = static_cast<AtRule*>(rule->m_rules[0].get());
    qor_pp_assert_that(nested->m_name == U"@media").isTrue();
    qor_pp_assert_that(nested->m_prelude == U"screen").isTrue();
    qor_pp_assert_that(nested->m_rules.size() == 1).isTrue();
    if(nested->m_rules.size() != 1) return;

    qor_pp_assert_that(nested->m_rules[0]->GetType() == RuleType::qualified).isTrue();
    QualifiedRule* inner = static_cast<QualifiedRule*>(nested->m_rules[0].get());
    qor_pp_assert_that(inner->m_selector == U"h2").isTrue();
}

qor_pp_test_case(cssParseNestedAmpersandSelector)
{
    //D142: & is a delim token kept verbatim in the nested selector text.
    CSSReader reader;
    auto sheet = reader(U"h1 { color: blue; &:hover { color: red; } }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    QualifiedRule* rule = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(rule->m_rules.size() == 1).isTrue();
    if(rule->m_rules.size() != 1) return;

    QualifiedRule* nested = static_cast<QualifiedRule*>(rule->m_rules[0].get());
    qor_pp_assert_that(nested->m_selector == U"&:hover").isTrue();
    qor_pp_assert_that(nested->m_declarations.size() == 1).isTrue();
    if(nested->m_declarations.size() != 1) return;

    qor_pp_assert_that(nested->m_declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(nested->m_declarations[0].m_value == U"red").isTrue();
}

qor_pp_test_case(cssParseDoublyNestedRule)
{
    //D142: nesting is recursive with no depth cap.
    CSSReader reader;
    auto sheet = reader(U"h1 { a { b { color: red; } } }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    QualifiedRule* outer = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(outer->m_rules.size() == 1).isTrue();
    if(outer->m_rules.size() != 1) return;

    QualifiedRule* middle = static_cast<QualifiedRule*>(outer->m_rules[0].get());
    qor_pp_assert_that(middle->m_selector == U"a").isTrue();
    qor_pp_assert_that(middle->m_rules.size() == 1).isTrue();
    if(middle->m_rules.size() != 1) return;

    QualifiedRule* inner = static_cast<QualifiedRule*>(middle->m_rules[0].get());
    qor_pp_assert_that(inner->m_selector == U"b").isTrue();
    qor_pp_assert_that(inner->m_declarations.size() == 1).isTrue();
    if(inner->m_declarations.size() != 1) return;

    qor_pp_assert_that(inner->m_declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(inner->m_declarations[0].m_value == U"red").isTrue();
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

qor_pp_test_case(cssRecoveryMalformedNestedRuleKeepsRestOfBlock)
{
    //D146: consume-a-rule stops at the end of the malformed rule's own
    //prelude + ';' or balanced block, so the rest of the enclosing block
    //still parses.
    CSSReader reader;
    auto sheet = reader(U"@media screen { @ ; q { color: blue } }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    AtRule* media = static_cast<AtRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(media->m_rules.size() == 1).isTrue();
    if(media->m_rules.size() != 1) return;
    qor_pp_assert_that(media->m_rules[0]->GetType() == RuleType::qualified).isTrue();
    QualifiedRule* q = static_cast<QualifiedRule*>(media->m_rules[0].get());
    qor_pp_assert_that(q->m_selector == U"q").isTrue();
}

qor_pp_test_case(cssRecoveryMalformedRuleSemicolonTerminated)
{
    //D146: a malformed block-less rule ends at its own nesting-0 ';' and the
    //following rule parses.
    CSSReader reader;
    auto sheet = reader(U"p; q { color: red }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    QualifiedRule* q = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(q->m_selector == U"q").isTrue();
}

qor_pp_test_case(cssRecoveryMalformedAtRuleInBlockKeepsRest)
{
    //D146: a malformed at-rule inside a block is consumed by recovery up to the
    //enclosing block's '}' (consumed > 0 path), so the rule's own declarations
    //survive and the following top-level rule still parses.
    CSSReader reader;
    auto sheet = reader(U"p { color: red; @bad } q { color: blue }");
    qor_pp_assert_that(sheet->m_rules.size() == 2).isTrue();
    if(sheet->m_rules.size() != 2) return;

    QualifiedRule* p = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(p->m_selector == U"p").isTrue();
    qor_pp_assert_that(p->m_declarations.size() == 1).isTrue();
    qor_pp_assert_that(p->m_rules.empty()).isTrue();

    QualifiedRule* q = static_cast<QualifiedRule*>(sheet->m_rules[1].get());
    qor_pp_assert_that(q->m_selector == U"q").isTrue();
}

qor_pp_test_case(cssRecoveryStrayTopLevelBraceClose)
{
    //D146: a stray top-level '}' is skipped, not a stylesheet failure.
    CSSReader reader;
    auto sheet = reader(U"h1 { color: red } } h2 { color: blue }");
    qor_pp_assert_that(sheet->m_rules.size() == 2).isTrue();
    if(sheet->m_rules.size() != 2) return;

    QualifiedRule* first = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    QualifiedRule* second = static_cast<QualifiedRule*>(sheet->m_rules[1].get());
    qor_pp_assert_that(first->m_selector == U"h1").isTrue();
    qor_pp_assert_that(second->m_selector == U"h2").isTrue();
}

qor_pp_test_case(cssRecoveryUnterminatedBlockAtEof)
{
    //The malformed rule is dropped at EOF; the model is otherwise intact.
    CSSReader reader;
    auto sheet = reader(U"h1 { color: red } h2 { color: blue");
    qor_pp_assert_that(sheet->m_rules.size() >= 1).isTrue();
    if(sheet->m_rules.empty()) return;

    QualifiedRule* first = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(first->m_selector == U"h1").isTrue();
}

qor_pp_test_case(cssRecoveryMalformedDeclarationKeepsRule)
{
    //D131 machinery unchanged: the malformed declaration drops, the rule
    //and its good declarations are kept.
    CSSReader reader;
    auto sheet = reader(U"p { color: red; 123: broken; margin: 0 }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    QualifiedRule* p = static_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(p->m_declarations.size() == 2).isTrue();
    if(p->m_declarations.size() != 2) return;
    qor_pp_assert_that(p->m_declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(p->m_declarations[1].m_name == U"margin").isTrue();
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

qor_pp_test_case(cssParseDeclarationListCommentsPreserved)
{
    auto declarations = qor::data::css::parseDeclarationList(U"/* lead */ color: blue; /* trail */");
    qor_pp_assert_that(declarations.size() == 1).isTrue();
    if(declarations.size() != 1) return;

    qor_pp_assert_that(declarations[0].m_name == U"color").isTrue();
    qor_pp_assert_that(declarations[0].m_value == U"blue").isTrue();
    qor_pp_assert_that(declarations[0].m_comment == U"/* lead */").isTrue();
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
