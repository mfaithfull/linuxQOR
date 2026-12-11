// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/clipboard.md

#include "src/configuration/configuration.h"

#include "clipboard.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool ClipboardHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(ProcessHook(window, lResult, msg, wParam, lParam))
        {
            return true;
        }

        switch (msg)
        {
            case wmRenderFormat:
            {
                if(OnRenderFormat(window, wParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmRenderAllFormats:
            {
                if(OnRenderAllFormats(window))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmDestroyClipboard:
            {
                if(OnDestroyData(window))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmPaintClipboard:
            {
                Window viewer(PrimitiveHandle((void*)(wParam)));
                PaintStruct* paintStruct = reinterpret_cast<PaintStruct*>(lParam);
                if(OnPaintClipboard(window, viewer, paintStruct))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmVScrollClipboard:
            {
                Window viewer(PrimitiveHandle((void*)(wParam)));
                unsigned short wEvent = LoWord(lParam);
                unsigned short wPos = HiWord(lParam);

                if(OnVSCrollClipboard(window, viewer, wEvent, wPos))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmSizeClipboard:
            {
                Window viewer(PrimitiveHandle((void*)(wParam)));
                Rect* rect = reinterpret_cast<Rect*>(lParam);
                if(OnSizeClipboard(window, viewer, rect))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmAskCBFormatName:
            {
                char* pszBuffer = reinterpret_cast<char*>(lParam);
                if(OnAskCBFormatName(window, pszBuffer, wParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmHScrollClipboard:
            {
                Window viewer(PrimitiveHandle((void*)(wParam)));
                unsigned short wEvent = LoWord(lParam);
                unsigned short wPos = HiWord(lParam);

                if(OnHScrollClipboard(window, viewer, wEvent, wPos))
                {
                    lResult = 0;
                }
                return true;
            }
        }
        return false;
    }

    bool ClipboardHandler::OnRenderFormat(Window& window, unsigned long long ID)
    {
        return false;
    }

    bool ClipboardHandler::OnRenderAllFormats(Window& window)
    {
        return false;
    }

    bool ClipboardHandler::OnDestroyData(Window& window)
    {
        return false;
    }

    bool ClipboardHandler::OnPaintClipboard(Window& window, Window& viewer, PaintStruct* pPaintStruct)
    {
        return false;
    }

    bool ClipboardHandler::OnSizeClipboard(Window& window, Window& viewer, Rect* pRect)
    {
        return false;
    }

    bool ClipboardHandler::OnAskCBFormatName(Window& window, char* pszBuffer, unsigned long long CharCount)
    {
        return false;
    }

    bool ClipboardHandler::OnVSCrollClipboard(Window& window, Window& viewer, unsigned short wEvent, unsigned short wPos)
    {
        return false;
    }

    bool ClipboardHandler::OnHScrollClipboard(Window& window, Window& viewer, unsigned short wEvent, unsigned short wPos)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
