// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered.md

#include "src/configuration/configuration.h"

#include "rendered.h"
#include "../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool RenderedWindowHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        return ProcessHook(window, lResult, msg, wParam, lParam) ||
            BaseWindowHandler::ProcessMessage(window, lResult, msg, wParam, lParam) ||
            (m_nonClient.IsNotNull() && m_nonClient->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_ncRendering.IsNotNull() && m_ncRendering->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_rendering.IsNotNull() && m_rendering->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_iconized.IsNotNull() && m_iconized->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_font.IsNotNull() && m_font->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_cursor.IsNotNull() && m_cursor->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_dwm.IsNotNull() && m_dwm->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            HandleMessage(window, lResult, msg, wParam, lParam);
    }

    bool RenderedWindowHandler::HandleMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
