// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/gui.md

#ifndef QOR_PP_H_WINDOWS_GUI
#define QOR_PP_H_WINDOWS_GUI

#include "window.h"
#include "src/platform/os/windows/common/structures.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{

    class qor_pp_module_interface(QOR_WINGUI) GUI
    {
    public:

        static void Quit(int exitCode);
        static bool InitCommonControlsEx(struct InitCommonControlsEx& init);
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI