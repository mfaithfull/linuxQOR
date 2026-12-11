// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/i_m/listboxcontroller.md

#ifndef QOR_PP_H_WINDOWS_GUI_CONTROLLERS_LISTBOX
#define QOR_PP_H_WINDOWS_GUI_CONTROLLERS_LISTBOX

#include "src/platform/os/windows/ui/gui/controllers/windowcontroller.h"
#include "src/platform/os/windows/ui/widgets/windows/i_m/listbox.h"

namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) ListBoxController : public WindowController
    {
    public:

        ListBoxController();        
        ListBoxController(ref_of<ListBox>::type listbox);
        virtual ~ListBoxController() = default;
        virtual unsigned short GetId() const;
        virtual int CompareItem(CompareItemStruct* pCompareItemStruct);

        int  GetCount() const;
        int  GetHorizontalExtent() const;
        unsigned long GetItemData(int index) const;
        void* GetItemDataPtr(int index) const;
        int  GetItemHeight(int index) const;
        int  GetItemRect(int index, Rect& rc) const;
        Rect GetItemRect(int index) const;
        unsigned long GetLocale() const;
        int  GetSel(int index) const;
        int  GetText(int index, tstring& buffer) const;
        int  GetTextLen(int index) const;
        int  GetTopIndex() const;
        unsigned int ItemFromPoint(Point pt, int& isOutside ) const;
        void SetColumnWidth(int cxWidth) const;
        void SetHorizontalExtent(int cxExtent) const;
        int  SetItemData(int index, unsigned long itemData) const;
        int  SetItemDataPtr(int index, void* pData) const;
        int  SetItemHeight(int index, unsigned int cyItemHeight) const;
        unsigned long SetLocale(unsigned long newLocale) const;
        int SetTabStops(int tabStops, int* pTabStopsArray) const;
        void SetTabStops() const;
        int SetTabStops(int cxEachStop) const;
        int  SetTopIndex(int index) const;

        // Single-Selection Operations
        int  GetCurSel() const;
        int  SetCurSel(int select) const;

        // Multiple-Selection Operations
        int  GetAnchorIndex() const;
        int  GetCaretIndex() const;
        int  GetSelCount() const;
        int  GetSelItems(int maxItems, int* pItemArray) const;
        int  SelItemRange(bool isSelected, int firstItem, int lastItem) const;
        void SetAnchorIndex(int index) const;
        int  SetCaretIndex(int index, bool partialScroll) const;
        int  SetSel(int index, bool isSelected) const;

        // String Operations
        int  AddString(const tstring& string) const;
        int  DeleteString(unsigned int index) const;
        int  Dir(unsigned int attr, const tstring& wildCard) const;
        int  FindString(int startAfter, const tstring& string) const;
        int  FindStringExact(int indexStart, const tstring& findString) const;
        int  InsertString(int index, const tstring& string) const;
        void ResetContent() const;
        int  SelectString(int startAfter, const tstring& string) const;

    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_CONTROLLERS_LISTBOX