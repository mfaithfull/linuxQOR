// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/a_h/comboboxcontroller.md

#include "src/configuration/configuration.h"

#include "comboboxcontroller.h"
#include "src/platform/os/windows/ui/gui/perthread.h"
#include "src/platform/os/windows/ui/gui/view/messages.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

#define WINDOW_HANDLE (HWND)(m_window->GetHandle().Use())

namespace qor{ namespace platform { namespace win{

    ComboBoxController::ComboBoxController() : WindowController(){}
    ComboBoxController::ComboBoxController(ref_of<ComboBox>::type combobox) : WindowController(combobox.AsRef<Window>())
    {
        combobox->SetController(this);
    }

    unsigned short ComboBoxController::GetId() const
    {
        return static_cast<unsigned short>(User32::GetDlgCtrlID(WINDOW_HANDLE));
    }

    int ComboBoxController::CompareItem(CompareItemStruct* pCompareItemStruct)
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

    int ComboBoxController::AddString(const tstring& string) const
    {
        return 0;
    }

    void ComboBoxController::Clear() const
    {
        User32::SendMessageT(WINDOW_HANDLE, WM_CLEAR, 0, 0);
    }

    void ComboBoxController::Copy() const
    {
        User32::SendMessageT(WINDOW_HANDLE, WM_COPY, 0, 0);
    }

    void ComboBoxController::Cut() const
    {
        User32::SendMessageT(WINDOW_HANDLE, WM_CUT, 0, 0);
    }

    int ComboBoxController::DeleteString(int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_DELETESTRING, wparam, 0));
    }

