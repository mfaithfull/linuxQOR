// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Interface tests for the exported ShapeConfig: construction, sizing, UID,
// compression buffer sizes and move semantics.

#include "src/configuration/configuration.h"

#include <string>

#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/shaping/interface/shape_config.h"
#include "src/qor/essentials/text/shaping/interface/shape_font.h"

using namespace qor;
using namespace qor::test;
using namespace qor::textshaping;

namespace {

    std::string RobotoPath()
    {
        return std::string(QOR_TEST_SHAPING_DATA_DIR) + "/sample-font-roboto-regular.ttf";
    }

    bool UidEqual(const TS_uid &A, const TS_uid &B)
    {
        return A.Data[0] == B.Data[0] && A.Data[1] == B.Data[1] &&
               A.Data[2] == B.Data[2] && A.Data[3] == B.Data[3];
    }

}

qor_pp_test_case(shapeConfigConstructsANonNullConfig)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    ShapeConfig Config(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);
    qor_pp_test_check(Config.Config() != 0);
}

qor_pp_test_case(shapeConfigSizeOfIsPositive)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    qor_pp_test_check(ShapeConfig::SizeOf(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW) > 0);
}

qor_pp_test_case(shapeConfigUidIsStableForIdenticalInputs)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    ShapeConfig First(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);
    ShapeConfig Second(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);

    TS_uid FirstUid = {};
    TS_uid SecondUid = {};
    First.Uid(&FirstUid);
    Second.Uid(&SecondUid);

    qor_pp_test_check(UidEqual(FirstUid, SecondUid));
}

qor_pp_test_case(shapeConfigCompressBufferSizesArePositive)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    ShapeConfig Config(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);

    int MaximumOutputSize = 0;
    int ScratchSize = 0;
    Config.CompressBufferSizes(&MaximumOutputSize, &ScratchSize);

    qor_pp_test_check(ScratchSize > 0);
}

qor_pp_test_case(shapeConfigMoveConstructionTransfersOwnership)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    ShapeConfig Config(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);
    ShapeConfig Moved(std::move(Config));

    qor_pp_test_check(Moved.Config() != 0);
    qor_pp_test_check(Config.Config() == 0);
}

qor_pp_test_case(shapeConfigMoveAssignmentTransfersOwnership)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    ShapeConfig Target(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);
    ShapeConfig Source(Font.Font(), QOR_PP_TS_SCRIPT_LATIN, QOR_PP_TS_LANGUAGE_DONT_KNOW, 0, 0);

    Target = std::move(Source);

    qor_pp_test_check(Target.Config() != 0);
    qor_pp_test_check(Source.Config() == 0);
}