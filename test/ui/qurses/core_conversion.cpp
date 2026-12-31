// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/test/ui/qurses/core_conversion.md

#include "src/configuration/configuration.h"

#include <cstdio>
#include <cstring>

#include "src/qor/tdd/tdd.h"
#include "src/framework/ui/qurses/qurses.h"

/* ERR/OK are still macros in core/internal.h; undefine them so the
 * qor::ui::qurses constexpr constants resolve. KEY_MIN/KEY_MAX/KEY_LEFT
 * stay bare macros (internal.h defines them; the values match keys.h). */
#undef ERR
#undef OK

using namespace qor;
using namespace qor::test;
using namespace qor::ui::qurses;

struct QursesCoreConversionSuite {};

qor_pp_test_suite_case(QursesCoreConversionSuite, coreKeySurface)
{
    qor_pp_assert_that(HasKey(KEY_MIN) == true).isTrue();
    qor_pp_assert_that(HasKey(KEY_MAX) == true).isTrue();
    qor_pp_assert_that(HasKey(KEY_MIN - 1) == false).isTrue();
    qor_pp_assert_that(HasKey(KEY_MAX + 1) == false).isTrue();
    qor_pp_assert_that(HasKey('A') == false).isTrue();

    qor_pp_assert_that(std::strcmp(KeyName('A'), "A") == 0).isTrue();
    qor_pp_assert_that(KeyName(KEY_LEFT) != nullptr).isTrue();
    qor_pp_assert_that(std::strcmp(KeyName(KEY_LEFT), "UNKNOWN KEY") != 0).isTrue();

    qor_pp_assert_that(std::strcmp(Unctrl('A'), "A") == 0).isTrue();
    qor_pp_assert_that(std::strcmp(Unctrl(0x07), "^G") == 0).isTrue();
    qor_pp_assert_that(std::strcmp(Unctrl(0x7f), "^?") == 0).isTrue();
}

qor_pp_test_suite_case(QursesCoreConversionSuite, coreScreenPreInitscr)
{
    Screen& s = Screen::Get();
    qor_pp_assert_that(!s.alive()).isTrue();
    qor_pp_assert_that(!s.IsEndWin()).isTrue();
    qor_pp_assert_that(s.SetTabSize(0) == ERR).isTrue();
    qor_pp_assert_that(CursesVersion() != nullptr).isTrue();
    qor_pp_assert_that(std::strncmp(CursesVersion(), "PDCurses ", 8) == 0).isTrue();
}

qor_pp_test_suite_case(QursesCoreConversionSuite, corePutWinGetWinRoundTrip)
{
    Window* src = Window::CreateDetached(4, 10);
    qor_pp_assert_that(src != nullptr).isTrue();

    src->Line(0)[0] = 'A';
    src->Line(1)[3] = 'B';
    src->Line(3)[9] = 'C';
    src->AttrSet(A_BOLD);

    FILE* f = std::tmpfile();
    qor_pp_assert_that(f != nullptr).isTrue();
    qor_pp_assert_that(src->PutWin(f) == OK).isTrue();

    /* The dump begins with the "QPD" marker + version byte 1. */
    std::fseek(f, 0, SEEK_SET);
    char hdr[4];
    qor_pp_assert_that(std::fread(hdr, 4, 1, f) == 1).isTrue();
    qor_pp_assert_that(std::memcmp(hdr, "QPD", 3) == 0).isTrue();
    qor_pp_assert_that(static_cast<unsigned char>(hdr[3]) == 1).isTrue();

    std::fseek(f, 0, SEEK_SET);
    Window* dst = Window::GetWin(f);
    qor_pp_assert_that(dst != nullptr).isTrue();

    int y, x;
    dst->GetMaxY(y, x);
    qor_pp_assert_that(y == 4).isTrue();
    qor_pp_assert_that(x == 10).isTrue();
    dst->GetBegYx(y, x);
    qor_pp_assert_that(y == 0).isTrue();
    qor_pp_assert_that(x == 0).isTrue();

    qor_pp_assert_that((dst->Line(0)[0] & A_CHARTEXT) == 'A').isTrue();
    qor_pp_assert_that((dst->Line(1)[3] & A_CHARTEXT) == 'B').isTrue();
    qor_pp_assert_that((dst->Line(3)[9] & A_CHARTEXT) == 'C').isTrue();
    qor_pp_assert_that(dst->Attr() == A_BOLD).isTrue();
    qor_pp_assert_that(dst->IsWinTouched()).isTrue();

    qor_pp_assert_that(dst->DelWin() == OK).isTrue();
    qor_pp_assert_that(src->DelWin() == OK).isTrue();
    qor_pp_assert_that(std::fclose(f) == 0).isTrue();
}

