// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/gui.md

#include "src/configuration/configuration.h"

#include "gui.h"
#include "window.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"
#include "src/platform/os/windows/api_layer/shell/shell.h"
#include "src/platform/os/windows/api_layer/comctl32/comctl32.h"

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    void GUI::Quit(int exitCode)
    {
        User32::PostQuitMessage(exitCode);
    }

    bool GUI::InitCommonControlsEx(struct InitCommonControlsEx& init)
    {
        return ComCtl32::InitCommonControlsEx(reinterpret_cast<LPINITCOMMONCONTROLSEX>(&init)) ? true : false;
    }
}}}//qor::platform::win
