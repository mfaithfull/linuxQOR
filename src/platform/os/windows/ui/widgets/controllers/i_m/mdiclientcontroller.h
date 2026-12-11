// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/i_m/mdiclientcontroller.md

#ifndef QOR_PP_H_WINDOWS_GUI_CONTROLLERS_MDICLIENT
#define QOR_PP_H_WINDOWS_GUI_CONTROLLERS_MDICLIENT

#include "src/platform/os/windows/ui/gui/controllers/windowcontroller.h"
#include "src/platform/os/windows/ui/widgets/windows/i_m/mdiclient.h"

namespace qor{ namespace platform { namespace win{

    class qor_pp_module_interface(QOR_WINWIDGETS) MDIClientController : public WindowController
    {
    public:

        MDIClientController();
        MDIClientController(ref_of<MDIClient>::type mdiclient);
        virtual ~MDIClientController() = default;
        virtual unsigned short GetId() const;

    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_CONTROLLERS_MDICLIENT
