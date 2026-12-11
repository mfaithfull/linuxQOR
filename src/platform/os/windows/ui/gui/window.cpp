// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/window.md

#include "src/configuration/configuration.h"

#include "window.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "view/handlers/base.h"
#include "controllers/windowcontroller.h"

#include "src/platform/os/windows/api_layer/user/user32.h"

#undef TranslateAccelerator

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    const Handle& Window::GetHandle() const
    {
        return m_handle;
    }

    WindowController* Window::GetController()
    {
        return m_controller;
    }

    void Window::SetHandle(const PrimitiveHandle& h)
    {
        m_handle = h.Use();
        m_handle.DontClose();
    }

    void Window::SetController(WindowController* controller)
    {
        m_controller = controller;
    }

    Window::Window()
    {
        m_handle = nullptr;
    }

    void Window::SetHandler(ref_of<qor::platform::win::gui::view::AbstractWindowHandler>::type handler)
    {
        m_handler = handler;
    }

    qor::ref_of<qor::platform::win::gui::view::AbstractWindowHandler>::type Window::GetHandler()
    {
        return m_handler;
    }

    void Window::SetLayout(qor::ref_of<qor::platform::win::gui::view::LayoutItem>::type layout)
    {
        m_layout = layout;
    }

    qor::ref_of<qor::platform::win::gui::view::LayoutItem>::type Window::GetLayout()
    {
        return m_layout;
    }

    Window::Window( const TCHAR* className, const TCHAR* windowName, unsigned long style, unsigned long exStyle, int x, int y, int width, int height, Window* parent, const Menu& menu, const PrimitiveHandle& hInstance, void* param)
    {
        HWND parentHWnd = 0;
        if(parent)
        {
            parentHWnd = reinterpret_cast<HWND>(parent->GetHandle().Use());
        }
        HMENU hMenu = reinterpret_cast<HMENU>(menu.GetHandle().Use());
        m_handle = User32::CreateWindowExT(exStyle, className, windowName, style, x, y, width, height, parentHWnd, hMenu,
            reinterpret_cast<HINSTANCE>(hInstance.Use()), param);
        m_handle.DontClose();
    }

    Window::Window(const PrimitiveHandle& h) : m_handle(h.Use())
    {
        m_handle.DontClose();
    }

    long long Window::DefWindowProcT(unsigned int msg, unsigned long long wparam, long long lparam)
    {
        return User32::DefWindowProcT((HWND)(m_handle.Use()), msg, wparam, lparam);
    }

}}}//qor::platform::win
