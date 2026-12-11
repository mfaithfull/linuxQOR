// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/a_h/comboboxcontroller.md

#ifndef QOR_PP_H_WINDOWS_GUI_CONTROLLERS_COMBOBOX
#define QOR_PP_H_WINDOWS_GUI_CONTROLLERS_COMBOBOX

#include "src/platform/os/windows/ui/gui/controllers/windowcontroller.h"
#include "src/platform/os/windows/ui/widgets/windows/a_h/combobox.h"
#include "src/platform/os/windows/ui/widgets/controllers/i_m/listboxcontroller.h"

namespace qor{ namespace platform { namespace win{ 

    struct ComboBoxInfo
    {
        unsigned long cbSize;
        Rect rcItem;
        Rect rcButton;
        unsigned long stateButton;
        void* hwndCombo;
        void* hwndItem;
        void* hwndList;
    };

    class qor_pp_module_interface(QOR_WINWIDGETS) ComboBoxController : public WindowController
    {
    public:

        ComboBoxController();        
        ComboBoxController(ref_of<ComboBox>::type combobox);
        virtual ~ComboBoxController() = default;
        virtual unsigned short GetId() const;
        virtual int CompareItem(CompareItemStruct* pCompareItemStruct);
        int   AddString(const tstring& string) const;
        void  Clear() const;
        void  Copy() const;
        void  Cut() const;
        int   DeleteString(int index) const;
        int   Dir(unsigned int attr, const tstring& wildCard ) const;
        int   FindString(int indexStart, const tstring& string) const;
        int   FindStringExact(int indexStart, const tstring& string) const;
        bool  GetComboBoxInfo(ComboBoxInfo& cbi) const;
        int   GetCount() const;
        int   GetCurSel() const;
        Rect  GetDroppedControlRect() const;
        bool  GetDroppedState() const;
        int   GetDroppedWidth() const;
        void* GetEditCtrl() const;
        unsigned long GetEditSel() const;
        bool  GetExtendedUI() const;
        int   GetHorizontalExtent() const;
        unsigned long GetItemData(int index) const;
        int   GetItemHeight(int index) const;
        void* GetLBCtrl() const;
        int   GetLBText(int index, tstring& text) const;
        int   GetLBTextLen(int index) const;
        unsigned long GetLocale() const;
        int   GetTopIndex() const;
        int   InitStorage(int items, int byteCount) const;
        int   InsertString(int index, const tstring& string) const;
        void  LimitText(int maxChars) const;
        void  Paste() const;
        void  ResetContent() const;
        int   SelectString(int startAfter, const tstring& string) const;
        int   SetCurSel(int index) const;
        int   SetDroppedWidth(int width) const;
        bool  SetEditSel(int startChar, int endChar) const;
        int   SetExtendedUI(bool isExtended = true) const;
        void  SetHorizontalExtent(unsigned int extent ) const;
        int   SetItemData(int index, unsigned long itemData) const;
        int   SetItemHeight(int index, unsigned int cyItemHeight) const;
        unsigned long  SetLocale(unsigned long newLocale ) const;
        int   SetTopIndex(int index) const;
        void  ShowDropDown(bool show = true) const;
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_CONTROLLERS_COMBOBOX