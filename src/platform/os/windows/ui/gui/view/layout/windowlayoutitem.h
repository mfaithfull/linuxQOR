// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/layout/windowlayoutitem.md

#ifndef QOR_PP_H_WINDOWS_GUI_WINDOWLAYOUTITEM
#define QOR_PP_H_WINDOWS_GUI_WINDOWLAYOUTITEM

#include "layoutitem.h"
#include "../../window.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) WindowLayoutItem : public LayoutItem
    {
    public:

        WindowLayoutItem(qor::platform::win::Window*);
        virtual ~WindowLayoutItem() = default;

        virtual void Place(Size position, Size extent);
        virtual Size GetMinSize(){ return m_minSize; }
        virtual Size GetMaxSize(){ return m_maxSize; }
        virtual void SetMinSize(Size min){ m_minSize = min; }
        virtual void SetMaxSize(Size max){ m_maxSize = max; }

    protected:

         qor::platform::win::Window* m_window;
    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_WINDOWLAYOUTITEM
