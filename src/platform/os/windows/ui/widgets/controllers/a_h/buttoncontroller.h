// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/a_h/buttoncontroller.md

#ifndef QOR_PP_H_WINDOWS_GUI_CONTROLLERS_BUTTON
#define QOR_PP_H_WINDOWS_GUI_CONTROLLERS_BUTTON

#include "src/platform/os/windows/ui/gui/controllers/windowcontroller.h"
#include "src/platform/os/windows/ui/widgets/windows/a_h/button.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/cursor.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/icon.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) ButtonController : public WindowController
    {
    public:

        ButtonController();        
        ButtonController(ref_of<Button>::type button);
        virtual ~ButtonController() = default;
        ref_of<Bitmap>::type GetBitmap() const;
        ref_of<Bitmap>::type SetBitmap(ref_of<Bitmap>::type bitmap) const;
        unsigned int GetButtonStyle() const;
        void SetButtonStyle(unsigned long style, bool redraw) const;
        int GetCheck() const;
        void SetCheck(int checkState) const;
        ref_of<Cursor>::type GetCursor() const;
        ref_of<Cursor>::type SetCursor(ref_of<Cursor>::type cursor) const;
        ref_of<Icon>::type GetIcon() const;
        ref_of<Icon>::type SetIcon(ref_of<Icon>::type icon) const;
        unsigned int GetState() const;
        void SetState(unsigned int state) const;
        virtual unsigned short GetId() const;
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_CONTROLLERS_BUTTON