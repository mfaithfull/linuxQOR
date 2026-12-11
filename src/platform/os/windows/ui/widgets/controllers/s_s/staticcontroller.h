// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/s_s/staticcontroller.md

#ifndef QOR_PP_H_WINDOWS_GUI_CONTROLLERS_STATIC
#define QOR_PP_H_WINDOWS_GUI_CONTROLLERS_STATIC

#include "src/platform/os/windows/ui/gui/controllers/windowcontroller.h"
#include "src/platform/os/windows/ui/widgets/windows/s_s/static.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/bitmap.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/cursor.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/enhmetafile.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/icon.h"


//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) StaticController : public WindowController
    {
    public:

        StaticController();        
        StaticController(ref_of<Static>::type button);
        virtual ~StaticController() = default;

        ref_of<Bitmap>::type GetBitmap() const;
        ref_of<Cursor>::type GetCursor() const;
        ref_of<EnhancedMetaFile>::type GetEnhMetaFile() const;
        ref_of<Icon>::type GetIcon() const;
        ref_of<Bitmap>::type SetBitmap(ref_of<Bitmap>::type bitmap) const;
        ref_of<Cursor>::type SetCursor(ref_of<Cursor>::type cursor) const;
        ref_of<EnhancedMetaFile>::type SetEnhMetaFile(ref_of<EnhancedMetaFile>::type metaFile) const;
        ref_of<Icon>::type SetIcon(ref_of<Icon>::type icon) const;
        virtual unsigned short GetId() const;
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_CONTROLLERS_STATIC