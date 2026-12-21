// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Interface tests for the exported ShapeGlyphs: glyph storage, codepoint-to-glyph
// lookup, pushing glyphs, the active-glyph iterator and storage lifecycle.

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/shaping/interface/shape_config.h"
#include "src/qor/essentials/text/shaping/interface/shape_font.h"
#include "src/qor/essentials/text/shaping/interface/shape_glyphs.h"

using namespace qor;
using namespace qor::test;
using namespace qor::textshaping;

namespace {

    std::string RobotoPath()
    {
        return std::string(QOR_TEST_SHAPING_DATA_DIR) + "/sample-font-roboto-regular.ttf";
    }

}

qor_pp_test_case(shapeGlyphsCodepointToGlyphIdResolvesRobotoR)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    qor_pp_test_check(ShapeGlyphs::CodepointToGlyphId(Font.Font(), 'R') == 54);
}

qor_pp_test_case(shapeGlyphsPushGlyphRecordsCodepointIdAndUserId)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    ShapeConfig Config(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);
    ShapeGlyphs Glyphs(Config, 0, 0);

    qor_pp_test_check(Glyphs.Storage() != 0);

    TS_glyph *Glyph = Glyphs.PushGlyph(Font.Font(), 'R', 7);
    qor_pp_test_check(Glyph != 0);
    qor_pp_test_check(Glyph->Codepoint == (uint32_t)'R');
    qor_pp_test_check(Glyph->Id == 54);
    qor_pp_test_check(Glyph->UserIdOrCodepointIndex == 7);
}

qor_pp_test_case(shapeGlyphsActiveGlyphIteratorWalksPushedGlyphs)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    ShapeConfig Config(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);
    ShapeGlyphs Glyphs(Config, 0, 0);

    Glyphs.PushGlyph(Font.Font(), 'R', 0);
    Glyphs.PushGlyph(Font.Font(), 'o', 1);

    TS_glyph_iterator It = Glyphs.ActiveGlyphs();
    std::vector<int> Codepoints;
    TS_glyph *Glyph = 0;
    while(ShapeGlyphs::GlyphIteratorIsValid(&It) && ShapeGlyphs::GlyphIteratorNext(&It, &Glyph))
    {
        Codepoints.push_back((int)Glyph->Codepoint);
    }

    qor_pp_test_check(Codepoints == std::vector<int>({82, 111}));
}

qor_pp_test_case(shapeGlyphsClearActiveGlyphsEmptiesTheActiveSet)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    ShapeConfig Config(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);
    ShapeGlyphs Glyphs(Config, 0, 0);

    Glyphs.PushGlyph(Font.Font(), 'R', 0);
    Glyphs.ClearActiveGlyphs();

    TS_glyph_iterator It = Glyphs.ActiveGlyphs();
    qor_pp_test_check(ShapeGlyphs::GlyphIteratorIsValid(&It) == 0);
}

qor_pp_test_case(shapeGlyphsFreeAllGlyphsResetsTheStorage)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    ShapeConfig Config(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);
    ShapeGlyphs Glyphs(Config, 0, 0);

    Glyphs.PushGlyph(Font.Font(), 'R', 0);
    Glyphs.FreeAllGlyphs();

    TS_glyph_iterator It = Glyphs.ActiveGlyphs();
    qor_pp_test_check(ShapeGlyphs::GlyphIteratorIsValid(&It) == 0);
}