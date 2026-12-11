// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/part.md

#include "src/configuration/configuration.h"

#include "part.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    BaseWindowPartHandler::BaseWindowPartHandler() :
    m_nextHookHandler{nullptr}
    {
    }

    BaseWindowPartHandler* BaseWindowPartHandler::HookHandler(BaseWindowPartHandler* controller)
    {
        BaseWindowPartHandler* result = nullptr;
        if (m_nextHookHandler == nullptr)
        {
            m_nextHookHandler = controller;
        }
        else
        {
            result = m_nextHookHandler->HookHandler(controller);
        }
        return result;
    }

    bool BaseWindowPartHandler::ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        return ProcessHook(Window, lResult, msg, wParam, lParam);
    }

    bool BaseWindowPartHandler::ProcessHook(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        return m_nextHookHandler ? m_nextHookHandler->ProcessMessage(Window, lResult, msg, wParam, lParam) : false;
    }

}}}}}//qor::platform::win::gui::view