qor_pp_test_suite_case(QursesCoreConversionSuite, coreOldFormatRejection)
{
    FILE* f = std::tmpfile();
    qor_pp_assert_that(f != nullptr).isTrue();

    /* Write an old-format header: "PDC" + version 1 + some bytes. */
    const char old_marker[] = "PDC";
    qor_pp_assert_that(std::fwrite(old_marker, 3, 1, f) == 1).isTrue();
    unsigned char ver = 1;
    qor_pp_assert_that(std::fwrite(&ver, 1, 1, f) == 1).isTrue();
    unsigned char dummy[8] = {};
    qor_pp_assert_that(std::fwrite(dummy, 8, 1, f) == 1).isTrue();

    std::fflush(f);
    std::fseek(f, 0, SEEK_SET);

    Window* dst = Window::GetWin(f);
    qor_pp_assert_that(dst == nullptr).isTrue();

    qor_pp_assert_that(std::fclose(f) == 0).isTrue();
}

qor_pp_test_suite_case(QursesCoreConversionSuite, coreSubwindowLineSharing)
{
    Window* par = Window::CreateDetached(6, 20);
    qor_pp_assert_that(par != nullptr).isTrue();

    Window* sub = Window::CreateSub(par, 1, 2, 3, 10);
    qor_pp_assert_that(sub != nullptr).isTrue();
    qor_pp_assert_that(sub->IsSubWin()).isTrue();

    /* createSub(par, 1, 2, 3, 10): sub->_y[0] = par->_y[3] + 10, so the
     * write through the parent at (3, 10) is visible in the sub at (0, 0). */
    par->Line(3)[10] = 'X';

    FILE* f = std::tmpfile();
    qor_pp_assert_that(f != nullptr).isTrue();
    qor_pp_assert_that(sub->PutWin(f) == OK).isTrue();

    /* Verify the dump has 2 records (parent + sub). */
    std::fseek(f, 0, SEEK_SET);
    char hdr[4];
    qor_pp_assert_that(std::fread(hdr, 4, 1, f) == 1).isTrue();
    qor_pp_assert_that(std::memcmp(hdr, "QPD", 3) == 0).isTrue();
    std::uint32_t count;
    unsigned char cnt_bytes[4];
    qor_pp_assert_that(std::fread(cnt_bytes, 4, 1, f) == 1).isTrue();
    count = static_cast<std::uint32_t>(cnt_bytes[0])
          | (static_cast<std::uint32_t>(cnt_bytes[1]) << 8)
          | (static_cast<std::uint32_t>(cnt_bytes[2]) << 16)
          | (static_cast<std::uint32_t>(cnt_bytes[3]) << 24);
    qor_pp_assert_that(count == 2).isTrue();

    std::fseek(f, 0, SEEK_SET);
    Window* sub2 = Window::GetWin(f);
    qor_pp_assert_that(sub2 != nullptr).isTrue();
    qor_pp_assert_that(sub2->IsSubWin()).isTrue();

    /* Resolve the parent before any DelWin so the pointer stays valid. */
    Window* par2 = sub2->Parent();
    qor_pp_assert_that(par2 != nullptr).isTrue();

    qor_pp_assert_that(sub2->Line(0) == par2->Line(3) + 10).isTrue();

    par2->Line(3)[10] = 'Y';
    qor_pp_assert_that((sub2->Line(0)[0] & A_CHARTEXT) == 'Y').isTrue();

    int gy, gx;
    sub2->GetMaxY(gy, gx);
    qor_pp_assert_that(gy == 1).isTrue();
    qor_pp_assert_that(gx == 2).isTrue();
    sub2->GetBegYx(gy, gx);
    qor_pp_assert_that(gy == 3).isTrue();
    qor_pp_assert_that(gx == 10).isTrue();

    /* Teardown: child before parent. */
    sub2->DelWin();
    qor_pp_assert_that(par2->DelWin() == OK).isTrue();

    qor_pp_assert_that(sub->DelWin() == OK).isTrue();
    qor_pp_assert_that(par->DelWin() == OK).isTrue();
    qor_pp_assert_that(std::fclose(f) == 0).isTrue();
}