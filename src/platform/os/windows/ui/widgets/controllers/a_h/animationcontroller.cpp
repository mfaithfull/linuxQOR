// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/a_h/animationcontroller.md

#include "src/configuration/configuration.h"

#include "animationcontroller.h"
#include "src/platform/os/windows/ui/gui/perthread.h"

#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

#define WINDOW_HANDLE (HWND)(m_window->GetHandle().Use())
namespace qor{ namespace platform { namespace win{

    AnimationController::AnimationController() : WindowController(){}
    AnimationController::AnimationController(ref_of<Animation>::type animation) : WindowController(animation.AsRef<Window>())
    {
        animation->SetController(this);
    }

    unsigned short AnimationController::GetId() const
    {
        return static_cast<unsigned short>(User32::GetDlgCtrlID(WINDOW_HANDLE));
    }

}}}//qor::platform::win

#undef WINDOW_HANDLE