// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/draganddrop.md

#include "src/configuration/configuration.h"

#include "draganddrop.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool DragAndDropHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(ProcessHook(window, lResult, msg, wParam, lParam))
        {
            return true;
        }

        switch (msg)
        {
            case wmDropFiles:
            {
                void* hDrop = reinterpret_cast<void*>(wParam);
                if(OnDropFiles(window, hDrop))
                {
                    lResult = 0;
                }
                return true;
            }
        }

        return false;
    }

    bool DragAndDropHandler::OnDropFiles(Window& window, void* hDrop)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
