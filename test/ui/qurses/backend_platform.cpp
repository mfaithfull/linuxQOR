// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/test/ui/qurses/backend_platform.md

#include "src/configuration/configuration.h"

#include "src/qor/tdd/tdd.h"
#include "src/qor/memory/reference/newref.h"
#include "src/framework/ui/qurses/qurses.h"

/* The source's #ifdef XCURSES gate becomes the platform macro: the concrete
 * backend of the current OS is constructed and installed through the
 * injection seam (Screen::SetPlatform), replacing the removed factory. */
#ifdef _WIN32
#include "src/platform/os/windows/ui/qurses/wincon_platform.h"
#else
#include "src/platform/os/linux/ui/x/qurses/x11_platform.h"
#endif

using namespace qor;
using namespace qor::test;
using namespace qor::ui::qurses;

struct QursesBackendPlatformSuite {};

static Platform& InstallBackendPlatform()
{
    /* The new_ref handle owns the platform object and the Screen singleton
     * holds the injected raw pointer, so the handle needs process lifetime
     * (cf. qurseswin.cpp keeping its handle in an m_platform member); a bare
     * raw pointer lets the temporary handle free the object before injection. */
#ifdef _WIN32
    static ref_of<qor::ui::win::qurses::WinConPlatform>::type platform =
        new_ref<qor::ui::win::qurses::WinConPlatform>(&Screen::Get());
#else
    static ref_of<qor::ui::lin::x::qurses::X11Platform>::type platform =
        new_ref<qor::ui::lin::x::qurses::X11Platform>(&qor::ui::qurses::Screen::Get());
#endif
    qor::ui::qurses::Screen::Get().SetPlatform(*platform);
    return *platform;
}

qor_pp_test_suite_case(QursesBackendPlatformSuite, backendInjectsAndDispatches)
{
    Platform& p = InstallBackendPlatform();

    const char* name = p.sysname();
    qor_pp_assert_that(name != nullptr).isTrue();
    qor_pp_assert_that(name[0] != '\0').isTrue();

#ifdef _WIN32
    qor_pp_assert_that(dynamic_cast<qor::ui::win::qurses::WinConPlatform*>(&p) != nullptr).isTrue();
#else
    qor_pp_assert_that(dynamic_cast<qor::ui::lin::x::qurses::X11Platform*>(&p) != nullptr).isTrue();
#endif
}

qor_pp_test_suite_case(QursesBackendPlatformSuite, backendVirtualSurfaceHeadless)
{
    Platform& p = InstallBackendPlatform();

    /* The backend-specific virtuals have headless-safe behaviour: wincon
     * set_blink bails out when the screen is not alive; clipboard access
     * fails cleanly without a desktop session. Values are backend-dependent,
     * so the surface is exercised without asserting them. */
    [[maybe_unused]] bool has_mouse = p.has_mouse();
    [[maybe_unused]] int mods = p.modifiers_set();

    char* clip = nullptr;
    long len = 0;
    [[maybe_unused]] int rc = p.getclipboard(&clip, &len);
    if (clip != nullptr)
        p.freeclipboard(clip);

    [[maybe_unused]] int blink = p.set_blink(false);
    [[maybe_unused]] int bold = p.set_bold(false);
    p.set_title("qurses backend_platform");
}