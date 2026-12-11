// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/controllers/n_r/popupmenu.md

#include "src/configuration/configuration.h"

#include "popupmenu.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "../../window.h"
#include "../../perthread.h"

#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

#define MENU_HANDLE ((HMENU)(m_handle.Use()))

namespace qor{ namespace platform { namespace win{

    PopupMenu::PopupMenu() : Menu(User32::CreatePopupMenu())
    {
    }

    PopupMenu::PopupMenu(int m) : Menu(m)
    {
    }

    PopupMenu::PopupMenu(const PrimitiveHandle& h) : Menu(h)
    {
    }

    PopupMenu::PopupMenu(const PopupMenu& m) : Menu(m)
    {
    }

    bool PopupMenu::Track(unsigned int flags, int x, int y, Window* window, TrackMenuParams& params)
    {
        return User32::TrackPopupMenuEx(MENU_HANDLE, flags, x, y, (HWND)(window ? window->GetHandle().Use() : nullptr), reinterpret_cast<LPTPMPARAMS>(&params)) ? true : false;
    }

}}}//qor::platform::win