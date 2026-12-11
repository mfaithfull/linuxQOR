// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/a_h/editcontroller.md

#include "src/configuration/configuration.h"

#include "editcontroller.h"
#include "src/platform/os/windows/ui/gui/perthread.h"
#include "src/platform/os/windows/ui/gui/view/messages.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

#define WINDOW_HANDLE (HWND)(m_window->GetHandle().Use())

namespace qor{ namespace platform { namespace win{

    EditController::EditController() : WindowController(){}
    EditController::EditController(ref_of<Edit>::type edit) : WindowController(edit.AsRef<Window>())
    {
        edit->SetController(this);
    }

    unsigned short EditController::GetId() const
    {
        return static_cast<unsigned short>(User32::GetDlgCtrlID(WINDOW_HANDLE));
    }

    void EditController::AppendText(const tstring& text) const
    {
        long long position = User32::SendMessageT(WINDOW_HANDLE, WM_GETTEXTLENGTH, 0, 0);
        User32::SendMessageT(WINDOW_HANDLE, EM_SETSEL, static_cast<LPARAM>(position), static_cast<LPARAM>(position));
        User32::SendMessageT(WINDOW_HANDLE, EM_REPLACESEL, 0, reinterpret_cast<LPARAM>(text.c_str()));
    }

    bool EditController::CanUndo() const
    {
        return User32::SendMessageT(WINDOW_HANDLE, EM_CANUNDO, 0, 0) ? true : false;
    }

