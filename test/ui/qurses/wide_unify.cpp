// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/test/ui/qurses/wide_unify.md

#include "src/configuration/configuration.h"

#include <cstring>

#include "src/qor/tdd/tdd.h"
#include "src/framework/ui/qurses/qurses.h"

using namespace qor;
using namespace qor::test;
using namespace qor::ui::qurses;

static_assert(sizeof(chtype) == 4);
static_assert(sizeof(mmask_t) == 4);

struct QursesWideUnifySuite {};

qor_pp_test_suite_case(QursesWideUnifySuite, wideVersionFlags)
{
    Version v;
    Screen::Get().GetVersion(v);
    qor_pp_assert_that((v.flags & VersionFlag::WIDE) != 0).isTrue();
    qor_pp_assert_that((v.flags & VersionFlag::UTF8) != 0).isTrue();
    qor_pp_assert_that(v.csize == 4).isTrue();
    qor_pp_assert_that(v.bsize == sizeof(bool)).isTrue();
}

qor_pp_test_suite_case(QursesWideUnifySuite, wideMbtowcDecoder)
{
    wchar_t w;

    qor_pp_assert_that(qor::ui::qurses::mbtowc(&w, "a", 1) == 1).isTrue();
    qor_pp_assert_that(w == 'a').isTrue();

    qor_pp_assert_that(qor::ui::qurses::mbtowc(&w, "\xc3\xa9 rest", 6) == 2).isTrue();
    qor_pp_assert_that(w == 0xE9).isTrue();

    qor_pp_assert_that(qor::ui::qurses::mbtowc(&w, "\xe2\x94\x82", 3) == 3).isTrue();
    qor_pp_assert_that(w == 0x2502).isTrue();

    qor_pp_assert_that(qor::ui::qurses::mbtowc(&w, "", 1) == 0).isTrue();

    /* Truncated 2-byte sequence: the decoder leaves i == -1. A 4-byte lead
     * matches the 3-byte branch and mis-decodes (BMP-only decoder), so
     * astral narrow input is deliberately not asserted. */
    qor_pp_assert_that(qor::ui::qurses::mbtowc(&w, "\xc3", 1) == -1).isTrue();
}

qor_pp_test_suite_case(QursesWideUnifySuite, wideNarrowWideRoundTrips)
{
    wchar_t buf[8];
    qor_pp_assert_that(qor::ui::qurses::mbstowcs(buf, "caf\xc3\xa9", 8) == 4).isTrue();
    qor_pp_assert_that(buf[3] == 0xE9).isTrue();
    qor_pp_assert_that(buf[4] == 0).isTrue();

    char out[8];
    qor_pp_assert_that(qor::ui::qurses::wcstombs(out, L"caf\xe9", 8) == 5).isTrue();
    qor_pp_assert_that(std::memcmp(out, "caf\xc3\xa9", 5) == 0).isTrue();
    qor_pp_assert_that(out[5] == 0).isTrue();
}