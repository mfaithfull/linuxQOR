// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/qor/tdd/tdd.h"
#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/css/css.h"
#include "cssreader.h"

using namespace qor::data::model::css;

qor_pp_test_case(cssComponentValueFunctionArgs)
{
    //D140: a function token opens args until the matching ')'.
    auto values = qor::data::css::parseComponentValues(U"calc(1px + 2)");
    qor_pp_assert_that(values.size() == 1).isTrue();
    if(values.size() != 1) return;

    const ComponentValue& fn = values[0];
    qor_pp_assert_that(fn.m_kind == ComponentValueKind::Function).isTrue();
    qor_pp_assert_that(fn.m_text == U"calc").isTrue();
    qor_pp_assert_that(fn.m_children.size() == 5).isTrue();
    if(fn.m_children.size() != 5) return;

    qor_pp_assert_that(fn.m_children[0].m_kind == ComponentValueKind::Dimension).isTrue();
    qor_pp_assert_that(fn.m_children[0].m_number == 1.0).isTrue();
    qor_pp_assert_that(fn.m_children[0].m_text == U"px").isTrue();
    qor_pp_assert_that(fn.m_children[1].m_kind == ComponentValueKind::Whitespace).isTrue();
    qor_pp_assert_that(fn.m_children[2].m_kind == ComponentValueKind::Delim).isTrue();
    qor_pp_assert_that(fn.m_children[2].m_text == U"+").isTrue();
    qor_pp_assert_that(fn.m_children[3].m_kind == ComponentValueKind::Whitespace).isTrue();
    qor_pp_assert_that(fn.m_children[4].m_kind == ComponentValueKind::Number).isTrue();
    qor_pp_assert_that(fn.m_children[4].m_number == 2.0).isTrue();
}

qor_pp_test_case(cssComponentValueCommaFunction)
{
    //the tokenizer's comma kind maps 1:1 to a Delim child (D140).
    auto values = qor::data::css::parseComponentValues(U"rgb(1, 2, 3)");
    qor_pp_assert_that(values.size() == 1).isTrue();
    if(values.size() != 1) return;

    const ComponentValue& fn = values[0];
    qor_pp_assert_that(fn.m_kind == ComponentValueKind::Function).isTrue();
    qor_pp_assert_that(fn.m_text == U"rgb").isTrue();
    qor_pp_assert_that(fn.m_children.size() == 7).isTrue();
    if(fn.m_children.size() != 7) return;

    qor_pp_assert_that(fn.m_children[0].m_kind == ComponentValueKind::Number).isTrue();
    qor_pp_assert_that(fn.m_children[1].m_kind == ComponentValueKind::Delim).isTrue();
    qor_pp_assert_that(fn.m_children[1].m_text == U",").isTrue();
    qor_pp_assert_that(fn.m_children[2].m_kind == ComponentValueKind::Whitespace).isTrue();
    qor_pp_assert_that(fn.m_children[3].m_number == 2.0).isTrue();
    qor_pp_assert_that(fn.m_children[4].m_text == U",").isTrue();
    qor_pp_assert_that(fn.m_children[6].m_number == 3.0).isTrue();
}

qor_pp_test_case(cssComponentValueNestedBlocks)
{
    auto values = qor::data::css::parseComponentValues(U"[attr [x]]");
    qor_pp_assert_that(values.size() == 1).isTrue();
    if(values.size() != 1) return;

    const ComponentValue& block = values[0];
    qor_pp_assert_that(block.m_kind == ComponentValueKind::SimpleBlock).isTrue();
    qor_pp_assert_that(block.m_blockKind == ComponentValueBlockKind::SquareBracket).isTrue();
    qor_pp_assert_that(block.m_children.size() == 3).isTrue();
    if(block.m_children.size() != 3) return;
    qor_pp_assert_that(block.m_children[0].m_kind == ComponentValueKind::Ident).isTrue();
    qor_pp_assert_that(block.m_children[0].m_text == U"attr").isTrue();
    qor_pp_assert_that(block.m_children[2].m_kind == ComponentValueKind::SimpleBlock).isTrue();
    qor_pp_assert_that(block.m_children[2].m_children.size() == 1).isTrue();
    if(block.m_children[2].m_children.size() != 1) return;
    qor_pp_assert_that(block.m_children[2].m_children[0].m_text == U"x").isTrue();

    auto braces = qor::data::css::parseComponentValues(U"{a: b}");
    qor_pp_assert_that(braces.size() == 1).isTrue();
    if(braces.size() != 1) return;
    qor_pp_assert_that(braces[0].m_kind == ComponentValueKind::SimpleBlock).isTrue();
    qor_pp_assert_that(braces[0].m_blockKind == ComponentValueBlockKind::CurlyBrace).isTrue();
    qor_pp_assert_that(braces[0].m_children.size() == 4).isTrue();
    if(braces[0].m_children.size() != 4) return;
    qor_pp_assert_that(braces[0].m_children[1].m_kind == ComponentValueKind::Delim).isTrue();
    qor_pp_assert_that(braces[0].m_children[1].m_text == U":").isTrue();
}

