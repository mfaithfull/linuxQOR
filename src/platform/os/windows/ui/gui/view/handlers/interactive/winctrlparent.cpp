// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/winctrlparent.md

#include "src/configuration/configuration.h"

#include "winctrlparent.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool WinCtrlParentHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(ProcessHook(window, lResult, msg, wParam, lParam))
        {
            return true;
        }

        switch (msg)
        {
            case wmCtlColorMsgBox:
            {
                DeviceContext dc(PrimitiveHandle((void*)(wParam)), false);
                Window msgBox(PrimitiveHandle((void*)(lParam)));
                lResult = reinterpret_cast<long long>(OnCtlColourMsgBox(window, dc, msgBox).GetHandle().Use());
                return true;
            }
            case wmCtlColorEdit:
            {
                DeviceContext dc(PrimitiveHandle((void*)(wParam)), false);
                Window edit(PrimitiveHandle((void*)(lParam)));
                lResult = reinterpret_cast<long long>(OnCtlColour(window, dc, edit, wmCtlColorEdit).GetHandle().Use());
                return true;
            }
            case wmCtlColorListBox:
            {
                DeviceContext dc(PrimitiveHandle((void*)(wParam)), false);
                Window listBox(PrimitiveHandle((void*)(lParam)));
                lResult = reinterpret_cast<long long>(OnCtlColour(window, dc, listBox, wmCtlColorListBox).GetHandle().Use());
                return true;
            }
            case wmCtlColorBtn:
            {
                DeviceContext dc(PrimitiveHandle((void*)(wParam)), false);
                Window button(PrimitiveHandle((void*)(lParam)));
                lResult = reinterpret_cast<long long>(OnCtlColour(window, dc, button,wmCtlColorBtn).GetHandle().Use());
                return true;
            }
            case wmCtlColorDlg:
            {
                DeviceContext dc(PrimitiveHandle((void*)(wParam)), false);
                Window dlg(PrimitiveHandle((void*)(lParam)));
                lResult = reinterpret_cast<long long>(OnCtlColourDialog(window, dc, dlg).GetHandle().Use());
                return true;
            }
            case wmCtlColorScrollbar:
            {
                DeviceContext dc(PrimitiveHandle((void*)(wParam)), false);
                Window scrollBar(PrimitiveHandle((void*)(lParam)));
                lResult = reinterpret_cast<long long>(OnCtlColour(window, dc, scrollBar, wmCtlColorStatic).GetHandle().Use());
                return true;
            }
            case wmCtlColorStatic:
            {
                DeviceContext dc(PrimitiveHandle((void*)(wParam)), false);
                Window staticWindow(PrimitiveHandle((void*)(lParam)));
                lResult = reinterpret_cast<long long>(OnCtlColour(window, dc, staticWindow, wmCtlColorStatic).GetHandle().Use());
                return true;
            }
            case wmDrawItem:
            {
                DrawItemStruct* itemStruct = reinterpret_cast<DrawItemStruct*>(lParam);
                OnDrawItem(window, wParam, itemStruct);
                lResult = 1;
                return true;
            }
            case wmCompareItem:
            {
                lResult = OnCompareItem(window, wParam, reinterpret_cast<ComparisonItem*>(lParam));
                return true;
            }
            case wmMeasureItem:
            {
                MeasureItemStruct* itemStruct = reinterpret_cast<MeasureItemStruct*>(lParam);
                OnMeasureItem(window, wParam, itemStruct);
                lResult = 1;
                return true;
            }
            case wmDeleteItem:
            {
                DeleteItemStruct* itemStruct = reinterpret_cast<DeleteItemStruct*>(lParam);
                OnDeleteItem(window, wParam, itemStruct);
                lResult = 1;
                return true;
            }
            case wmVKeyToItem:
            {
                unsigned short wVKey = LoWord(wParam);
                unsigned short wPos = HiWord(wParam);
                Window listBox(PrimitiveHandle((void*)(lParam)));
                lResult = OnVKeyToItem(window, wVKey, wPos, listBox);
                return true;
            }
            case wmCharToItem:
            {
                unsigned short wKey = LoWord(wParam);
                unsigned short wPos = HiWord(wParam);
                Window listBox(PrimitiveHandle((void*)(lParam)));
                lResult = OnCharToItem(window, wKey, wPos, listBox);
                return true;
            }
        }

        return false;
    }

    Brush WinCtrlParentHandler::OnCtlColourMsgBox(Window& window, DeviceContext& dc, Window& msgBox)
    {
        return Brush(PrimitiveHandle((void*)window.DefWindowProcT(wmCtlColorMsgBox, (unsigned long long)dc.GetHandle().Use(), (long long)msgBox.GetHandle().Use())), false);
    }

    Brush WinCtrlParentHandler::OnCtlColour(Window& window, DeviceContext& dc, Window& child, unsigned int msg)
    {
       return Brush(PrimitiveHandle((void*)window.DefWindowProcT(msg, (unsigned long long)(dc.GetHandle().Use()), (long long)(child.GetHandle().Use()))), false);
    }


    Brush WinCtrlParentHandler::OnCtlColourDialog(Window& window, DeviceContext& dc, Window& dlg)
    {
        return Brush(PrimitiveHandle((void*)(window.DefWindowProcT(wmCtlColorDlg, (unsigned long long)(dc.GetHandle().Use()), (long long)(dlg.GetHandle().Use())))), false);
    }

    void WinCtrlParentHandler::OnDrawItem(Window& window, unsigned long long wParam, DrawItemStruct* itemStruct)
    {
        bool bProcessed = false;
        if (itemStruct != nullptr)
        {
            Window childWindow(PrimitiveHandle(itemStruct->phwndItem));

            /*
            CWinCtrlWindow* pCtrlWindow = dynamic_cast<CWinCtrlWindow*>(refChildWindow.operator COSWindow *());

            if (pCtrlWindow != 0)
            {
                pCtrlWindow->OnDrawItem(itemStruct);
                bProcessed = true;
            }
            */
        }

        if (!bProcessed)
        {
            window.DefWindowProcT(wmDrawItem, wParam, (long long)itemStruct);
        }
    }

    long WinCtrlParentHandler::OnCompareItem(Window& window, unsigned long long wParam, ComparisonItem* itemStruct)
    {
        long lResult = 0;//All items equal by default
        if (itemStruct != nullptr)
        {
            Window childWindow(PrimitiveHandle(itemStruct->phwndItem));

            /*
            CWinCtrlWindow* pCtrlWindow = dynamic_cast<CWinCtrlWindow*>(ChildWindow.operator COSWindow*());

            if (pCtrlWindow != 0)
            {
                lResult = pCtrlWindow->OnCompareItem(pItemStruct);
            }
            */

        }
        return lResult;
    }

    void WinCtrlParentHandler::OnMeasureItem(Window& window, unsigned long long wParam, MeasureItemStruct* itemStruct)
    {
        if (itemStruct != nullptr)
        {
            /*
            switch (itemStruct->CtlType)
            {
            case COSWindow::odtComboBox:
            case COSWindow::odtListBox:
            {
                COSWindow::ref_type ChildWindow = Window.GetItem(pItemStruct->CtlID);
                CWinCtrlWindow* pCtrlWindow = dynamic_cast<CWinCtrlWindow*>(ChildWindow.operator COSWindow *());

                if (pCtrlWindow != 0)
                {
                    pCtrlWindow->OnMeasureItem(pItemStruct);
                }
            }
            break;

            case COSWindow::odtListView:
                //TODO:
                break;
            case COSWindow::odtMenu:
                //TODO:
                break;
            }
            */
        }
    }

    void WinCtrlParentHandler::OnDeleteItem(Window& window, unsigned long long wParam, DeleteItemStruct* itemStruct)
    {
        if (itemStruct != nullptr)
        {
            Window childWindow(PrimitiveHandle(itemStruct->phwndItem));
            /*
            CWinCtrlWindow* pCtrlWindow = dynamic_cast<CWinCtrlWindow*>(ChildWindow.operator COSWindow*());

            if (pCtrlWindow != 0)
            {
                pCtrlWindow->OnDeleteItem(pItemStruct);
            }
            */
        }
    }

    long WinCtrlParentHandler::OnVKeyToItem(Window& window, unsigned short wVKey, unsigned short wPos, Window& listBox)
    {
        long lResult = 0;
        /*
        CWinCtrlWindow* pCtrlWindow = dynamic_cast<CWinCtrlWindow*>(ListBox.operator COSWindow *());
        if (pCtrlWindow != 0)
        {
            lResult = pCtrlWindow->OnVKeyToItem(wVKey, wPos);
        }
        */
        return lResult;
    }

    long WinCtrlParentHandler::OnCharToItem(Window& window, unsigned short wKey, unsigned short wPos, Window& listBox)
    {
        long lResult = 0;
        /*
        CWinCtrlWindow* pCtrlWindow = dynamic_cast<CWinCtrlWindow*>(ListBox.operator COSWindow *());
        if (pCtrlWindow != 0)
        {
            lResult = pCtrlWindow->OnCharToItem(wKey, wPos);
        }
        */
        return lResult;
    }


}}}}}//qor::platform::win::gui::view
