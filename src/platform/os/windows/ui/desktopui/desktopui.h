// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/desktopui/desktopui.md

#ifndef QOR_PP_H_OS_WINDOWS_FRAMEWORK_DESKTOPUI
#define QOR_PP_H_OS_WINDOWS_FRAMEWORK_DESKTOPUI

#include "src/framework/ui/desktop/desktopui.h"

#include "src/platform/os/windows/ui/widgets/factories/windowfactory.h"

qor_pp_module_will_provide(QOR_WINDOWSDESKTOPUI, DesktopUI)

namespace qor{ namespace framework{ namespace win{

    class qor_pp_module_interface(QOR_WINDOWSDESKTOPUI) DesktopUI : public qor::ui::DesktopUI
    {
    public:
        
        DesktopUI();
        virtual ~DesktopUI() noexcept;
        
        int Run() override;
        
        ref_of<qor::platform::win::WindowFactory>::type GetWindowFactory();
        
    private:

        ref_of<qor::platform::win::WindowFactory>::type m_windowFactory;
    };

    DesktopUI& TheDesktopUI();

}}}//qor::framework::win

#endif//QOR_PP_H_OS_WINDOWS_FRAMEWORK_DESKTOPUI
