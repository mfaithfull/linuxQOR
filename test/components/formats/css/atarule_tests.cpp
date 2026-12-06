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

qor_pp_test_case(cssParseMediaRule)
{
    CSSReader reader;
    auto sheet = reader(U"@media screen and (min-width: 100px) { h1 { color: blue; } }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    qor_pp_assert_that(sheet->m_rules[0]->GetType() == RuleType::at).isTrue();
    AtRule* atRule = static_cast<AtRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(atRule->m_kind == AtRuleKind::Media).isTrue();

    MediaRule* media = static_cast<MediaRule*>(atRule);
    qor_pp_assert_that(media->m_queries.size() == 1).isTrue();
    if(media->m_queries.size() == 1)
    {
        const MediaQuery& query = media->m_queries[0];
        qor_pp_assert_that(query.m_modifier == MediaQuery::Modifier::None).isTrue();
        qor_pp_assert_that(query.m_type == U"screen").isTrue();
        //and + (min-width: 100px) as component values (D140 view).
        qor_pp_assert_that(query.m_condition.size() == 3).isTrue();
        if(query.m_condition.size() == 3)
        {
            qor_pp_assert_that(query.m_condition[0].m_kind == ComponentValueKind::Ident).isTrue();
            qor_pp_assert_that(query.m_condition[0].m_text == U"and").isTrue();
            qor_pp_assert_that(query.m_condition[2].m_kind == ComponentValueKind::SimpleBlock).isTrue();
        }
    }

    qor_pp_assert_that(media->m_rules.size() == 1).isTrue();
    if(media->m_rules.size() == 1)
    {
        qor_pp_assert_that(media->m_rules[0]->GetType() == RuleType::qualified).isTrue();
    }
}

qor_pp_test_case(cssParseMediaRuleBareFeatureQuery)
{
    CSSReader reader;
    auto sheet = reader(U"@media (min-width: 100px) { h1 { color: blue; } }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    MediaRule* media = static_cast<MediaRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(media->m_queries.size() == 1).isTrue();
    if(media->m_queries.size() == 1)
    {
        //bare (feature) query: empty type text, condition carries the block.
        qor_pp_assert_that(media->m_queries[0].m_type.empty()).isTrue();
        qor_pp_assert_that(media->m_queries[0].m_condition.size() == 1).isTrue();
        if(!media->m_queries[0].m_condition.empty())
        {
            qor_pp_assert_that(media->m_queries[0].m_condition[0].m_kind == ComponentValueKind::SimpleBlock).isTrue();
        }
    }
}

qor_pp_test_case(cssParseSupportsRule)
{
    CSSReader reader;
    auto sheet = reader(U"@supports (display: grid) { h1 { color: blue; } }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    AtRule* atRule = static_cast<AtRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(atRule->m_kind == AtRuleKind::Supports).isTrue();

    SupportsRule* supports = static_cast<SupportsRule*>(atRule);
    qor_pp_assert_that(supports->m_condition.size() == 1).isTrue();
    if(!supports->m_condition.empty())
    {
        qor_pp_assert_that(supports->m_condition[0].m_kind == ComponentValueKind::SimpleBlock).isTrue();
    }
    qor_pp_assert_that(supports->m_rules.size() == 1).isTrue();
}

qor_pp_test_case(cssParseImportRule)
{
    CSSReader reader;
    auto sheet = reader(U"@import url(\"a.css\") print;");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    AtRule* atRule = static_cast<AtRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(atRule->m_kind == AtRuleKind::Import).isTrue();

    ImportRule* import = static_cast<ImportRule*>(atRule);
    qor_pp_assert_that(import->m_url == U"a.css").isTrue();
    qor_pp_assert_that(import->m_media.size() == 1).isTrue();
    if(import->m_media.size() == 1)
    {
        qor_pp_assert_that(import->m_media[0].m_type == U"print").isTrue();
    }
}

qor_pp_test_case(cssParseImportRuleLayerTailStaysUntyped)
{
    CSSReader reader;
    auto sheet = reader(U"@import url(\"a.css\") layer;");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    ImportRule* import = static_cast<ImportRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(import->m_kind == AtRuleKind::Import).isTrue();
    qor_pp_assert_that(import->m_url == U"a.css").isTrue();
    //layer flags are out of scope: media stays empty, text round-trips.
    qor_pp_assert_that(import->m_media.empty()).isTrue();
}

qor_pp_test_case(cssParseFontFaceRule)
{
    CSSReader reader;
    auto sheet = reader(U"@font-face { src: url(x); }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    AtRule* atRule = static_cast<AtRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(atRule->m_kind == AtRuleKind::FontFace).isTrue();
    qor_pp_assert_that(atRule->m_declarations.size() == 1).isTrue();
    if(atRule->m_declarations.size() == 1)
    {
        qor_pp_assert_that(atRule->m_declarations[0].m_name == U"src").isTrue();
    }
}

qor_pp_test_case(cssParseKeyframesRule)
{
    CSSReader reader;
    auto sheet = reader(U"@keyframes spin { from { opacity: 0; } to { opacity: 1; } }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    AtRule* atRule = static_cast<AtRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(atRule->m_kind == AtRuleKind::Keyframes).isTrue();

    KeyframesRule* keyframes = static_cast<KeyframesRule*>(atRule);
    qor_pp_assert_that(keyframes->m_name == U"spin").isTrue();

    //keyframe rules stay nested QualifiedRules with key-list selector text.
    qor_pp_assert_that(keyframes->m_rules.size() == 2).isTrue();
    if(keyframes->m_rules.size() == 2)
    {
        qor_pp_assert_that(keyframes->m_rules[0]->GetType() == RuleType::qualified).isTrue();
        QualifiedRule* from = static_cast<QualifiedRule*>(keyframes->m_rules[0].get());
        qor_pp_assert_that(from->m_selector == U"from").isTrue();
        QualifiedRule* to = static_cast<QualifiedRule*>(keyframes->m_rules[1].get());
        qor_pp_assert_that(to->m_selector == U"to").isTrue();
    }
}

qor_pp_test_case(cssParseMalformedTypedPreludeKeepsRule)
{
    //D141: a malformed typed prelude leaves the typed fields empty, never
    //throws, never drops: the rule keeps its generic text and round-trips.
    CSSReader reader;
    CSSWriter writer;
    auto sheet = reader(U"@media screen,, print { color: green; }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    AtRule* atRule = static_cast<AtRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(atRule->m_kind == AtRuleKind::Media).isTrue();
    MediaRule* media = static_cast<MediaRule*>(atRule);
    qor_pp_assert_that(media->m_queries.empty()).isTrue();
    qor_pp_assert_that(atRule->m_prelude == U"screen,, print").isTrue();

    std::u32string text = writer(sheet.operator->());
    auto second = reader(text);
    qor_pp_assert_that(*sheet == *second).isTrue();
}

qor_pp_test_case(cssParseMalformedImportPreludeKeepsRule)
{
    CSSReader reader;
    auto sheet = reader(U"@import foo;");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    AtRule* atRule = static_cast<AtRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(atRule->m_kind == AtRuleKind::Import).isTrue();
    ImportRule* import = static_cast<ImportRule*>(atRule);
    qor_pp_assert_that(import->m_url.empty()).isTrue();
    qor_pp_assert_that(atRule->m_prelude == U"foo").isTrue();
}

qor_pp_test_case(cssParseUnknownAtRuleStaysGeneric)
{
    CSSReader reader;
    auto sheet = reader(U"@unknown foo { color: green; }");
    qor_pp_assert_that(sheet->m_rules.size() == 1).isTrue();
    if(sheet->m_rules.size() != 1) return;

    AtRule* atRule = static_cast<AtRule*>(sheet->m_rules[0].get());
    qor_pp_assert_that(atRule->m_kind == AtRuleKind::Generic).isTrue();
    qor_pp_assert_that(atRule->m_name == U"@unknown").isTrue();
    qor_pp_assert_that(atRule->m_prelude == U"foo").isTrue();
}

qor_pp_test_case(cssRoundTripMediaRule)
{
    qor_pp_assert_that(RoundTrip(U"@media screen and (min-width: 100px) { h1 { color: blue; } }")).isTrue();
}

qor_pp_test_case(cssRoundTripSupportsRule)
{
    qor_pp_assert_that(RoundTrip(U"@supports (display: grid) { h1 { color: blue; } }")).isTrue();
}

qor_pp_test_case(cssRoundTripImportRule)
{
    qor_pp_assert_that(RoundTrip(U"@import url(\"a.css\") print;")).isTrue();
}

qor_pp_test_case(cssRoundTripFontFaceRule)
{
    qor_pp_assert_that(RoundTrip(U"@font-face { src: url(x); }")).isTrue();
}

qor_pp_test_case(cssRoundTripKeyframesRule)
{
    qor_pp_assert_that(RoundTrip(U"@keyframes spin { from { opacity: 0; } to { opacity: 1; } }")).isTrue();
}
