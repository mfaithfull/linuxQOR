// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Interface tests for the exported ShapeFont: file loading, validity, font
// metadata, name lookup, font counting and move semantics.

#include "src/configuration/configuration.h"

#include <string>
#include <vector>
#include <fstream>

#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/shaping/interface/shape_font.h"

using namespace qor;
using namespace qor::test;
using namespace qor::textshaping;

namespace {

    std::string RobotoPath()
    {
        return std::string(QOR_TEST_SHAPING_DATA_DIR) + "/sample-font-roboto-regular.ttf";
    }

    std::vector<char> ReadFileBytes(const std::string &Path)
    {
        std::ifstream In(Path, std::ios::binary);
        if(!In)
        {
            return std::vector<char>();
        }
        return std::vector<char>(std::istreambuf_iterator<char>(In), std::istreambuf_iterator<char>());
    }

}

qor_pp_test_case(shapeFontFromFileLoadsRoboto)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);
    qor_pp_test_check(Font.Font()->Blob != 0);
}

qor_pp_test_case(shapeFontFromFileRejectsAMissingFile)
{
    ShapeFont Font = ShapeFont::FromFile("definitely-not-a-real-font-file.ttf", 0, 0, 0);
    qor_pp_test_check(Font.IsValid() == 0);
}

qor_pp_test_case(shapeFontCountOfASingleTtfIsOne)
{
    std::vector<char> Data = ReadFileBytes(RobotoPath());
    qor_pp_test_check(!Data.empty());

    qor_pp_test_check(ShapeFont::Count(Data.data(), (int)Data.size()) == 1);
}

qor_pp_test_case(shapeFontGetInfo2ReportsTheRegularStyleFlag)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    TS_font_info2 Info = {};
    Info.Size = sizeof(TS_font_info2);
    Font.GetInfo2(&Info);

    qor_pp_test_check((Info.StyleFlags & QOR_PP_TS_FONT_STYLE_FLAG_REGULAR) != 0);
}

qor_pp_test_case(shapeFontLookupFontStringFindsTheFamilyName)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    char String[256] = {};
    int Length = Font.LookupFontString(QOR_PP_TS_FONT_INFO_STRING_ID_FAMILY,
        QOR_PP_TS_WINDOWS_LANGUAGE_ID_ENGLISH_UNITED_STATES, String, sizeof(String));

    qor_pp_test_check(Length > 0);
    qor_pp_test_check(String[0] != 0);
}

qor_pp_test_case(shapeFontVariationInfoIsReadable)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    int AxisCount = -1;
    int InstanceCount = -1;
    Font.GetVariationInfo(&AxisCount, &InstanceCount);

    qor_pp_test_check(AxisCount >= 0);
    qor_pp_test_check(InstanceCount >= 0);
}

qor_pp_test_case(shapeFontWindowsIdsForEnglishAreNonEmpty)
{
    TS_windows_language_id Ids[16] = {};
    int Count = ShapeFont::WindowsIdsForLanguage(QOR_PP_TS_LANGUAGE_ENGLISH, Ids, 16);

    qor_pp_test_check(Count > 0);
}

qor_pp_test_case(shapeFontMoveConstructionClearsTheSource)
{
    ShapeFont Source = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Source.IsValid() != 0);

    ShapeFont Moved(std::move(Source));

    qor_pp_test_check(Moved.IsValid() != 0);
    qor_pp_test_check(Source.Font()->Blob == 0);
}

qor_pp_test_case(shapeFontMoveAssignmentClearsTheSource)
{
    ShapeFont Target = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    ShapeFont Source = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Target.IsValid() != 0);
    qor_pp_test_check(Source.IsValid() != 0);

    Target = std::move(Source);

    qor_pp_test_check(Target.IsValid() != 0);
    qor_pp_test_check(Source.Font()->Blob == 0);
}