    int EditController::CharFromPos(const Point& pt) const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, EM_CHARFROMPOS, 0, MAKELPARAM(pt.m_x, pt.m_y)));
    }

    int EditController::GetFirstVisibleLine() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, EM_GETFIRSTVISIBLELINE, 0, 0));
    }

    PrimitiveHandle EditController::GetBufferHandle() const
    {
        return PrimitiveHandle((void*)(User32::SendMessageT(WINDOW_HANDLE, EM_GETHANDLE, 0, 0)));
    }

    unsigned int EditController::GetLimitText() const
    {
        return static_cast<unsigned int>(User32::SendMessageT(WINDOW_HANDLE, EM_GETLIMITTEXT, 0, 0));
    }

    int EditController::GetLine(int index, tstring& buffer) const
    {
        *reinterpret_cast<LPWORD>(buffer.data()) = static_cast<WORD>(buffer.capacity());
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, EM_GETLINE, static_cast<WPARAM>(index), reinterpret_cast<LPARAM>(buffer.data())));
    }

    int EditController::GetLineCount() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, EM_GETLINECOUNT, 0, 0));
    }

    unsigned long EditController::GetMargins() const
    {
        return static_cast<unsigned long>(User32::SendMessageT(WINDOW_HANDLE, EM_GETMARGINS, 0, 0));
    }

    bool EditController::GetModify() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, EM_GETMODIFY, 0, 0)) ? true : false;
    }

    TCHAR EditController::GetPasswordChar() const
    {
        return static_cast<TCHAR>(User32::SendMessageT(WINDOW_HANDLE, EM_GETPASSWORDCHAR, 0, 0));
    }

    // Returns the coordinates of the formatting rectangle in an edit control.
    void EditController::GetRect(Rect& rc) const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_GETRECT, 0, reinterpret_cast<LPARAM>(&rc));
    }

    Rect EditController::GetRect() const
    {
        Rect rc{0};
        User32::SendMessageT(WINDOW_HANDLE, EM_GETRECT, 0, reinterpret_cast<LPARAM>(&rc));
        return rc;
    }

    void EditController::GetSel(int& startChar, int& endChar) const
    {
        /*Return value - https://learn.microsoft.com/en-us/windows/win32/controls/em-getsel
        The return value is a zero-based value with the starting position of the selection in the LOWORD and the position of the first TCHAR after the last selected TCHAR in the HIWORD. If either of these values exceeds 65,535, the return value is -1.
        It is better to use the values returned in wParam and lParam because they are full 32-bit values.*/
        User32::SendMessageT(WINDOW_HANDLE, EM_GETSEL, reinterpret_cast<WPARAM>(&startChar), reinterpret_cast<LPARAM>(&endChar));
    }

    unsigned long EditController::GetSel() const
    {
        return static_cast<unsigned long>(User32::SendMessageT(WINDOW_HANDLE, EM_GETSEL, 0, 0));
    }

    long EditController::GetTextLength() const
    {
        return static_cast<long>(User32::SendMessageT(WINDOW_HANDLE, WM_GETTEXTLENGTH, 0, 0));
    }

    Point EditController::PosFromChar(unsigned int index) const
    {
        Point Pos;
        unsigned long packedResutl = static_cast<unsigned long>(User32::SendMessageT(WINDOW_HANDLE, EM_POSFROMCHAR, static_cast<WPARAM>(index), 0));
        Pos.m_x = GetXLParam(packedResutl);
        Pos.m_y = GetYLParam(packedResutl);
        return Pos;
    }

    void EditController::SetBufferHandle(PrimitiveHandle bufferHandle) const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_SETHANDLE, reinterpret_cast<WPARAM>(bufferHandle.Use()), 0);
    }

    void EditController::SetLimitText(unsigned int max) const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_SETLIMITTEXT, static_cast<WPARAM>(max), 0);
    }

    void EditController::SetMargins(unsigned int left, unsigned int right) const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_SETMARGINS, (EC_LEFTMARGIN | EC_RIGHTMARGIN), static_cast<LPARAM>(MAKELONG(left, right)));
    }

    void EditController::SetModify(bool isModified) const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_SETMODIFY, static_cast<WPARAM>(isModified ? 1 : 0), 0);
    }

    // Operations
    void EditController::EmptyUndoBuffer() const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_EMPTYUNDOBUFFER, 0, 0);
    }

    // Adds or removes soft line-break characters (two carriage returns and a
    // line feed) to the ends of wrapped lines in a multi-line edit control.
    // It is not processed by single-line edit controls.
    // Refer to EM_FMTLINES in the Windows API documentation for more information.
    bool EditController::FmtLines(bool addEOL) const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, EM_FMTLINES, static_cast<WPARAM>(addEOL ? 1 : 0), 0)) ? true : false;
    }

    void EditController::LimitText(int limit) const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_LIMITTEXT, static_cast<WPARAM>(limit), 0);
    }

    int EditController::LineFromChar(int index) const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, EM_LINEFROMCHAR, static_cast<WPARAM>(index), 0));
    }

    int EditController::LineIndex(int line) const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, EM_LINEINDEX, static_cast<WPARAM>(line), 0));
    }

    int EditController::LineLength(int line) const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, EM_LINELENGTH, static_cast<WPARAM>(line), 0));
    }

    void EditController::LineScroll(int lines, int chars) const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_LINESCROLL, static_cast<WPARAM>(chars), static_cast<LPARAM>(lines));
    }

    void EditController::ReplaceSel(const tstring& newText, bool canUndo) const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_REPLACESEL, static_cast<WPARAM>(canUndo ? 1 : 0), reinterpret_cast<LPARAM>(newText.c_str()));
    }

    void EditController::SetPasswordChar(TCHAR ch) const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_SETPASSWORDCHAR, static_cast<WPARAM>(ch), 0);
    }

    bool EditController::SetReadOnly(bool isReadOnly) const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, EM_SETREADONLY, static_cast<WPARAM>(isReadOnly ? 1 : 0), 0)) ? true : false;
    }

    void EditController::SetRect(Rect rc) const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_SETRECT, 0, reinterpret_cast<LPARAM>(&rc));
    }

    void EditController::SetRectNP(Rect rc) const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_SETRECTNP, 0, reinterpret_cast<LPARAM>(&rc));
    }

    void EditController::SetSel(unsigned long selection, bool isScrolled) const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_SETSEL, static_cast<WPARAM>(LOWORD(selection)), static_cast<LPARAM>(HIWORD(selection)));
        if (isScrolled)
        {
            User32::SendMessageT(WINDOW_HANDLE, EM_SCROLLCARET, 0, 0);
        }
    }

    void EditController::SetSel(int startChar, int endChar, bool isScrolled) const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_SETSEL, static_cast<WPARAM>(startChar), static_cast<LPARAM>(endChar));
        if (isScrolled)
        {
            User32::SendMessageT(WINDOW_HANDLE, EM_SCROLLCARET, 0, 0);
        }
    }

    bool EditController::SetTabStops(int tabStops, int* pTabStopsArray) const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, EM_SETTABSTOPS, static_cast<WPARAM>(tabStops), reinterpret_cast<LPARAM>(pTabStopsArray))) ? true : false;
    }

    bool EditController::SetTabStops() const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, EM_SETTABSTOPS, 0, 0)) ? true : false;
    }

    bool EditController::SetTabStops(int cxEachStop) const
    {
        return static_cast<int>(User32::SendMessageT(WINDOW_HANDLE, EM_SETTABSTOPS, static_cast<WPARAM>(1), reinterpret_cast<LPARAM>(&cxEachStop))) ? true : false;
    }

    //Clipboard Operations
    void EditController::Clear() const
    {
        User32::SendMessageT(WINDOW_HANDLE, WM_CLEAR, 0, 0);
    }

    void EditController::Copy() const
    {
        User32::SendMessageT(WINDOW_HANDLE, WM_COPY, 0, 0);
    }

    void EditController::Cut() const
    {
        User32::SendMessageT(WINDOW_HANDLE, WM_CUT, 0, 0);
    }
    void EditController::Paste() const
    {
        User32::SendMessageT(WINDOW_HANDLE, WM_PASTE, 0, 0);
    }

    void EditController::Undo() const
    {
        User32::SendMessageT(WINDOW_HANDLE, EM_UNDO, 0, 0);
    }

}}}//qor::platform::win

#undef WINDOW_HANDLE