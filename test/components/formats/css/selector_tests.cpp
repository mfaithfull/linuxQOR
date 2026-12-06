// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <string>

#include "src/qor/tdd/tdd.h"
#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/css/css.h"

using namespace qor::data::model::css;

qor_pp_test_case(cssSelectorCompoundAndComplex)
{
    //D136: one complex selector, two compounds, explicit child combinator.
    auto list = qor::data::css::parseSelector(U"h1.foo > p");
    qor_pp_assert_that(list.m_selectors.size() == 1).isTrue();
    if(list.m_selectors.size() != 1) return;

    const ComplexSelector& complex = list.m_selectors[0];
    qor_pp_assert_that(complex.m_compounds.size() == 2).isTrue();
    qor_pp_assert_that(complex.m_combinators.size() == 1).isTrue();
    if(complex.m_compounds.size() != 2 || complex.m_combinators.size() != 1) return;

    qor_pp_assert_that(complex.m_combinators[0] == SelectorCombinator::Child).isTrue();

    const CompoundSelector& first = complex.m_compounds[0];
    qor_pp_assert_that(first.m_simple.size() == 2).isTrue();
    if(first.m_simple.size() != 2) return;
    qor_pp_assert_that(first.m_simple[0].m_kind == SimpleSelectorKind::Type).isTrue();
    qor_pp_assert_that(first.m_simple[0].m_name == U"h1").isTrue();
    qor_pp_assert_that(first.m_simple[1].m_kind == SimpleSelectorKind::Class).isTrue();
    qor_pp_assert_that(first.m_simple[1].m_name == U"foo").isTrue();

    const CompoundSelector& second = complex.m_compounds[1];
    qor_pp_assert_that(second.m_simple.size() == 1).isTrue();
    if(second.m_simple.size() != 1) return;
    qor_pp_assert_that(second.m_simple[0].m_kind == SimpleSelectorKind::Type).isTrue();
    qor_pp_assert_that(second.m_simple[0].m_name == U"p").isTrue();
}

qor_pp_test_case(cssSelectorListAndDescendant)
{
    //comma-separated list; whitespace between compounds is the descendant
    //combinator.
    auto list = qor::data::css::parseSelector(U"a, b c");
    qor_pp_assert_that(list.m_selectors.size() == 2).isTrue();
    if(list.m_selectors.size() != 2) return;

    qor_pp_assert_that(list.m_selectors[0].m_compounds.size() == 1).isTrue();
    qor_pp_assert_that(list.m_selectors[1].m_compounds.size() == 2).isTrue();
    if(list.m_selectors[1].m_compounds.size() != 2) return;
    qor_pp_assert_that(list.m_selectors[1].m_combinators.size() == 1).isTrue();
    if(list.m_selectors[1].m_combinators.size() != 1) return;
    qor_pp_assert_that(list.m_selectors[1].m_combinators[0] == SelectorCombinator::Descendant).isTrue();
}

qor_pp_test_case(cssSelectorCombinatorsAndUniversal)
{
    auto list = qor::data::css::parseSelector(U"* + a ~ b");
    qor_pp_assert_that(list.m_selectors.size() == 1).isTrue();
    if(list.m_selectors.size() != 1) return;

    const ComplexSelector& complex = list.m_selectors[0];
    qor_pp_assert_that(complex.m_compounds.size() == 3).isTrue();
    qor_pp_assert_that(complex.m_combinators.size() == 2).isTrue();
    if(complex.m_combinators.size() != 2) return;
    qor_pp_assert_that(complex.m_combinators[0] == SelectorCombinator::NextSibling).isTrue();
    qor_pp_assert_that(complex.m_combinators[1] == SelectorCombinator::SubsequentSibling).isTrue();
    qor_pp_assert_that(complex.m_compounds[0].m_simple[0].m_kind == SimpleSelectorKind::Universal).isTrue();
}

