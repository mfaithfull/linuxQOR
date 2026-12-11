// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/factories/windowclass.md

#include "src/configuration/configuration.h"

#include "windowclass.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    WindowClass::WindowClass()
    {
        m_style = 0;
        m_messageFunc = nullptr;
        m_classExtra = 0;
        m_windowExtra = 0;
    }

    unsigned int WindowClass::Style()
    {
        return m_style;
    }

    messageFunc WindowClass::WindowProc()
    {
        return m_messageFunc;
    }
    
    int WindowClass::ClassExtra()
    {
        return m_classExtra;
    }

    int WindowClass::WindowExtra()
    {
        return m_windowExtra;
    }

    const PrimitiveHandle& WindowClass::Instance()
    {
        return m_hInstance;
    }

    const PrimitiveHandle& WindowClass::Icon()
    {
        return m_hIcon;
    }
    
    const PrimitiveHandle& WindowClass::Cursor()
    {
        return m_hCursor;
    }

    const Handle& WindowClass::BackgroundBrush()
    {
        return m_hbrBackground;
    }

    const TCHAR* WindowClass::MenuName()
    {
        return m_menuName.c_str();
    }
    
    const TCHAR* WindowClass::Name()
    {
        return m_className.c_str();
    }

    const PrimitiveHandle& WindowClass::SmallIcon()
    {
        return m_hIconSm;
    }

    void WindowClass::SetStyle(unsigned int style)
    {
        m_style = style;
    }

    void WindowClass::SetMessageFunction(messageFunc f)
    {
        m_messageFunc = f;
    }

    void WindowClass::SetClassExtra(int extra)
    {
        m_classExtra = extra;
    }

    void WindowClass::SetWindowExtra(int extra)
    {
        m_windowExtra = extra;
    }

    void WindowClass::SetInstance(const PrimitiveHandle& hInstance)
    {
        m_hInstance = hInstance;
    }

    //U20 - these three store a raw handle copy of an object whose lifetime ends at the call.
    //(Note landed by the winqor_api_user review; its entry is src/platform/os/windows/api_layer/user/registers/u20.md,
    //opened 30 Oct 2026 (session 9, cursor.cpp) and closed 11 Nov 2026 by decision D47. The cites are that entry's,
    //carried as written - nothing in this file was re-audited for them.)
    //m_hIcon, m_hIconSm and m_hCursor are PrimitiveHandle copies of the argument's handle, with no refcount and no
    //reset - PrimitiveHandle has no release API (common/handles/handle.h:9-47) - while the argument at each call site
    //is a temporary: windowfactory.cpp:89/90/92 pass Icon(IDI_APPLICATION), Cursor(IDC_ARROW) and Icon(nullptr), whose
    //~Icon/~Cursor run DestroyIcon/DestroyCursor at the end of that full-expression. So the stored handle outlives the
    //owner that destroyed it. WindowClass then feeds the stored values to RegisterClassExT at
    //windowclassregistration.cpp:44 (wndClassEx.hIcon) and :49 (wndClassEx.hIconSm), with the stored cursor taken at
    //:45 - a handle that was destroyed, or that was never ours to destroy, becomes part of a window-class description.
    //The OS tolerance measured at icon.cpp (the predefined ids are not handle-table entries, and DestroyIcon on a
    //shared handle is absorbed) is the only reason this is not visible today.
    //Recorded, not fixed: making these members carry the object instead of the handle means editing this class's
    //members and every consumer of them - a behaviour change in winqor_gui, which the api_layer review records rather
    //than performs. That is the rule U20 states, and U20 closes on it at D47 with the notes left where the errors are.


    void WindowClass::SetIcon(const class Icon& icon)
    {
        m_hIcon = icon.GetHandle();
    }

    void WindowClass::SetSmallIcon(const class Icon& icon)
    {
        m_hIconSm = icon.GetHandle();
    }

    void WindowClass::SetCursor(const class Cursor& cursor)
    {
        m_hCursor = cursor.GetHandle();
    }

    void WindowClass::SetBackgroundBrush(const class Brush& brush)
    {
        m_hbrBackground = brush.GetHandle();
    }

    void WindowClass::SetMenuName(const TCHAR* menuName)
    {
        m_menuName = menuName;
    }

    void WindowClass::SetName(const TCHAR* name)
    {
        m_className = name;
    }

}}}//qor::platform::win
