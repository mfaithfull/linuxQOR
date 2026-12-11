// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/painting/themedata.md

#include "src/configuration/configuration.h"

#include "themedata.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/devicecontext.h"

#include "src/platform/os/windows/api_layer/uxtheme/uxtheme.h"

#undef DrawTextEx

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    ThemeData::ThemeData(const Window& window) :
        m_handle(UXTheme::GetWindowTheme((HWND)(window.GetHandle().Use())))
    {
        m_handle.DontClose();
    }

    ThemeData::ThemeData(const Window& window, const wchar_t* classList) :
        m_handle((UXTheme::OpenThemeData((HWND)(window.GetHandle().Use()), classList)))
    {
        m_handle.DontClose();
    }

    ThemeData::ThemeData(const Window& window, const wchar_t* classList, unsigned long flags) :
        m_handle((UXTheme::OpenThemeDataEx((HWND)(window.GetHandle().Use()), classList, flags)))
    {
        m_handle.DontClose();
    }

    ThemeData::~ThemeData()
    {
        UXTheme::CloseThemeData((HTHEME)(m_handle.Use()));
    }

    int ThemeData::GetSysSize(int sizeId)
    {
        return UXTheme::GetThemeSysSize((HTHEME)(m_handle.Use()), sizeId);
    }

    long ThemeData::GetSysFont(int fontId, LogFont& logFont)
    {
        return UXTheme::GetThemeSysFont((HTHEME)(m_handle.Use()), fontId, reinterpret_cast<LOGFONTW*>(&logFont));
    }

    long ThemeData::DrawBackground(DeviceContext& dc, int partId, int stateId, const Rect& rect, Rect& clipRect)
    {
        return UXTheme::DrawThemeBackground((HTHEME)(m_handle.Use()), (HDC)(dc.GetHandle().Use()), partId, stateId, reinterpret_cast<LPCRECT>(&rect), reinterpret_cast<LPCRECT>(&clipRect));
    }

    long ThemeData::DrawEdge(DeviceContext& dc, int partId, int stateId, const Rect& destRect,unsigned int edge, unsigned int flags, Rect& contentRect)
    {
        return UXTheme::DrawThemeEdge((HTHEME)(m_handle.Use()), (HDC)(dc.GetHandle().Use()), partId, stateId, reinterpret_cast<LPCRECT>(&destRect), edge, flags, reinterpret_cast<LPRECT>(&contentRect));
    }

    long ThemeData::DrawTextEx(DeviceContext& dc, int partId, int stateId, const std::wstring& text, unsigned long flags, Rect& rect)
    {
        return UXTheme::DrawThemeTextEx((HTHEME)(m_handle.Use()), (HDC)(dc.GetHandle().Use()), partId, stateId, text.c_str(), static_cast<int>(text.size()), flags, reinterpret_cast<LPRECT>(&rect), nullptr);
    }

    long ThemeData::DrawTextEx(DeviceContext& dc, int partId, int stateId, const std::wstring& text, unsigned long flags, Rect& rect, const DTTOpts& options)
    {
        return UXTheme::DrawThemeTextEx((HTHEME)(m_handle.Use()), (HDC)(dc.GetHandle().Use()), partId, stateId, text.c_str(), static_cast<int>(text.size()), flags, reinterpret_cast<LPRECT>(&rect), reinterpret_cast<const DTTOPTS *>(&options));
    }

}}}//qor::platform::nswindow
