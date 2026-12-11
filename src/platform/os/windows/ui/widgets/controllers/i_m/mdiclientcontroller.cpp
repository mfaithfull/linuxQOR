// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/i_m/mdiclientcontroller.md

#include "src/configuration/configuration.h"

#include "mdiclientcontroller.h"
#include "src/platform/os/windows/ui/gui/perthread.h"
#include "src/platform/os/windows/ui/gui/view/messages.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

#define WINDOW_HANDLE (HWND)(m_window->GetHandle().Use())

namespace qor{ namespace platform { namespace win{

    MDIClientController::MDIClientController() : WindowController(){}
    MDIClientController::MDIClientController(ref_of<MDIClient>::type mdiclient) : WindowController(mdiclient.AsRef<Window>())
    {
        mdiclient->SetController(this);
    }

    unsigned short MDIClientController::GetId() const
    {
        return static_cast<unsigned short>(User32::GetDlgCtrlID(WINDOW_HANDLE));
    }

}}}//qor::platform::win

#undef WINDOW_HANDLE
