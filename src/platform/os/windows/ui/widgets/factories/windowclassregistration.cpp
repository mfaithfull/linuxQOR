// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/factories/windowclassregistration.md

#include "src/configuration/configuration.h"

#include "windowclassregistration.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    WindowClassRegistration::WindowClassRegistration(WindowClass& windowClass) : m_windowClass(windowClass)
    {
        WNDCLASSEX wndClassEx;
        wndClassEx.cbSize = sizeof(WNDCLASSEX);            
        wndClassEx.style = windowClass.Style();
        wndClassEx.lpfnWndProc = (WNDPROC)windowClass.WindowProc();
        wndClassEx.cbClsExtra = windowClass.ClassExtra();
        wndClassEx.cbWndExtra = windowClass.WindowExtra();
        wndClassEx.hInstance = reinterpret_cast<HINSTANCE>(windowClass.Instance().Use());
        wndClassEx.hIcon = reinterpret_cast<HICON>(windowClass.Icon().Use());
        wndClassEx.hCursor = reinterpret_cast<HCURSOR>(windowClass.Cursor().Use());
        wndClassEx.hbrBackground = reinterpret_cast<HBRUSH>(windowClass.BackgroundBrush().Use());
        wndClassEx.lpszMenuName = windowClass.MenuName();
        wndClassEx.lpszClassName  = windowClass.Name();
        wndClassEx.hIconSm = reinterpret_cast<HICON>(windowClass.SmallIcon().Use());
        m_Atom = User32::RegisterClassExT(&wndClassEx);
    }        
    
    WindowClassRegistration::~WindowClassRegistration()
    {
        User32::UnregisterClassT(m_windowClass.Name(), reinterpret_cast<HINSTANCE>(m_windowClass.Instance().Use()));
    }

}}}//qor::platform::win