qor_pp_test_case(cssSelectorIdAndAttributeOps)
{
    auto list = qor::data::css::parseSelector(U"#main[a][a=b][a~=b][a|=b][a^=b][a$=b][a*=b][a=b i]");
    qor_pp_assert_that(list.m_selectors.size() == 1).isTrue();
    if(list.m_selectors.size() != 1) return;

    const CompoundSelector& compound = list.m_selectors[0].m_compounds[0];
    qor_pp_assert_that(compound.m_simple.size() == 9).isTrue();
    if(compound.m_simple.size() != 9) return;

    qor_pp_assert_that(compound.m_simple[0].m_kind == SimpleSelectorKind::Id).isTrue();
    qor_pp_assert_that(compound.m_simple[0].m_name == U"main").isTrue();

    qor_pp_assert_that(compound.m_simple[1].m_attribute.m_match == AttributeMatch::Exists).isTrue();
    qor_pp_assert_that(compound.m_simple[1].m_attribute.m_name == U"a").isTrue();
    qor_pp_assert_that(compound.m_simple[2].m_attribute.m_match == AttributeMatch::Equals).isTrue();
    qor_pp_assert_that(compound.m_simple[2].m_attribute.m_value == U"b").isTrue();
    qor_pp_assert_that(compound.m_simple[3].m_attribute.m_match == AttributeMatch::Includes).isTrue();
    qor_pp_assert_that(compound.m_simple[4].m_attribute.m_match == AttributeMatch::DashPrefix).isTrue();
    qor_pp_assert_that(compound.m_simple[5].m_attribute.m_match == AttributeMatch::Prefix).isTrue();
    qor_pp_assert_that(compound.m_simple[6].m_attribute.m_match == AttributeMatch::Suffix).isTrue();
    qor_pp_assert_that(compound.m_simple[7].m_attribute.m_match == AttributeMatch::Substring).isTrue();

    //the i flag clears case sensitivity; the default is sensitive.
    qor_pp_assert_that(compound.m_simple[2].m_attribute.m_caseSensitive == true).isTrue();
    qor_pp_assert_that(compound.m_simple[8].m_attribute.m_match == AttributeMatch::Equals).isTrue();
    qor_pp_assert_that(compound.m_simple[8].m_attribute.m_value == U"b").isTrue();
    qor_pp_assert_that(compound.m_simple[8].m_attribute.m_caseSensitive == false).isTrue();
}

qor_pp_test_case(cssSelectorAttributeCaseFlag)
{
    auto list = qor::data::css::parseSelector(U"[type=text i]");
    qor_pp_assert_that(list.m_selectors.size() == 1).isTrue();
    if(list.m_selectors.size() != 1) return;
    const CompoundSelector& compound = list.m_selectors[0].m_compounds[0];
    qor_pp_assert_that(compound.m_simple.size() == 1).isTrue();
    if(compound.m_simple.size() != 1) return;
    qor_pp_assert_that(compound.m_simple[0].m_attribute.m_name == U"type").isTrue();
    qor_pp_assert_that(compound.m_simple[0].m_attribute.m_value == U"text").isTrue();
    qor_pp_assert_that(compound.m_simple[0].m_attribute.m_caseSensitive == false).isTrue();
}

qor_pp_test_case(cssSelectorNthForms)
{
    //an+b arrives as dimension/delim/number, odd/even as idents (D136).
    struct { const char32_t* source; int32_t a; int32_t b; } forms[] = {
        {U":nth-child(2n+1)", 2, 1},
        {U":nth-child(odd)", 2, 1},
        {U":nth-child(even)", 2, 0},
        {U":nth-child(3)", 0, 3},
        {U":nth-child(-n+3)", -1, 3},
        {U":nth-child(+3n+1)", 3, 1},
        {U":nth-last-of-type(n)", 1, 0},
        {U":nth-child(2n + 1)", 2, 1}
    };

    for(const auto& form : forms)
    {
        auto list = qor::data::css::parseSelector(form.source);
        qor_pp_assert_that(list.m_selectors.size() == 1).isTrue();
        if(list.m_selectors.size() != 1) continue;
        const CompoundSelector& compound = list.m_selectors[0].m_compounds[0];
        qor_pp_assert_that(compound.m_simple.size() == 1).isTrue();
        if(compound.m_simple.size() != 1) continue;
        qor_pp_assert_that(compound.m_simple[0].m_kind == SimpleSelectorKind::PseudoClass).isTrue();
        qor_pp_assert_that(compound.m_simple[0].m_nth == Nth(form.a, form.b)).isTrue();
    }
}

