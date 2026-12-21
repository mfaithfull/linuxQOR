// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/utf8.h"

using namespace qor;
using namespace qor::test;

qor_pp_test_case(utf8FourByteRoundTrip)
{
    UTF8CodePage page;
    char8_t buffer[4] = { 0, 0, 0, 0 };
    char8_t* space = buffer;
    size_t available = 4;

    bool ok = page.Encode(CodePoint(0x1F600), space, available);

    qor_pp_assert_that(ok).isTrue();
    qor_pp_assert_that(static_cast<uint32_t>(buffer[0])).isEqualTo(0xF0);
    qor_pp_assert_that(static_cast<uint32_t>(buffer[1])).isEqualTo(0x9F);
    qor_pp_assert_that(static_cast<uint32_t>(buffer[2])).isEqualTo(0x98);
    qor_pp_assert_that(static_cast<uint32_t>(buffer[3])).isEqualTo(0x80);

    const char8_t* chars = buffer;
    size_t avail = 4;
    CodePoint cp = page.Decode(chars, avail);

    qor_pp_assert_that(cp.Value()).isEqualTo(0x1F600);
}

qor_pp_test_case(utf8OverlongTwoByteDecodesToReplacement)
{
    UTF8CodePage page;
    const char8_t bytes[2] = { 0xC0, 0x80 };
    const char8_t* chars = bytes;
    size_t available = 2;

    CodePoint cp = page.Decode(chars, available);

    qor_pp_assert_that(cp.Value()).isEqualTo(0xFFFD);
}

qor_pp_test_case(utf8OverlongThreeByteDecodesToReplacement)
{
    UTF8CodePage page;
    const char8_t bytes[3] = { 0xE0, 0x80, 0x80 };
    const char8_t* chars = bytes;
    size_t available = 3;

    CodePoint cp = page.Decode(chars, available);

    qor_pp_assert_that(cp.Value()).isEqualTo(0xFFFD);
}

qor_pp_test_case(utf8SurrogateHalfDecodesToReplacement)
{
    UTF8CodePage page;
    const char8_t bytes[3] = { 0xED, 0xA0, 0x80 };
    const char8_t* chars = bytes;
    size_t available = 3;

    CodePoint cp = page.Decode(chars, available);

    qor_pp_assert_that(cp.Value()).isEqualTo(0xFFFD);
}

qor_pp_test_case(utf8InvalidContinuationDecodesToReplacement)
{
    UTF8CodePage page;
    const char8_t bytes[2] = { 0xC3, 0x28 };
    const char8_t* chars = bytes;
    size_t available = 2;

    CodePoint cp = page.Decode(chars, available);

    qor_pp_assert_that(cp.Value()).isEqualTo(0xFFFD);
}

qor_pp_test_case(toUtf8FromUtf8RoundTripIncludingEmpty)
{
    const std::u32string empty;
    qor_pp_assert_that(ToUtf8(empty).empty()).isTrue();
    qor_pp_assert_that(FromUtf8(std::string()).empty()).isTrue();

    const std::u32string text = U"abc\u00e9\U0001F600";
    std::string utf8 = ToUtf8(text);
    qor_pp_assert_that(FromUtf8(utf8) == text).isTrue();
}