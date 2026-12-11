// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered/nc.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_NC
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_NC

#include "../parts/part.h"
#include "../base.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) NonClientHandler : public BaseWindowPartHandler
    {
    public:

        NonClientHandler() = default;
        virtual ~NonClientHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

        virtual bool OnNCCreate(Window& window, CreateStruct* create);
        virtual bool OnNCActivate(Window& window, bool active, bool repaint, void* prevWindow);
        virtual bool OnNCDestroy(Window& window);

    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_NC