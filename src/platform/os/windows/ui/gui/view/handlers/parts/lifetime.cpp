// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/lifetime.md

#include "src/configuration/configuration.h"

#include "lifetime.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool LifetimeHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(!ProcessHook(window, lResult, msg, wParam, lParam))
        {
            switch (msg)
            {
                case wmNull:
                    //Deliberately ignore WM_NULL as per spec
                    return true;
                case wmCreate:
                {
                    CreateStruct* pCreateStruct = reinterpret_cast<CreateStruct*>(lParam);
                    if(OnCreate(window, pCreateStruct))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmDestroy:
                {
                    lResult = OnDestroy(window, msg, wParam, lParam);
                    return true;
                }
                case wmActivate:
                {
                    lResult = OnActivate(window, msg, wParam, lParam);
                    return true;
                }
                case wmMouseActivate:
                {
                    lResult = OnMouseActivate(window, msg, wParam, lParam);
                    return true;
                }
                case wmEnable:
                {
                    bool bEnable = wParam ? true : false;
                    if(OnEnable(window, bEnable))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmClose:
                {
                    if(OnClose(window))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case 0x0017/*WM_SYSTEMERROR*/:
                {
                    OnSystemError(window, lResult, msg, wParam, lParam);
                    lResult = 0;
                    return true;
                }
            };

            return false;
        }
        return true;
    }

    void LifetimeHandler::OnSystemError(Window& window, long long& lResult, unsigned int uMsg, unsigned long long wParam, long long lParam)
    {
        lResult = 0;
    }

    bool LifetimeHandler::OnCreate(Window& window, CreateStruct* pCreateStruct)
    {
        return false;
    }

    bool LifetimeHandler::OnEnable(Window& window, bool bEnable)
    {
        return false;
    }

    bool LifetimeHandler::OnClose(Window& window)
    {
        return false;
    }

    long long LifetimeHandler::OnDestroy(Window& window, unsigned int uMsg, unsigned long long wParam, long long lParam)
    {
        return 0;
    }

    long long LifetimeHandler::OnActivate(Window& window, unsigned int uMsg, unsigned long long wParam, long long lParam)
    {
        return 0;
    }

    long long LifetimeHandler::OnMouseActivate(Window& window, unsigned int uMsg, unsigned long long wParam, long long lParam)
    {
        return 0;
    }

}}}}}//qor::platform::win::gui::view
