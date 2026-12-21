// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Interface tests for the exported ShapeContext: lifecycle, font stack, the
// context shaping API, feature stack and codepoint access.

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/shaping/interface/shape_context.h"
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

qor_pp_test_case(shapeContextConstructsANonNullContext)
{
    ShapeContext Context(0, 0);
    qor_pp_test_check(Context.Context() != 0);
    qor_pp_test_check(Context.Error() == QOR_PP_TS_SHAPE_ERROR_NONE);
}

qor_pp_test_case(shapeContextSizeOfIsPositive)
{
    qor_pp_test_check(ShapeContext::SizeOf() > 0);
}

qor_pp_test_case(shapeContextPushFontFromFileRejectsAMissingFile)
{
    ShapeContext Context(0, 0);
    qor_pp_test_check(Context.PushFontFromFile("definitely-not-a-real-font-file.ttf", 0) == 0);
}

qor_pp_test_case(shapeContextPushFontFromFileAcceptsRoboto)
{
    ShapeContext Context(0, 0);
    qor_pp_test_check(Context.PushFontFromFile(RobotoPath().c_str(), 0) != 0);
    qor_pp_test_check(Context.Error() == QOR_PP_TS_SHAPE_ERROR_NONE);
}

qor_pp_test_case(shapeContextShapesRobotoIntoASingleRun)
{
    ShapeContext Context(0, 0);
    qor_pp_test_check(Context.PushFontFromFile(RobotoPath().c_str(), 0) != 0);

    Context.Begin(QOR_PP_TS_DIRECTION_DONT_KNOW, QOR_PP_TS_LANGUAGE_DONT_KNOW);
    Context.Utf8("Roboto", 6, QOR_PP_TS_USER_ID_GENERATION_MODE_CODEPOINT_INDEX);
    Context.End();

    TS_run Run;
    int RunCount = 0;
    std::vector<int> Codepoints;
    while(Context.Run(&Run))
    {
        ++RunCount;
        TS_glyph *Glyph = 0;
        while(ShapeGlyphs::GlyphIteratorNext(&Run.Glyphs, &Glyph))
        {
            Codepoints.push_back((int)Glyph->Codepoint);
        }
    }

    qor_pp_test_check(RunCount == 1);
    qor_pp_test_check(Codepoints == std::vector<int>({82, 111, 98, 111, 116, 111}));
    qor_pp_test_check(Context.Error() == QOR_PP_TS_SHAPE_ERROR_NONE);
}

qor_pp_test_case(shapeContextFeatureStackPushAndPop)
{
    ShapeContext Context(0, 0);
    Context.PushFeature(QOR_PP_TS_FEATURE_TAG_kern, 0);
    qor_pp_test_check(Context.PopFeature(QOR_PP_TS_FEATURE_TAG_kern) != 0);
    qor_pp_test_check(Context.PopFeature(QOR_PP_TS_FEATURE_TAG_kern) == 0);
}

qor_pp_test_case(shapeContextCodepointIteratorWalksTheInput)
{
    ShapeContext Context(0, 0);
    qor_pp_test_check(Context.PushFontFromFile(RobotoPath().c_str(), 0) != 0);

    Context.Begin(QOR_PP_TS_DIRECTION_DONT_KNOW, QOR_PP_TS_LANGUAGE_DONT_KNOW);
    Context.Codepoint('A');
    Context.Codepoint('B');
    Context.Codepoint('C');
    Context.End();

    TS_shape_codepoint_iterator It = Context.CurrentCodepointsIterator();
    std::vector<int> Codepoints;
    TS_shape_codepoint Codepoint;
    int Index = 0;
    while(ShapeContext::CodepointIteratorIsValid(&It) && ShapeContext::CodepointIteratorNext(&It, &Codepoint, &Index))
    {
        Codepoints.push_back(Codepoint.Codepoint);
    }

    qor_pp_test_check(Codepoints == std::vector<int>({65, 66, 67}));
}

qor_pp_test_case(shapeContextGetShapeCodepointReturnsTheInputCodepoint)
{
    ShapeContext Context(0, 0);
    qor_pp_test_check(Context.PushFontFromFile(RobotoPath().c_str(), 0) != 0);

    Context.Begin(QOR_PP_TS_DIRECTION_DONT_KNOW, QOR_PP_TS_LANGUAGE_DONT_KNOW);
    Context.CodepointWithUserId('Z', 42);
    Context.End();

    TS_shape_codepoint Codepoint;
    qor_pp_test_check(Context.GetShapeCodepoint(0, &Codepoint) != 0);
    qor_pp_test_check(Codepoint.Codepoint == 'Z');
    qor_pp_test_check(Codepoint.UserId == 42);
    qor_pp_test_check(Context.GetShapeCodepoint(999, &Codepoint) == 0);
}