// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/painting/paintsession.md

#include "src/configuration/configuration.h"

#include "paintsession.h"
#include "../window.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/devicecontext.h"
#include "../perthread.h"

#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    PaintSession::PaintSession(Window* window) : m_window(window)
    {
        auto perThread = new_ref<PerThread>();
        HDC hdc = BeginPaint((HWND)(m_window->GetHandle().Use()), reinterpret_cast<LPPAINTSTRUCT>(&m_paint));
        m_dc = perThread->DeviceContextFromHandle(hdc);
    }

    PaintSession::~PaintSession()
    {
        EndPaint((HWND)(m_window->GetHandle().Use()), reinterpret_cast<LPPAINTSTRUCT>(&m_paint));
    }

    Window* PaintSession::GetWindow()
    {
        return m_window;
    }

    ref_of<DeviceContext>::type PaintSession::GetDC()
    {
        return m_dc;
    }


}}}//qor::platform::nswindow
