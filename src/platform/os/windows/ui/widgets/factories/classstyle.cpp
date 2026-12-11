// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/factories/classstyle.md

#include "src/configuration/configuration.h"

#include "classstyle.h"

namespace qor{ namespace platform { namespace win{

    bool ClassStyle::IsVRedraw()
    {
        return (m_style & vRedraw) != 0;
    }

    bool ClassStyle::IsHRedraw()
    {
        return (m_style & hRedraw) != 0;
    }

    bool ClassStyle::IsDblClicks()
    {
        return (m_style & dblClicks) != 0;
    }

    bool ClassStyle::IsOwnDC()
    {
        return (m_style & ownDC) != 0;
    }

    bool ClassStyle::IsClassDC()
    {
        return (m_style & classDC) != 0;
    }

    bool ClassStyle::IsParentDC()
    {
        return (m_style & parentDC) != 0;
    }

    bool ClassStyle::IsNoClose()
    {
        return (m_style & noClose) != 0;
    }

    bool ClassStyle::IsSaveBits()
    {
        return (m_style & saveBits) != 0;
    }

    bool ClassStyle::IsByteAlignClient()
    {
        return (m_style & byteAlignClient) != 0;
    }

    bool ClassStyle::IsByteAlignWindow()
    {
        return (m_style & byteAlignWindow) != 0;
    }

    bool ClassStyle::IsGlobalClass()
    {
        return (m_style & globalClass) != 0;
    }

    bool ClassStyle::IsIME()
    {
        return (m_style & ime) != 0;
    }

    bool ClassStyle::IsDropShadow()
    {
        return (m_style & dropShadow) != 0;
    }

    void ClassStyle::SetVRedraw(bool value)
    {
        m_style = value ? (m_style | vRedraw) : (m_style & ~vRedraw);
    }

    void ClassStyle::SetHRedraw(bool value)
    {
        m_style = value ? (m_style | hRedraw) : (m_style & ~hRedraw);
    }

    void ClassStyle::SetDbClicks(bool value)
    {
        m_style = value ? (m_style | dblClicks) : (m_style & ~dblClicks);
    }

    void ClassStyle::SetOwnDC(bool value)
    {
        m_style = value ? (m_style | ownDC) : (m_style & ~ownDC);
    }

    void ClassStyle::SetClassDC(bool value)
    {
        m_style = value ? (m_style | classDC) : (m_style & ~classDC);
    }

    void ClassStyle::SetParentDC(bool value)
    {
        m_style = value ? (m_style | parentDC) : (m_style & ~parentDC);
    }

    void ClassStyle::SetNoClose(bool value)
    {
        m_style = value ? (m_style | noClose) : (m_style & ~noClose);
    }

    void ClassStyle::SetSaveBits(bool value)
    {
        m_style = value ? (m_style | saveBits) : (m_style & ~saveBits);
    }

    void ClassStyle::SetByteAlignClient(bool value)
    {
        m_style = value ? (m_style | byteAlignClient) : (m_style & ~byteAlignClient);
    }

    void ClassStyle::SetByteAlignWindow(bool value)
    {
        m_style = value ? (m_style | byteAlignWindow) : (m_style & ~byteAlignWindow);
    }

    void ClassStyle::SetGlobalClass(bool value)
    {
        m_style = value ? (m_style | globalClass) : (m_style & ~globalClass);
    }

    void ClassStyle::SetIME(bool value)
    {
        m_style = value ? (m_style | ime) : (m_style & ~ime);
    }

    void ClassStyle::SetDropShadow(bool value)
    {
        m_style = value ? (m_style | dropShadow) : (m_style & ~dropShadow);
    }

}}}//qor::platform::win