qor_pp_test_case(cssComponentValueSimpleKinds)
{
    auto values = qor::data::css::parseComponentValues(U"#fff 50% url(foo.png) \"hi\"");
    qor_pp_assert_that(values.size() == 7).isTrue();
    if(values.size() != 7) return;

    qor_pp_assert_that(values[0].m_kind == ComponentValueKind::Hash).isTrue();
    qor_pp_assert_that(values[0].m_text == U"#fff").isTrue();
    qor_pp_assert_that(values[2].m_kind == ComponentValueKind::Percentage).isTrue();
    qor_pp_assert_that(values[2].m_number == 50.0).isTrue();
    qor_pp_assert_that(values[2].m_text == U"%").isTrue();
    //the url component keeps the whole url(...) span (D132).
    qor_pp_assert_that(values[4].m_kind == ComponentValueKind::Url).isTrue();
    qor_pp_assert_that(values[4].m_text == U"url(foo.png)").isTrue();
    //the string token text excludes the quotes.
    qor_pp_assert_that(values[6].m_kind == ComponentValueKind::String).isTrue();
    qor_pp_assert_that(values[6].m_text == U"hi").isTrue();
}

qor_pp_test_case(cssComponentValueWhitespacePreserved)
{
    //D126: whitespace runs are preserved as Whitespace children.
    auto values = qor::data::css::parseComponentValues(U"a  b");
    qor_pp_assert_that(values.size() == 3).isTrue();
    if(values.size() != 3) return;
    qor_pp_assert_that(values[1].m_kind == ComponentValueKind::Whitespace).isTrue();
    qor_pp_assert_that(values[1].m_text == U"  ").isTrue();
}

qor_pp_test_case(cssComponentValueViews)
{
    //D140: lazily-materialized views over a parsed Declaration value and a
    //QualifiedRule prelude; the view copies the source text.
    auto declarations = qor::data::css::parseDeclarationList(U"margin: 1px 2px");
    qor_pp_assert_that(declarations.size() == 1).isTrue();
    if(declarations.size() != 1) return;

    ComponentValues valueView(declarations[0]);
    const std::vector<ComponentValue>& value = valueView.get();
    qor_pp_assert_that(value.size() == 3).isTrue();
    if(value.size() != 3) return;
    qor_pp_assert_that(value[0].m_kind == ComponentValueKind::Dimension).isTrue();
    qor_pp_assert_that(value[2].m_number == 2.0).isTrue();

    CSSReader reader;
    auto sheet = reader(U"h1 > p { color: red }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;
    QualifiedRule* rule = dynamic_cast<QualifiedRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(rule != nullptr).isTrue();
    if(rule == nullptr) return;

    ComponentValues preludeView(*rule);
    const std::vector<ComponentValue>& prelude = preludeView.get();
    qor_pp_assert_that(prelude.size() == 5).isTrue();
    if(prelude.size() != 5) return;
    qor_pp_assert_that(prelude[0].m_text == U"h1").isTrue();
    qor_pp_assert_that(prelude[2].m_kind == ComponentValueKind::Delim).isTrue();
    qor_pp_assert_that(prelude[2].m_text == U">").isTrue();
}

qor_pp_test_case(cssComponentValueRoundTrip)
{
    //D118 shape: parse -> serialize -> parse compares equal.
    const char32_t* inputs[] = {
        U"calc(1px + 2)",
        U"rgb(1, 2, 3)",
        U"[attr [x]]",
        U"{a: b}",
        U"#fff 50% url(foo.png) \"hi\"",
        U"a  b"
    };

    for(const char32_t* input : inputs)
    {
        auto first = qor::data::css::parseComponentValues(input);
        auto text = qor::data::css::serializeComponentValues(first);
        auto second = qor::data::css::parseComponentValues(text);
        qor_pp_assert_that(first == second).isTrue();
    }
}

qor_pp_test_case(cssComponentValueErrorsThrow)
{
    //D140: component-value syntax errors are qor::Serious, not D125 recovery.
    const char32_t* badInputs[] = {
        U"calc(1px",     //unclosed function
        U")",            //stray close
        U"[a)",          //mismatched close
        U";",            //semicolon is not a component value
        U"@media"        //at-keyword is not a component value
    };

    for(const char32_t* input : badInputs)
    {
        bool thrown = false;
        try
        {
            qor::data::css::parseComponentValues(input);
        }
        catch(const qor::Serious&)
        {
            thrown = true;
        }
        qor_pp_assert_that(thrown).isTrue();
    }
}
