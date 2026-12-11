// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/a_h/editcontroller.md

#ifndef QOR_PP_H_WINDOWS_GUI_CONTROLLERS_EDIT
#define QOR_PP_H_WINDOWS_GUI_CONTROLLERS_EDIT

#include "src/platform/os/windows/ui/gui/controllers/windowcontroller.h"
#include "src/platform/os/windows/ui/widgets/windows/a_h/edit.h"

namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) EditController : public WindowController
    {
    public:

        EditController();        
        EditController(ref_of<Edit>::type edit);
        virtual ~EditController() = default;
        virtual unsigned short GetId() const;
        void AppendText(const tstring& text) const;
        bool CanUndo() const;
        int CharFromPos(const Point& pt) const;
        int GetFirstVisibleLine() const;
        PrimitiveHandle GetBufferHandle() const;
        unsigned int GetLimitText() const;
        int GetLine(int index, tstring& buffer) const;
        int GetLine(int index, tstring& buffer, int maxLength) const;
        int GetLineCount() const;
        unsigned long GetMargins() const;
        bool GetModify() const;
        TCHAR GetPasswordChar() const;
        void GetRect(Rect& rc) const;
        Rect GetRect() const;
        void GetSel(int& startChar, int& endChar) const;
        unsigned long GetSel() const;
        long GetTextLength() const;
        Point PosFromChar(unsigned int index) const;
        void SetBufferHandle(PrimitiveHandle bufferHandle) const;
        void SetLimitText(unsigned int max) const;
        void SetMargins(unsigned int left, unsigned int right) const;
        void SetModify(bool isModified = true) const;
        void EmptyUndoBuffer() const;
        bool FmtLines(bool addEOL) const;
        void LimitText(int limit = 0) const;
        int LineFromChar(int index = -1) const;
        int LineIndex(int line = -1) const;
        int LineLength(int line = -1) const;
        void LineScroll(int lines, int chars = 0) const;
        void ReplaceSel(const tstring& newText, bool canUndo) const;
        void SetPasswordChar(TCHAR ch) const;
        bool SetReadOnly(bool isReadOnly = true) const;
        void SetRect(Rect rc) const;
        void SetRectNP(Rect rc) const;
        void SetSel(unsigned long selection, bool isScrolled = true) const;
        void SetSel(int startChar, int endChar, bool isScrolled = true) const;
        bool SetTabStops(int tabStops, int* pTabStopsArray) const;
        bool SetTabStops() const;
        bool SetTabStops(int cxEachStop) const;
        void Clear() const;
        void Copy() const;
        void Cut() const;
        void Paste() const;
        void Undo() const;
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_CONTROLLERS_EDIT