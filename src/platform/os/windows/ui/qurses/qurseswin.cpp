// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/qurses/qurseswin.md

#include "src/configuration/configuration.h"

#include "qurseswin.h"
#include "src/qor/memory/reference/newref.h"

qor_pp_module_provide(QOR_WINQURSES, Qurses)

using namespace qor::ui::qurses;
using namespace qor::ui::win::qurses;

qor::ui::win::Qurses::Qurses()
{
}

qor::ui::win::Qurses::~Qurses() noexcept
{
}

void qor::ui::win::Qurses::Setup()
{
    qor::ui::qurses::Screen& screen = qor::ui::qurses::Screen::Get();

    m_platform = new_ref<WinConPlatform>(&screen);

    WinConPlatform* platform = m_platform;
    screen.SetPlatform(*platform);

    qor::ui::Qurses::Setup();
}

void qor::ui::win::Qurses::Shutdown()
{
    qor::ui::Qurses::Shutdown();
}

bool qor::ui::win::Qurses::HasResize()
{
    return true;
}

bool qor::ui::win::Qurses::HasColor()
{
    return true;
}

bool qor::ui::win::Qurses::HasClipboard()
{
    return true;
}

bool qor::ui::win::Qurses::HasWide()
{
    return true;
}