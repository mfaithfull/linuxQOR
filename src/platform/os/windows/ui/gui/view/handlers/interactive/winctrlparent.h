// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/winctrlparent.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_WINCTRLPARENT
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_WINCTRLPARENT

#include "../parts/part.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/devicecontext.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    struct DrawItemStruct
    {
        unsigned int        CtlType;
        unsigned int        CtlID;
        unsigned int        itemID;
        unsigned int        itemAction;
        unsigned int        itemState;
        void*				phwndItem;
        void*				pDC;
        Rect				rcItem;
        unsigned long long	itemData;
    };

    class qor_pp_module_interface(QOR_WINGUI) WinCtrlParentHandler : public BaseWindowPartHandler
    {
    public:

        WinCtrlParentHandler() = default;
        virtual ~WinCtrlParentHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

        virtual Brush OnCtlColourMsgBox(Window& window, DeviceContext& DC, Window& MsgBox);
        virtual Brush OnCtlColour(Window& window, DeviceContext& DC, Window& child, unsigned int msg);
        virtual Brush OnCtlColourDialog(Window& window, DeviceContext& DC, Window& dlg);

        virtual void OnDrawItem(Window& window, unsigned long long wParam, DrawItemStruct* pItemStruct);
        virtual long OnCompareItem(Window& window, unsigned long long wParam, ComparisonItem* pItemStruct);
        virtual void OnMeasureItem(Window& window, unsigned long long wParam, MeasureItemStruct* pItemStruct);
        virtual void OnDeleteItem(Window& window, unsigned long long wParam, DeleteItemStruct* pItemStruct);
        virtual long OnVKeyToItem(Window& window, unsigned short wVKey, unsigned short wPos, Window& listBox);
        virtual long OnCharToItem(Window& window, unsigned short wKey, unsigned short wPos, Window& listBox);

    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_WINCTRLPARENT