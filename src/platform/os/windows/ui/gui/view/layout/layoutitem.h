// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/layout/layoutitem.md

#ifndef QOR_PP_H_WINDOWS_GUI_LAYOUTITEM
#define QOR_PP_H_WINDOWS_GUI_LAYOUTITEM

#include "src/platform/os/windows/common/drawing/size.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class LayoutItem
    {
    public:

        LayoutItem() = default;
        virtual ~LayoutItem() = default;

        virtual void Place(Size position, Size extent){}
        virtual Size GetMinSize(){ return m_minSize; }
        virtual Size GetMaxSize(){ return m_maxSize; }
        virtual void SetMinSize(Size min){ m_minSize = min; }
        virtual void SetMaxSize(Size max){ m_maxSize = max; }

        Size& TmpSize(){return m_tmpSize;}

    protected:

        Size m_tmpSize{};
        Size m_minSize{};
        Size m_maxSize{};

    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_LAYOUTITEM
