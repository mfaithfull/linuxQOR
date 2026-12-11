// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/s_s/staticcontroller.md

#include "src/configuration/configuration.h"

#include "staticcontroller.h"
#include "src/platform/os/windows/ui/gui/perthread.h"
#include "src/platform/os/windows/ui/gui/view/messages.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

#undef GetEnhMetaFile
#define WINDOW_HANDLE (HWND)(m_window->GetHandle().Use())

namespace qor{ namespace platform { namespace win{

    StaticController::StaticController() : WindowController(){}
    StaticController::StaticController(ref_of<Static>::type st) : WindowController(st.AsRef<Window>())
    {
        st->SetController(this);
    }

    unsigned short StaticController::GetId() const
    {
        return static_cast<unsigned short>(User32::GetDlgCtrlID(WINDOW_HANDLE));
    }

    ref_of<Bitmap>::type StaticController::GetBitmap() const
    {
        return new_ref<Bitmap>(reinterpret_cast<HBITMAP>(User32::SendMessageT(WINDOW_HANDLE, STM_GETIMAGE, IMAGE_BITMAP, 0)), false);
    }

    ref_of<Cursor>::type StaticController::GetCursor() const
    {
        return new_ref<Cursor>(reinterpret_cast<HCURSOR>(User32::SendMessageT(WINDOW_HANDLE, STM_GETIMAGE, IMAGE_CURSOR, 0)), false);
    }

    ref_of<EnhancedMetaFile>::type StaticController::GetEnhMetaFile() const
    {
        return new_ref<EnhancedMetaFile>(reinterpret_cast<HENHMETAFILE>(
            User32::SendMessageT(WINDOW_HANDLE, STM_GETIMAGE, IMAGE_ENHMETAFILE, 0)), false);
    }

    ref_of<Icon>::type StaticController::GetIcon() const
    {
        HICON hicon = reinterpret_cast<HICON>(User32::SendMessageT(WINDOW_HANDLE, STM_GETIMAGE, IMAGE_ICON, 0));
        return new_ref<Icon>(hicon, false);
    }

    ref_of<Bitmap>::type StaticController::SetBitmap(ref_of<Bitmap>::type bitmap) const
    {
        LPARAM lparam = reinterpret_cast<LPARAM>(bitmap->GetHandle().Use());
        return new_ref<Bitmap>(reinterpret_cast<HBITMAP>(User32::SendMessageT(WINDOW_HANDLE, STM_SETIMAGE, IMAGE_BITMAP, lparam)), false);
    }

    ref_of<Cursor>::type StaticController::SetCursor(ref_of<Cursor>::type cursor) const
    {
        LPARAM lparam = reinterpret_cast<LPARAM>(cursor->GetHandle().Use());
        return new_ref<Cursor>(reinterpret_cast<HCURSOR>(User32::SendMessageT(WINDOW_HANDLE, STM_SETIMAGE, IMAGE_CURSOR, lparam)), false);
    }

    ref_of<EnhancedMetaFile>::type StaticController::SetEnhMetaFile(ref_of<EnhancedMetaFile>::type metaFile) const
    {
        LPARAM lparam = reinterpret_cast<LPARAM>(metaFile->GetHandle().Use());
        return new_ref<EnhancedMetaFile>(reinterpret_cast<HENHMETAFILE>(User32::SendMessageT(WINDOW_HANDLE, STM_SETIMAGE, IMAGE_ENHMETAFILE, lparam)), false);
    }

    ref_of<Icon>::type StaticController::SetIcon(ref_of<Icon>::type icon) const
    {
        LPARAM lparam = reinterpret_cast<LPARAM>(icon->GetHandle().Use());
        return new_ref<Icon>(reinterpret_cast<HICON>(User32::SendMessageT(WINDOW_HANDLE, STM_SETIMAGE, IMAGE_ICON, lparam)), false);
    }

}}}//qor::platform::win

#undef WINDOW_HANDLE