    int ComboBoxController::Dir(unsigned int attr, const tstring& wildCard ) const
    {
        WPARAM wparam = static_cast<WPARAM>(attr);
        LPARAM lparam = reinterpret_cast<LPARAM>(wildCard.c_str());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_DIR, wparam, lparam));
    }

    int ComboBoxController::FindString(int indexStart, const tstring& string) const
    {
        WPARAM wparam = static_cast<WPARAM>(indexStart);
        LPARAM lparam = reinterpret_cast<LPARAM>(string.c_str());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_FINDSTRING, wparam, lparam));
    }

    int ComboBoxController::FindStringExact(int indexStart, const tstring& string) const
    {
        WPARAM wparam = static_cast<WPARAM>(indexStart);
        LPARAM lparam = reinterpret_cast<LPARAM>(string.c_str());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_FINDSTRINGEXACT, wparam, lparam));
    }

    bool  ComboBoxController::GetComboBoxInfo(ComboBoxInfo& cbi) const
    {        
        cbi = {0};
        cbi.cbSize = sizeof(ComboBoxInfo);
        return User32::GetComboBoxInfo(WINDOW_HANDLE, reinterpret_cast<PCOMBOBOXINFO>(&cbi)) ? true : false;
    }

    int ComboBoxController::GetCount() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_GETCOUNT, 0, 0));
    }

    int ComboBoxController::GetCurSel() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_GETCURSEL, 0, 0));
    }

    Rect ComboBoxController::GetDroppedControlRect() const
    {
        Rect rc;
        LPARAM lparam = reinterpret_cast<LPARAM>(&rc);
        User32::SendMessageT(WINDOW_HANDLE, CB_GETDROPPEDCONTROLRECT, 0, lparam);
        return rc;
    }

    bool ComboBoxController::GetDroppedState() const
    {
        return static_cast<BOOL>(User32::SendMessageT(WINDOW_HANDLE, CB_GETDROPPEDSTATE, 0, 0));
    }

    int ComboBoxController::GetDroppedWidth() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_GETDROPPEDWIDTH, 0, 0));
    }

    void* ComboBoxController::GetEditCtrl() const
    {        
        COMBOBOXINFO cbi = {0};
        cbi.cbSize = sizeof(cbi);
        User32::GetComboBoxInfo(WINDOW_HANDLE, &cbi);
        return cbi.hwndItem;
    }

    unsigned long ComboBoxController::GetEditSel() const
    {
        return static_cast<DWORD>(User32::SendMessageT(WINDOW_HANDLE, CB_GETEDITSEL, 0, 0));
    }

    bool ComboBoxController::GetExtendedUI() const
    {
        return static_cast<BOOL>(User32::SendMessageT(WINDOW_HANDLE, CB_GETEXTENDEDUI, 0, 0));
    }

    int ComboBoxController::GetHorizontalExtent() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_GETHORIZONTALEXTENT, 0, 0));
    }

    unsigned long ComboBoxController::GetItemData(int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        return static_cast<DWORD>(User32::SendMessageT(WINDOW_HANDLE, CB_GETITEMDATA, wparam, 0));
    }

    int ComboBoxController::GetItemHeight(int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_GETITEMHEIGHT, wparam, 0));
    }

    void* ComboBoxController::GetLBCtrl() const
    {
        COMBOBOXINFO cbi = {0};
        cbi.cbSize = sizeof(cbi);
        User32::GetComboBoxInfo(WINDOW_HANDLE, &cbi);
        return cbi.hwndList;
    }

    int ComboBoxController::GetLBText(int index, tstring& text) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        LPARAM lparam = reinterpret_cast<LPARAM>(text.c_str());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_GETLBTEXT, wparam, lparam));
    }

    int ComboBoxController::GetLBTextLen(int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_GETLBTEXTLEN, wparam, 0));
    }

    unsigned long ComboBoxController::GetLocale() const
    {
        return static_cast<LCID>(User32::SendMessageT(WINDOW_HANDLE, CB_GETLOCALE, 0, 0));
    }

    int ComboBoxController::GetTopIndex() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_GETTOPINDEX, 0, 0));
    }

    int ComboBoxController::InitStorage(int items, int byteCount) const
    {
        WPARAM wparam = static_cast<WPARAM>(items);
        LPARAM lparam = static_cast<LPARAM>(byteCount);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_INITSTORAGE, wparam, lparam));
    }

    int ComboBoxController::InsertString(int index, const tstring& string) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        LPARAM lparam = reinterpret_cast<LPARAM>(string.c_str());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_INSERTSTRING, wparam, lparam));
    }

    void ComboBoxController::LimitText(int maxChars) const
    {
        WPARAM wparam = static_cast<WPARAM>(maxChars);
        User32::SendMessageT(WINDOW_HANDLE, CB_LIMITTEXT, wparam, 0);
    }

    void ComboBoxController::Paste() const
    {
        User32::SendMessageT(WINDOW_HANDLE, WM_PASTE, 0, 0);
    }

    void ComboBoxController::ResetContent() const
    {
        User32::SendMessageT(WINDOW_HANDLE, CB_RESETCONTENT, 0, 0);
    }

    int ComboBoxController::SelectString(int startAfter, const tstring& string) const
    {
        WPARAM wparam = static_cast<WPARAM>(startAfter);
        LPARAM lparam = reinterpret_cast<LPARAM>(string.c_str());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_SELECTSTRING, wparam, lparam));
    }

    int ComboBoxController::SetCurSel(int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_SETCURSEL, wparam, 0));
    }

    int ComboBoxController::SetDroppedWidth(int width) const
    {
        WPARAM wparam = static_cast<WPARAM>(width);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_SETDROPPEDWIDTH, wparam, 0));
    }

    bool ComboBoxController::SetEditSel(int startChar, int endChar) const
    {
        LPARAM lparam = MAKELONG(startChar, endChar);
        return static_cast<BOOL>(User32::SendMessageT(WINDOW_HANDLE, CB_SETEDITSEL, 0, lparam));
    }

    int ComboBoxController::SetExtendedUI(bool isExtended) const
    {
        WPARAM wparam = static_cast<WPARAM>(isExtended);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_SETEXTENDEDUI, wparam, 0));
    }

    void ComboBoxController::SetHorizontalExtent(unsigned int extent ) const
    {
        WPARAM wparam = static_cast<WPARAM>(extent);
        User32::SendMessageT(WINDOW_HANDLE, CB_SETHORIZONTALEXTENT, wparam, 0);
    }

    int ComboBoxController::SetItemData(int index, unsigned long itemData) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        LPARAM lparam = static_cast<LPARAM>(itemData);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_SETITEMDATA, wparam, lparam));
    }

    int ComboBoxController::SetItemHeight(int index, unsigned int cyItemHeight) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        LPARAM lparam = static_cast<LPARAM>(cyItemHeight);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_SETITEMHEIGHT, wparam, lparam));
    }

    unsigned long ComboBoxController::SetLocale(unsigned long newLocale ) const
    {
        WPARAM wparam = static_cast<WPARAM>(newLocale);
        return static_cast<LCID>(User32::SendMessageT(WINDOW_HANDLE, CB_SETLOCALE, wparam, 0));
    }

    int ComboBoxController::SetTopIndex(int index) const
    {
        WPARAM wparam = static_cast<WPARAM>(index);
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, CB_SETTOPINDEX, wparam, 0));
    }

    void ComboBoxController::ShowDropDown(bool show) const
    {
        WPARAM wparam = static_cast<WPARAM>(show);
        User32::SendMessageT(WINDOW_HANDLE, CB_SHOWDROPDOWN, wparam, 0);
    }

}}}//qor::platform::win

#undef WINDOW_HANDLE