qor_pp_test_case(cssSelectorNotIsNested)
{
    auto list = qor::data::css::parseSelector(U":is(a, :not(h1 > p))");
    qor_pp_assert_that(list.m_selectors.size() == 1).isTrue();
    if(list.m_selectors.size() != 1) return;

    const CompoundSelector& compound = list.m_selectors[0].m_compounds[0];
    qor_pp_assert_that(compound.m_simple.size() == 1).isTrue();
    if(compound.m_simple.size() != 1) return;

    const SimpleSelector& is = compound.m_simple[0];
    qor_pp_assert_that(is.m_name == U"is").isTrue();
    qor_pp_assert_that(is.m_arguments.size() == 1).isTrue();
    if(is.m_arguments.size() != 1) return;

    const SelectorList& argument = is.m_arguments[0];
    qor_pp_assert_that(argument.m_selectors.size() == 2).isTrue();
    if(argument.m_selectors.size() != 2) return;

    //:not holds one complex selector in its argument list.
    const ComplexSelector& notComplex = argument.m_selectors[1];
    qor_pp_assert_that(notComplex.m_compounds.size() == 1).isTrue();
    if(notComplex.m_compounds.size() != 1) return;
    const CompoundSelector& notCompound = notComplex.m_compounds[0];
    qor_pp_assert_that(notCompound.m_simple.size() == 1).isTrue();
    if(notCompound.m_simple.size() != 1) return;
    qor_pp_assert_that(notCompound.m_simple[0].m_name == U"not").isTrue();
    qor_pp_assert_that(notCompound.m_simple[0].m_arguments.size() == 1).isTrue();
    if(notCompound.m_simple[0].m_arguments.size() != 1) return;

    const SelectorList& notArgument = notCompound.m_simple[0].m_arguments[0];
    qor_pp_assert_that(notArgument.m_selectors.size() == 1).isTrue();
    if(notArgument.m_selectors.size() != 1) return;
    qor_pp_assert_that(notArgument.m_selectors[0].m_compounds.size() == 2).isTrue();
    if(notArgument.m_selectors[0].m_compounds.size() != 2) return;
    qor_pp_assert_that(notArgument.m_selectors[0].m_combinators[0] == SelectorCombinator::Child).isTrue();
}

qor_pp_test_case(cssSelectorPseudoElementFlagged)
{
    //D136: pseudo-elements parse into the AST as PseudoElement kind; the DOM
    //matcher never matches them.
    auto list = qor::data::css::parseSelector(U"h1::before");
    qor_pp_assert_that(list.m_selectors.size() == 1).isTrue();
    if(list.m_selectors.size() != 1) return;
    const CompoundSelector& compound = list.m_selectors[0].m_compounds[0];
    qor_pp_assert_that(compound.m_simple.size() == 2).isTrue();
    if(compound.m_simple.size() != 2) return;
    qor_pp_assert_that(compound.m_simple[1].m_kind == SimpleSelectorKind::PseudoElement).isTrue();
    qor_pp_assert_that(compound.m_simple[1].m_name == U"before").isTrue();
}

qor_pp_test_case(cssSelectorSimplePseudoClasses)
{
    auto list = qor::data::css::parseSelector(U":root:empty:first-child:only-of-type");
    qor_pp_assert_that(list.m_selectors.size() == 1).isTrue();
    if(list.m_selectors.size() != 1) return;
    const CompoundSelector& compound = list.m_selectors[0].m_compounds[0];
    qor_pp_assert_that(compound.m_simple.size() == 4).isTrue();
    if(compound.m_simple.size() != 4) return;
    qor_pp_assert_that(compound.m_simple[0].m_name == U"root").isTrue();
    qor_pp_assert_that(compound.m_simple[1].m_name == U"empty").isTrue();
    qor_pp_assert_that(compound.m_simple[2].m_name == U"first-child").isTrue();
    qor_pp_assert_that(compound.m_simple[3].m_name == U"only-of-type").isTrue();
}

