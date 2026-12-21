// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Interface tests for the exported ShapeOther: UTF codec helpers, script
// direction/complexity/tag mapping and the font coverage test.

#include "src/configuration/configuration.h"

#include <string>

#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/shaping/interface/shape_font.h"
#include "src/qor/essentials/text/shaping/interface/shape_other.h"

using namespace qor;
using namespace qor::test;
using namespace qor::textshaping;

namespace {

    std::string RobotoPath()
    {
        return std::string(QOR_TEST_SHAPING_DATA_DIR) + "/sample-font-roboto-regular.ttf";
    }

}

qor_pp_test_case(shapeOtherDecodeUtf8DecodesAscii)
{
    const char Input[] = "A";
    TS_decode Result = ShapeOther::DecodeUtf8(Input, 1);

    qor_pp_test_check(Result.Valid == 1);
    qor_pp_test_check(Result.Codepoint == 'A');
    qor_pp_test_check(Result.SourceCharactersConsumed == 1);
}

qor_pp_test_case(shapeOtherDecodeUtf8DecodesATwoByteSequence)
{
    const char Input[] = {(char)0xC3, (char)0xA9};
    TS_decode Result = ShapeOther::DecodeUtf8(Input, 2);

    qor_pp_test_check(Result.Valid == 1);
    qor_pp_test_check(Result.Codepoint == 0xE9);
    qor_pp_test_check(Result.SourceCharactersConsumed == 2);
}

qor_pp_test_case(shapeOtherDecodeUtf8DecodesAThreeByteSequence)
{
    const char Input[] = {(char)0xE4, (char)0xB8, (char)0xAD};
    TS_decode Result = ShapeOther::DecodeUtf8(Input, 3);

    qor_pp_test_check(Result.Valid == 1);
    qor_pp_test_check(Result.Codepoint == 0x4E2D);
    qor_pp_test_check(Result.SourceCharactersConsumed == 3);
}

qor_pp_test_case(shapeOtherDecodeUtf8RejectsATruncatedSequence)
{
    const char Input[] = {(char)0xE4, (char)0xB8};
    TS_decode Result = ShapeOther::DecodeUtf8(Input, 2);

    qor_pp_test_check(Result.Valid == 0);
}

qor_pp_test_case(shapeOtherEncodeUtf8EncodesAscii)
{
    TS_encode_utf8 Result = ShapeOther::EncodeUtf8('A');

    qor_pp_test_check(Result.Valid == 1);
    qor_pp_test_check(Result.EncodedLength == 1);
    qor_pp_test_check(Result.Encoded[0] == 'A');
}

qor_pp_test_case(shapeOtherEncodeUtf8EncodesATwoByteCodepoint)
{
    TS_encode_utf8 Result = ShapeOther::EncodeUtf8(0xE9);

    qor_pp_test_check(Result.Valid == 1);
    qor_pp_test_check(Result.EncodedLength == 2);
    qor_pp_test_check((unsigned char)Result.Encoded[0] == 0xC3);
    qor_pp_test_check((unsigned char)Result.Encoded[1] == 0xA9);
}

qor_pp_test_case(shapeOtherUtf8RoundTripsCodepoints)
{
    const int Codepoints[] = {'A', 0xE9, 0x4E2D, 0x1F600};
    for(int Codepoint : Codepoints)
    {
        TS_encode_utf8 Encoded = ShapeOther::EncodeUtf8(Codepoint);
        qor_pp_test_check(Encoded.Valid == 1);

        TS_decode Decoded = ShapeOther::DecodeUtf8(Encoded.Encoded, Encoded.EncodedLength);
        qor_pp_test_check(Decoded.Valid == 1);
        qor_pp_test_check(Decoded.Codepoint == Codepoint);
    }
}

qor_pp_test_case(shapeOtherDecodeUtf16DecodesABmpCodepoint)
{
    const uint16_t Input[] = {0x0041};
    TS_decode Result = ShapeOther::DecodeUtf16(Input, 1, QOR_PP_TS_DECODE_UTF16_FLAG_NONE);

    qor_pp_test_check(Result.Valid == 1);
    qor_pp_test_check(Result.Codepoint == 0x41);
    qor_pp_test_check(Result.SourceCharactersConsumed == 1);
}

qor_pp_test_case(shapeOtherDecodeUtf16DecodesASurrogatePair)
{
    const uint16_t Input[] = {0xD83D, 0xDE00};
    TS_decode Result = ShapeOther::DecodeUtf16(Input, 2, QOR_PP_TS_DECODE_UTF16_FLAG_NONE);

    qor_pp_test_check(Result.Valid == 1);
    qor_pp_test_check(Result.Codepoint == 0x1F600);
    qor_pp_test_check(Result.SourceCharactersConsumed == 2);
}

qor_pp_test_case(shapeOtherScriptDirectionMatchesTheWritingSystem)
{
    qor_pp_test_check(ShapeOther::ScriptDirection(QOR_PP_TS_SCRIPT_LATIN) == QOR_PP_TS_DIRECTION_LTR);
    qor_pp_test_check(ShapeOther::ScriptDirection(QOR_PP_TS_SCRIPT_ARABIC) == QOR_PP_TS_DIRECTION_RTL);
    qor_pp_test_check(ShapeOther::ScriptDirection(QOR_PP_TS_SCRIPT_HEBREW) == QOR_PP_TS_DIRECTION_RTL);
}

qor_pp_test_case(shapeOtherScriptIsComplexFlagsComplexScripts)
{
    qor_pp_test_check(ShapeOther::ScriptIsComplex(QOR_PP_TS_SCRIPT_LATIN) == 0);
    qor_pp_test_check(ShapeOther::ScriptIsComplex(QOR_PP_TS_SCRIPT_ARABIC) != 0);
}

qor_pp_test_case(shapeOtherScriptTagToScriptMapsLatin)
{
    qor_pp_test_check(ShapeOther::ScriptTagToScript(QOR_PP_TS_SCRIPT_TAG_LATIN) == QOR_PP_TS_SCRIPT_LATIN);
}

qor_pp_test_case(shapeOtherCoverageTestReportsAFullyCoveredCodepoint)
{
    ShapeFont Font = ShapeFont::FromFile(RobotoPath().c_str(), 0, 0, 0);
    qor_pp_test_check(Font.IsValid() != 0);

    TS_font_coverage_test Test = {};
    ShapeOther::CoverageTestBegin(&Test, Font.Font());
    ShapeOther::CoverageTestCodepoint(&Test, 'A');
    int Result = ShapeOther::CoverageTestEnd(&Test);

    // CoverageTestEnd returns non-zero when every fed codepoint is covered.
    qor_pp_test_check(Result != 0);
}