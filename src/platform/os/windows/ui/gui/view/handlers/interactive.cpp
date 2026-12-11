// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive.md

#include "src/configuration/configuration.h"

#include "interactive.h"
#include "../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool InteractiveWindowHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        return ProcessHook(window, lResult, msg, wParam, lParam) ||
            RenderedWindowHandler::ProcessMessage(window, lResult, msg, wParam, lParam) ||
            (m_ncPointer.IsNotNull() && m_ncPointer->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_pointer.IsNotNull() && m_pointer->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_parent.IsNotNull() && m_parent->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_focus.IsNotNull() && m_focus->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_keyboardInput.IsNotNull() && m_keyboardInput->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_IME.IsNotNull() && m_IME->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_scroll.IsNotNull() && m_scroll->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_help.IsNotNull() && m_help->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_dragAndDrop.IsNotNull() && m_dragAndDrop->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            (m_clipboardOwner.IsNotNull() && m_clipboardOwner->ProcessMessage(window, lResult, msg, wParam, lParam)) ||
            HandleMessage(window, lResult, msg, wParam, lParam);
    }

    bool InteractiveWindowHandler::HandleMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        return false;
    }


}}}}}//qor::platform::win::gui::view
