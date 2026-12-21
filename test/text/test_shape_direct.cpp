// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Interface tests for the exported ShapeDirect: scratchpad sizing, direct
// shaping of pushed glyphs and move semantics.

#include "src/configuration/configuration.h"

#include <string>
#include <vector>
#include <initializer_list>

#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/shaping/interface/shape_config.h"
#include "src/qor/essentials/text/shaping/interface/shape_direct.h"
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

    std::vector<int> ActiveCodepoints(ShapeGlyphs &Glyphs)
    {
        std::vector<int> Codepoints;
        TS_glyph_iterator It = Glyphs.ActiveGlyphs();
        TS_glyph *Glyph = 0;
        while(ShapeGlyphs::GlyphIteratorIsValid(&It) && ShapeGlyphs::GlyphIteratorNext(&It, &Glyph))
        {
            Codepoints.push_back((int)Glyph->Codepoint);
        }
        return Codepoints;
    }

}

qor_pp_test_case(shapeDirectSizeOfShapeScratchpadIsPositive)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);
    ShapeConfig Config(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);

    qor_pp_test_check(ShapeDirect::SizeOfShapeScratchpad(Config) > 0);
}

qor_pp_test_case(shapeDirectShapesPushedGlyphsLeftToRight)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    ShapeConfig Config(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);
    ShapeGlyphs Glyphs(Config, 0, 0);

    const std::initializer_list<int> Input = {82, 111, 98, 111, 116, 111};
    for(int Codepoint : Input)
    {
        qor_pp_test_check(Glyphs.PushGlyph(Font.Font(), Codepoint, 0) != 0);
    }

    ShapeDirect Direct(Config);
    TS_shape_error Error = Direct.Shape(Glyphs, QOR_PP_TS_DIRECTION_LTR);

    qor_pp_test_check(Error == QOR_PP_TS_SHAPE_ERROR_NONE);
    qor_pp_test_check(ActiveCodepoints(Glyphs) == std::vector<int>(Input));
}

qor_pp_test_case(shapeDirectMoveConstructionTransfersOwnership)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);
    ShapeConfig Config(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);

    ShapeDirect Direct(Config);
    ShapeDirect Moved(std::move(Direct));

    // The moved-to scratchpad is usable; shaping still completes cleanly.
    ShapeGlyphs Glyphs(Config, 0, 0);
    qor_pp_test_check(Glyphs.PushGlyph(Font.Font(), 'R', 0) != 0);
    qor_pp_test_check(Moved.Shape(Glyphs, QOR_PP_TS_DIRECTION_LTR) == QOR_PP_TS_SHAPE_ERROR_NONE);
}