qor_pp_test_case(cssSelectorWhereMatchesAliases)
{
    //D144: :where/:matches reuse the :is argument mechanism; the stored name
    //is the only distinction.
    auto list = qor::data::css::parseSelector(U":where(a, b)");
    qor_pp_assert_that(list.m_selectors.size() == 1).isTrue();
    if(list.m_selectors.size() != 1) return;
    const CompoundSelector& compound = list.m_selectors[0].m_compounds[0];
    qor_pp_assert_that(compound.m_simple.size() == 1).isTrue();
    if(compound.m_simple.size() != 1) return;
    const SimpleSelector& where = compound.m_simple[0];
    qor_pp_assert_that(where.m_name == U"where").isTrue();
    qor_pp_assert_that(where.m_arguments.size() == 1).isTrue();
    if(where.m_arguments.size() != 1) return;
    qor_pp_assert_that(where.m_arguments[0].m_selectors.size() == 2).isTrue();

    auto second = qor::data::css::parseSelector(U"c:matches(d)");
    qor_pp_assert_that(second.m_selectors.size() == 1).isTrue();
    if(second.m_selectors.size() != 1) return;
    const CompoundSelector& secondCompound = second.m_selectors[0].m_compounds[0];
    qor_pp_assert_that(secondCompound.m_simple.size() == 2).isTrue();
    if(secondCompound.m_simple.size() != 2) return;
    qor_pp_assert_that(secondCompound.m_simple[1].m_name == U"matches").isTrue();
    qor_pp_assert_that(secondCompound.m_simple[1].m_arguments.size() == 1).isTrue();
}

qor_pp_test_case(cssSelectorHasRelativeShape)
{
    //D144: :has takes a relative selector list; the leading combinator is
    //recorded on the ComplexSelector.
    auto list = qor::data::css::parseSelector(U":has(> .x)");
    qor_pp_assert_that(list.m_selectors.size() == 1).isTrue();
    if(list.m_selectors.size() != 1) return;
    const CompoundSelector& compound = list.m_selectors[0].m_compounds[0];
    qor_pp_assert_that(compound.m_simple.size() == 1).isTrue();
    if(compound.m_simple.size() != 1) return;
    const SimpleSelector& has = compound.m_simple[0];
    qor_pp_assert_that(has.m_name == U"has").isTrue();
    qor_pp_assert_that(has.m_arguments.size() == 1).isTrue();
    if(has.m_arguments.size() != 1) return;
    const SelectorList& argument = has.m_arguments[0];
    qor_pp_assert_that(argument.m_selectors.size() == 1).isTrue();
    if(argument.m_selectors.size() != 1) return;
    const ComplexSelector& relative = argument.m_selectors[0];
    qor_pp_assert_that(relative.m_hasLeading == true).isTrue();
    qor_pp_assert_that(relative.m_leading == SelectorCombinator::Child).isTrue();
    qor_pp_assert_that(relative.m_compounds.size() == 1).isTrue();
    if(relative.m_compounds.size() != 1) return;
    qor_pp_assert_that(relative.m_compounds[0].m_simple[0].m_kind == SimpleSelectorKind::Class).isTrue();

    auto plain = qor::data::css::parseSelector(U":has(.y)");
    qor_pp_assert_that(plain.m_selectors.size() == 1).isTrue();
    if(plain.m_selectors.size() != 1) return;
    const SimpleSelector& plainHas = plain.m_selectors[0].m_compounds[0].m_simple[0];
    qor_pp_assert_that(plainHas.m_arguments.size() == 1).isTrue();
    if(plainHas.m_arguments.size() != 1) return;
    qor_pp_assert_that(plainHas.m_arguments[0].m_selectors[0].m_hasLeading == false).isTrue();
}

