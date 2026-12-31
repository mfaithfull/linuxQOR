// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/qurses/wincon_platform.md

#include "src/configuration/configuration.h"
#include "pdcwin.h"

#include "wincon_platform.h"

using namespace qor::ui::qurses;
using namespace qor::ui::win::qurses;

WinConPlatform::WinConPlatform(Screen* screen)
    : screen_(*screen)
{
}
