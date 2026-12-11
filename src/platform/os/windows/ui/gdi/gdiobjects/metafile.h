// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gdi/gdiobjects/metafile.md

#ifndef QOR_PP_H_WINDOWS_GUI_METAFILE
#define QOR_PP_H_WINDOWS_GUI_METAFILE

#include "src/platform/os/windows/common/handles/handle.h"
#include "gdiobject.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{

    class qor_pp_module_interface(QOR_WINGDI) MetaFile : public GDIObject
    {

    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_METAFILE