qor_pp_test_case(cssSelectorNthOfArgument)
{
    //D144: optional "of <S>" tail on the nth pseudos.
    auto list = qor::data::css::parseSelector(U":nth-child(2n of .x)");
    qor_pp_assert_that(list.m_selectors.size() == 1).isTrue();
    if(list.m_selectors.size() != 1) return;
    const CompoundSelector& compound = list.m_selectors[0].m_compounds[0];
    qor_pp_assert_that(compound.m_simple.size() == 1).isTrue();
    if(compound.m_simple.size() != 1) return;
    const SimpleSelector& nth = compound.m_simple[0];
    qor_pp_assert_that(nth.m_nth == Nth(2, 0)).isTrue();
    qor_pp_assert_that(nth.m_arguments.size() == 1).isTrue();
    if(nth.m_arguments.size() != 1) return;
    const SelectorList& of = nth.m_arguments[0];
    qor_pp_assert_that(of.m_selectors.size() == 1).isTrue();
    if(of.m_selectors.size() != 1) return;
    qor_pp_assert_that(of.m_selectors[0].m_compounds.size() == 1).isTrue();
    if(of.m_selectors[0].m_compounds.size() != 1) return;
    qor_pp_assert_that(of.m_selectors[0].m_compounds[0].m_simple[0].m_kind == SimpleSelectorKind::Class).isTrue();
    qor_pp_assert_that(of.m_selectors[0].m_compounds[0].m_simple[0].m_name == U"x").isTrue();
}

qor_pp_test_case(cssSelectorNamedPseudoClassSet)
{
    //D144: the remaining Level 4 named pseudo-classes parse as zero-argument
    //PseudoClass entries.
    auto list = qor::data::css::parseSelector(U":any-link:link:visited:focus:focus-visible:focus-within:hover"
        U":active:target:checked:disabled:enabled:read-only:read-write:placeholder-shown:default:valid"
        U":invalid:in-range:out-of-range:required:optional:current:past:future");
    qor_pp_assert_that(list.m_selectors.size() == 1).isTrue();
    if(list.m_selectors.size() != 1) return;
    const CompoundSelector& compound = list.m_selectors[0].m_compounds[0];
    qor_pp_assert_that(compound.m_simple.size() == 25).isTrue();
    if(compound.m_simple.size() != 25) return;
    for(const SimpleSelector& simple : compound.m_simple)
    {
        qor_pp_assert_that(simple.m_kind == SimpleSelectorKind::PseudoClass).isTrue();
        qor_pp_assert_that(simple.m_arguments.empty()).isTrue();
    }
    qor_pp_assert_that(compound.m_simple[0].m_name == U"any-link").isTrue();
    qor_pp_assert_that(compound.m_simple[24].m_name == U"future").isTrue();
}

qor_pp_test_case(cssSelectorStructuralEquality)
{
    //D118: the AST compares structurally.
    auto first = qor::data::css::parseSelector(U"h1.foo > p[x=y]");
    auto second = qor::data::css::parseSelector(U"h1.foo > p[x=y]");
    auto third = qor::data::css::parseSelector(U"h1.foo > p[x=z]");
    qor_pp_assert_that(first == second).isTrue();
    qor_pp_assert_that(first == third).isFalse();
}

qor_pp_test_case(cssSelectorErrorsThrow)
{
    //D136: selector syntax errors are qor::Serious, not drop-rule recovery.
    const char32_t* badSelectors[] = {
        U":unknown",           //outside the subset
        U":lang(en)",          //functional :lang stays out of scope (D144)
        U":nth-col(2)",        //:nth-col stays out of scope (D144)
        U"a[foo",              //unclosed attribute selector
        U"a >",               //trailing combinator
        U"",                  //empty selector list
        U"h1 p >"              //trailing combinator in a list member
    };

    for(const char32_t* selector : badSelectors)
    {
        bool thrown = false;
        try
        {
            qor::data::css::parseSelector(selector);
        }
        catch(const qor::Serious&)
        {
            thrown = true;
        }
        qor_pp_assert_that(thrown).isTrue();
    }
}
