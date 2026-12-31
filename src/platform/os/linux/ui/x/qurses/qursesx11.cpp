// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/linux/ui/x/qurses/qursesx11.md

#include "src/configuration/configuration.h"

#include "qursesx11.h"
#include "src/qor/memory/reference/newref.h"

qor_pp_module_provide(QOR_LINQURSES, Qurses)

using namespace qor::ui::qurses;
using namespace qor::ui::lin::x::qurses;

qor::ui::lin::x::Qurses::Qurses()
{
}

qor::ui::lin::x::Qurses::~Qurses() noexcept
{
}

void qor::ui::lin::x::Qurses::Setup()
{
    qor::ui::qurses::Screen& screen = qor::ui::qurses::Screen::Get();

    m_platform = new_ref<X11Platform>(&screen);

    X11Platform* platform = m_platform;
    screen.SetPlatform(*platform);

    qor::ui::Qurses::Setup();
}

void qor::ui::lin::x::Qurses::Shutdown()
{
    qor::ui::Qurses::Shutdown();
}

bool qor::ui::lin::x::Qurses::HasResize()
{
    return true;
}

bool qor::ui::lin::x::Qurses::HasColor()
{
    return true;
}

bool qor::ui::lin::x::Qurses::HasClipboard()
{
    return true;
}

bool qor::ui::lin::x::Qurses::HasWide()
{
    return true;
}