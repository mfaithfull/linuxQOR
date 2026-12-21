// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/codec/codepages.h"

using namespace qor;
using namespace qor::test;

qor_pp_test_case(isoLatin1MappedCodePointRoundTrip)
{
    ISOLatin1CodePage page;
    char8_t buffer[1] = { 0 };
    char8_t* space = buffer;
    size_t available = 1;

    bool ok = page.Encode(CodePoint(0xE9), space, available);

    qor_pp_assert_that(ok).isTrue();
    qor_pp_assert_that(static_cast<uint32_t>(buffer[0])).isEqualTo(0xE9);

    const char8_t* chars = buffer;
    size_t avail = 1;
    CodePoint cp = page.Decode(chars, avail);

    qor_pp_assert_that(cp.Value()).isEqualTo(0xE9);
}

qor_pp_test_case(isoLatin2MappedCodePointRoundTrip)
{
    ISOLatin2CodePage page;
    char8_t buffer[1] = { 0 };
    char8_t* space = buffer;
    size_t available = 1;

    bool ok = page.Encode(CodePoint(0xE9), space, available);

    qor_pp_assert_that(ok).isTrue();
    qor_pp_assert_that(static_cast<uint32_t>(buffer[0])).isEqualTo(0xE9);

    const char8_t* chars = buffer;
    size_t avail = 1;
    CodePoint cp = page.Decode(chars, avail);

    qor_pp_assert_that(cp.Value()).isEqualTo(0xE9);
}

qor_pp_test_case(iso8859_3MappedCodePointRoundTrip)
{
    ISO8859_3CodePage page;
    char8_t buffer[1] = { 0 };
    char8_t* space = buffer;
    size_t available = 1;

    bool ok = page.Encode(CodePoint(0xE9), space, available);

    qor_pp_assert_that(ok).isTrue();
    qor_pp_assert_that(static_cast<uint32_t>(buffer[0])).isEqualTo(0xE9);

    const char8_t* chars = buffer;
    size_t avail = 1;
    CodePoint cp = page.Decode(chars, avail);

    qor_pp_assert_that(cp.Value()).isEqualTo(0xE9);
}

qor_pp_test_case(iso8859_4MappedCodePointRoundTrip)
{
    ISO8859_4CodePage page;
    char8_t buffer[1] = { 0 };
    char8_t* space = buffer;
    size_t available = 1;

    bool ok = page.Encode(CodePoint(0xE9), space, available);

    qor_pp_assert_that(ok).isTrue();
    qor_pp_assert_that(static_cast<uint32_t>(buffer[0])).isEqualTo(0xE9);

    const char8_t* chars = buffer;
    size_t avail = 1;
    CodePoint cp = page.Decode(chars, avail);

    qor_pp_assert_that(cp.Value()).isEqualTo(0xE9);
}

qor_pp_test_case(isoLatin1HighBytePassesThrough)
{
    ISOLatin1CodePage page;
    const char8_t high[1] = { 0xA0 };
    const char8_t* chars = high;
    size_t available = 1;

    CodePoint cp = page.Decode(chars, available);

    qor_pp_assert_that(cp.Value()).isEqualTo(0xA0);
}

qor_pp_test_case(cRoundTripsFullByteRangeOnDecode)
{
    CCodePage page;

    for(uint32_t b = 0; b <= 0xFF; ++b)
    {
        const char unit[1] = { static_cast<char>(b) };
        const char* chars = unit;
        size_t available = 1;

        CodePoint cp = page.Decode(chars, available);

        qor_pp_assert_that(cp.Value()).isEqualTo(b);
    }

    for(uint32_t b = 0; b <= 0x7F; ++b)
    {
        char buffer[1] = { 0 };
        char* space = buffer;
        size_t available = 1;

        bool ok = page.Encode(CodePoint(b), space, available);
        qor_pp_assert_that(ok).isTrue();

        const char* chars = buffer;
        size_t avail = 1;
        CodePoint cp = page.Decode(chars, avail);

        qor_pp_assert_that(cp.Value()).isEqualTo(b);
    }
}

qor_pp_test_case(asciiRoundTripsFullByteRangeOnDecode)
{
    ASCIICodePage page;

    for(uint32_t b = 0; b <= 0xFF; ++b)
    {
        const char unit[1] = { static_cast<char>(b) };
        const char* chars = unit;
        size_t available = 1;

        CodePoint cp = page.Decode(chars, available);

        qor_pp_assert_that(cp.Value()).isEqualTo(b);
    }

    for(uint32_t b = 0; b <= 0x7F; ++b)
    {
        char buffer[1] = { 0 };
        char* space = buffer;
        size_t available = 1;

        bool ok = page.Encode(CodePoint(b), space, available);
        qor_pp_assert_that(ok).isTrue();

        const char* chars = buffer;
        size_t avail = 1;
        CodePoint cp = page.Decode(chars, avail);

        qor_pp_assert_that(cp.Value()).isEqualTo(b);
    }
}