// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/i_m/listboxcontroller.md

#include "src/configuration/configuration.h"

#include "listboxcontroller.h"
#include "src/platform/os/windows/ui/gui/perthread.h"
#include "src/platform/os/windows/ui/gui/view/messages.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

#define WINDOW_HANDLE (HWND)(m_window->GetHandle().Use())

namespace qor{ namespace platform { namespace win{

    ListBoxController::ListBoxController() : WindowController(){}
    ListBoxController::ListBoxController(ref_of<ListBox>::type listbox) : WindowController(listbox.AsRef<Window>())
    {
        listbox->SetController(this);
    }

    unsigned short ListBoxController::GetId() const
    {
        return static_cast<unsigned short>(User32::GetDlgCtrlID(WINDOW_HANDLE));
    }

    int ListBoxController::CompareItem(CompareItemStruct* pCompareItemStruct)
    {
        // The return value indicates the relative position of the two items.
        // It may be any of the values shown in the following table.
        //
        //  Value Meaning
        //  -1 Item 1 precedes item 2 in the sorted order.
        //   0 Items 1 and 2 are equivalent in the sorted order.
        //   1 Item 1 follows item 2 in the sorted order.
        return 0;
    }

    int ListBoxController::GetCount() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_GETCOUNT, 0, 0));
    }

    int ListBoxController::GetHorizontalExtent() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_GETHORIZONTALEXTENT, 0, 0));
    }

    unsigned long ListBoxController::GetItemData(int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        return static_cast<DWORD>(User32::SendMessageT(WINDOW_HANDLE, LB_GETITEMDATA, wparam, 0));
    }

    void* ListBoxController::GetItemDataPtr(int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        return reinterpret_cast<void*>(User32::SendMessageT(WINDOW_HANDLE, LB_GETITEMDATA, wparam, 0));
    }

    int ListBoxController::GetItemHeight(int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_GETITEMHEIGHT, wparam, 0));
    }

    int ListBoxController::GetItemRect(int index, Rect& rc) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        LPARAM lparam = reinterpret_cast<LPARAM>(&rc);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_GETITEMRECT, wparam, lparam));
    }

    Rect ListBoxController::GetItemRect(int index) const
    {
        Rect rc;
        WPARAM wparam = static_cast<WPARAM>(index);
        LPARAM lparam = reinterpret_cast<LPARAM>(&rc);
        User32::SendMessageT(WINDOW_HANDLE, LB_GETITEMRECT, wparam, lparam);
        return rc;
    }

    unsigned long ListBoxController::GetLocale() const
    {
        return static_cast<LCID>(User32::SendMessageT(WINDOW_HANDLE, LB_GETLOCALE, 0, 0));
    }

    int ListBoxController::GetSel(int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_GETSEL, wparam, 0));
    }

    int ListBoxController::GetText(int index, tstring& buffer) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        LPARAM lparam = reinterpret_cast<LPARAM>(buffer.c_str());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_GETTEXT, wparam, lparam));
    }

    int ListBoxController::GetTextLen(int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_GETTEXTLEN, wparam, 0));
    }

    int ListBoxController::GetTopIndex() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_GETTOPINDEX, 0, 0));
    }

    unsigned int ListBoxController::ItemFromPoint(Point pt, int& isOutside ) const
    {
        DWORD result = static_cast<DWORD>(User32::SendMessageT(WINDOW_HANDLE, LB_ITEMFROMPOINT, 0, MAKELPARAM(pt.m_x, pt.m_y)));
        isOutside = !!HIWORD(result);
        return LOWORD(result);
    }

    void ListBoxController::SetColumnWidth(int cxWidth) const
    {
        WPARAM wparam = static_cast<WPARAM>(cxWidth);
        User32::SendMessageT(WINDOW_HANDLE, LB_SETCOLUMNWIDTH, wparam, 0);
    }

    void ListBoxController::SetHorizontalExtent(int cxExtent) const
    {
        WPARAM wparam = static_cast<WPARAM>(cxExtent);
        User32::SendMessageT(WINDOW_HANDLE, LB_SETHORIZONTALEXTENT, wparam, 0);
    }

    int ListBoxController::SetItemData(int index, unsigned long itemData) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        LPARAM lparam = static_cast<LPARAM>(itemData);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_SETITEMDATA, wparam, lparam));
    }

    int ListBoxController::SetItemDataPtr(int index, void* pData) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        LPARAM lparam = reinterpret_cast<LPARAM>(pData);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_SETITEMDATA, wparam, lparam));
    }

    int ListBoxController::SetItemHeight(int index, unsigned int cyItemHeight) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        LPARAM lparam = static_cast<LPARAM>(MAKELONG(cyItemHeight, 0));
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_SETITEMHEIGHT, wparam, lparam));
    }

    unsigned long ListBoxController::SetLocale(unsigned long newLocale) const
    {
        WPARAM wparam = static_cast<WPARAM>(newLocale);
        return static_cast<LCID>(User32::SendMessageT(WINDOW_HANDLE, LB_SETLOCALE, wparam, 0));
    }

    int ListBoxController::SetTabStops(int tabStops, int* pTabStopsArray) const
    {
        WPARAM wparam = static_cast<WPARAM>(tabStops);
        LPARAM lparam = reinterpret_cast<LPARAM>(pTabStopsArray);
        return static_cast<BOOL>(User32::SendMessageT(WINDOW_HANDLE, LB_SETTABSTOPS, wparam, lparam));
    }

    void ListBoxController::SetTabStops() const
    {
        User32::SendMessageT(WINDOW_HANDLE, LB_SETTABSTOPS, 0, 0);
    }

    int ListBoxController::SetTabStops(int cxEachStop) const
    {
        WPARAM wparam = static_cast<WPARAM>(1);
        LPARAM lparam = reinterpret_cast<LPARAM>(&cxEachStop);
        return static_cast<BOOL>(User32::SendMessageT(WINDOW_HANDLE, LB_SETTABSTOPS, wparam, lparam));
    }

    int ListBoxController::SetTopIndex(int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_SETTOPINDEX, wparam, 0));
    }

    // Single-Selection Operations
    int ListBoxController::GetCurSel() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_GETCURSEL, 0, 0));
    }

    int ListBoxController::SetCurSel(int select) const
    {
        WPARAM wparam = static_cast<WPARAM>(select);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_SETCURSEL, wparam, 0));
    }

    // Multiple-Selection Operations
    int ListBoxController::GetAnchorIndex() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_GETANCHORINDEX, 0, 0));
    }

    int ListBoxController::GetCaretIndex() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_GETCARETINDEX, 0, 0));
    }

    int ListBoxController::GetSelCount() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_GETSELCOUNT, 0, 0));
    }

    int ListBoxController::GetSelItems(int maxItems, int* pItemArray) const
    {
        WPARAM wparam = static_cast<WPARAM>(maxItems);
        LPARAM lparam = reinterpret_cast<LPARAM>(pItemArray);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_GETSELITEMS, wparam, lparam));
    }

    int ListBoxController::SelItemRange(bool isSelected, int firstItem, int lastItem) const
    {
        if(isSelected)
        {
            WPARAM wparam = static_cast<WPARAM>(firstItem);
            LPARAM lparam = static_cast<LPARAM>(lastItem);
            return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_SELITEMRANGEEX, wparam, lparam));
        }
        else
        {
            WPARAM wparam = static_cast<WPARAM>(lastItem);
            LPARAM lparam = static_cast<LPARAM>(firstItem);
            return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_SELITEMRANGEEX, wparam, lparam));
        }
    }

    void ListBoxController::SetAnchorIndex(int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        User32::SendMessageT(WINDOW_HANDLE, LB_SETANCHORINDEX, wparam, 0);
    }

    int ListBoxController::SetCaretIndex(int index, bool partialScroll) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        LPARAM lparam = static_cast<LPARAM>(MAKELONG(partialScroll, 0));
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_SETCARETINDEX, wparam, lparam));
    }

    int ListBoxController::SetSel(int index, bool isSelected) const
    {
        WPARAM wparam = static_cast<WPARAM>(isSelected);
        LPARAM lparam = static_cast<LPARAM>(index);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_SETSEL, wparam, lparam));
    }

    // String Operations
    int ListBoxController::AddString(const tstring& string) const
    {
        LPARAM lparam = reinterpret_cast<LPARAM>(string.c_str());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_ADDSTRING, 0, lparam));
    }

    int ListBoxController::DeleteString(unsigned int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_DELETESTRING, wparam, 0));
    }

    int ListBoxController::Dir(unsigned int attr, const tstring& wildCard) const
    {
        WPARAM wparam = static_cast<WPARAM>(attr);
        LPARAM lparam = reinterpret_cast<LPARAM>(wildCard.c_str());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_DIR, wparam, lparam));
    }

    int ListBoxController::FindString(int startAfter, const tstring& string) const
    {
        WPARAM wparam = static_cast<WPARAM>(startAfter);
        LPARAM lparam = reinterpret_cast<LPARAM>(string.c_str());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_FINDSTRING, wparam, lparam));
    }

    int ListBoxController::FindStringExact(int indexStart, const tstring& findString) const
    {
        WPARAM wparam = static_cast<WPARAM>(indexStart);
        LPARAM lparam = reinterpret_cast<LPARAM>(findString.c_str());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_FINDSTRINGEXACT, wparam, lparam));
    }

    int ListBoxController::InsertString(int index, const tstring& string) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        LPARAM lparam = reinterpret_cast<LPARAM>(string.c_str());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_INSERTSTRING, wparam, lparam));
    }

    void ListBoxController::ResetContent() const
    {
        User32::SendMessageT(WINDOW_HANDLE, LB_RESETCONTENT, 0, 0);
    }

    int ListBoxController::SelectString(int startAfter, const tstring& string) const
    {
        WPARAM wparam = static_cast<WPARAM>(startAfter);
        LPARAM lparam = reinterpret_cast<LPARAM>(string.c_str());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, LB_SELECTSTRING, wparam, lparam));
    }

}}}//qor::platform::win

#undef WINDOW_HANDLE