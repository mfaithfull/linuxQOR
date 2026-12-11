// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/base.md

#include "src/configuration/configuration.h"

#include "base.h"
#include "../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    BaseWindowHandler::BaseWindowHandler() : m_nextHookController(nullptr)
    {
    }

    bool BaseWindowHandler::ProcessHook(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {   //If the Window has been hooked defer to the hook controller for processing first
        return m_nextHookController ? m_nextHookController->ProcessMessage(Window, lResult, msg, wParam, lParam) : false;
    }

    bool BaseWindowHandler::ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
			return ProcessHook(Window, lResult, msg, wParam, lParam) ||
                (m_lifetime.IsNotNull() && m_lifetime->ProcessMessage(Window, lResult, msg, wParam, lParam)) ||
				(m_timer.IsNotNull() && m_timer->ProcessMessage(Window, lResult, msg, wParam, lParam)) ||
				(m_owner.IsNotNull() && m_owner->ProcessMessage(Window, lResult, msg, wParam, lParam)) ||
				(m_style.IsNotNull() && m_style->ProcessMessage(Window, lResult, msg, wParam, lParam)) ||
				(m_baseText.IsNotNull() && m_baseText->ProcessMessage(Window, lResult, msg, wParam, lParam)) ||
				(m_user.IsNotNull() && m_user->ProcessMessage(Window, lResult, msg, wParam, lParam)) ||
				(m_deviceChange.IsNotNull() && m_deviceChange->ProcessMessage(Window, lResult, msg, wParam, lParam)) ||
				(m_menu.IsNotNull() && m_menu->ProcessMessage(Window, lResult, msg, wParam, lParam)) ||
				HandleMessage(Window, lResult, msg, wParam, lParam);
    }

    //Handle the base messages here.
    bool BaseWindowHandler::HandleMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    BaseWindowHandler* BaseWindowHandler::HookController(BaseWindowHandler* controller)
    {
        BaseWindowHandler* pResult = nullptr;
        if (m_nextHookController == nullptr)
        {
            m_nextHookController = controller;
        }
        else
        {
            pResult = m_nextHookController->HookController(controller);
        }
        return pResult;
    }

}}}}}//qor::platform::win::gui::view
