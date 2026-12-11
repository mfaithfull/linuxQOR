// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/factories/windowclassregistration.md

#ifndef QOR_PP_H_WINDOWS_GUI_WINDOWCLASSEGISTRATION
#define QOR_PP_H_WINDOWS_GUI_WINDOWCLASSEGISTRATION

#include <string>

#include "windowclass.h"

namespace qor{ namespace platform { namespace win{ 

    typedef long long (__stdcall *messageFunc)(void*, unsigned int, unsigned long long, long long);

    class qor_pp_module_interface(QOR_WINWIDGETS) WindowClassRegistration
    {
    public:

        WindowClassRegistration(WindowClass& wc);
        virtual ~WindowClassRegistration();

    protected:
        unsigned short m_Atom;
        WindowClass m_windowClass;
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_WINDOWCLASSEGISTRATION