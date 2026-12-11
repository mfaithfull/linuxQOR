// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/s_s/scrollbarcontroller.md

#include "src/configuration/configuration.h"

#include "scrollbarcontroller.h"
#include "src/platform/os/windows/ui/gui/perthread.h"
#include "src/platform/os/windows/ui/gui/view/messages.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

#define WINDOW_HANDLE (HWND)(m_window->GetHandle().Use())

namespace qor{ namespace platform { namespace win{

    ScrollBarController::ScrollBarController() : WindowController(){}
    ScrollBarController::ScrollBarController(ref_of<ScrollBar>::type scrollbar) : WindowController(scrollbar.AsRef<Window>())
    {
        scrollbar->SetController(this);
    }

    unsigned short ScrollBarController::GetId() const
    {
        return static_cast<unsigned short>(User32::GetDlgCtrlID(WINDOW_HANDLE));
    }
    
    bool ScrollBarController::EnableScrollBar(unsigned int arrowFlags)  const
    {
        return User32::EnableScrollBar(WINDOW_HANDLE, SB_CTL, arrowFlags);
    }

    bool ScrollBarController::GetScrollInfo(ScrollInfo& si) const
    {
        return User32::GetScrollInfo(WINDOW_HANDLE, SB_CTL, reinterpret_cast<SCROLLINFO*>(&si));
    }

    int  ScrollBarController::GetScrollPos()  const
    {
        return User32::GetScrollPos(WINDOW_HANDLE, SB_CTL);
    }

    bool ScrollBarController::GetScrollRange(int& minPos, int& maxPos)  const
    {
        return User32::GetScrollRange(WINDOW_HANDLE, SB_CTL, &minPos, &maxPos);
    }

    bool ScrollBarController::SetScrollInfo(const ScrollInfo& si, bool redraw)  const
    {
        return User32::SetScrollInfo(WINDOW_HANDLE, SB_CTL, reinterpret_cast<const SCROLLINFO*>(&si), redraw);
    }

    int  ScrollBarController::SetScrollPos(int pos, bool redraw)  const
    {
        return User32::SetScrollPos(WINDOW_HANDLE, SB_CTL, pos, redraw);
    }

    bool ScrollBarController::SetScrollRange( int minPos, int maxPos, bool redraw)  const
    {
        return User32::SetScrollRange(WINDOW_HANDLE, SB_CTL, minPos, maxPos, redraw);
    }

    bool ScrollBarController::ShowScrollBar(bool show)  const
    {
        return User32::ShowScrollBar(WINDOW_HANDLE, SB_CTL, show);
    }

}}}//qor::platform::win

#undef WINDOW_HANDLE
