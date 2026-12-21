// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages/utf16.h"

using namespace qor;
using namespace qor::test;

qor_pp_test_case(utf16SurrogatePairRoundTrip)
{
    UTF16CodePage page;
    char16_t buffer[4] = { 0, 0, 0, 0 };
    char16_t* space = buffer;
    size_t available = 4;

    bool ok = page.Encode(CodePoint(0x1F600), space, available);

    qor_pp_assert_that(ok).isTrue();
    qor_pp_assert_that(static_cast<uint32_t>(buffer[0])).isEqualTo(0xD83D);
    qor_pp_assert_that(static_cast<uint32_t>(buffer[1])).isEqualTo(0xDE00);

    const char16_t* chars = buffer;
    size_t avail = 2;
    CodePoint cp = page.Decode(chars, avail);

    qor_pp_assert_that(cp.Value()).isEqualTo(0x1F600);
}

qor_pp_test_case(utf16UnpairedHighSurrogateDecodesToReplacement)
{
    UTF16CodePage page;
    const char16_t lone[1] = { 0xD83D };
    const char16_t* chars = lone;
    size_t available = 1;

    CodePoint cp = page.Decode(chars, available);

    qor_pp_assert_that(cp.Value()).isEqualTo(0xFFFD);
}

qor_pp_test_case(utf16UnpairedLowSurrogateDecodesToReplacement)
{
    UTF16CodePage page;
    const char16_t lone[1] = { 0xDE00 };
    const char16_t* chars = lone;
    size_t available = 1;

    CodePoint cp = page.Decode(chars, available);

    qor_pp_assert_that(cp.Value()).isEqualTo(0xFFFD);
}

qor_pp_test_case(toUtf16FromUtf16RoundTripIncludingEmpty)
{
    const std::u32string empty;
    qor_pp_assert_that(ToUtf16(empty).empty()).isTrue();
    qor_pp_assert_that(FromUtf16(std::u16string()).empty()).isTrue();

    const std::u32string text = U"abc\u00e9\U0001F600";
    std::u16string utf16 = ToUtf16(text);
    qor_pp_assert_that(FromUtf16(utf16) == text).isTrue();
}