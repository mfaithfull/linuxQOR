// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/layout/layout.md

#ifndef QOR_PP_H_WINDOWS_GUI_LAYOUT
#define QOR_PP_H_WINDOWS_GUI_LAYOUT

#include <vector>
#include "layoutitem.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class Layout : public LayoutItem
    {
    public:

        enum Alignment
        {
            beginning,
            middle,
            end
        };

        enum Direction
        {
            forward,
            reversed,
        };

        Layout() = default;
        virtual ~Layout() = default;

        virtual void Place(Size position, Size extent){}//Do the placement calculation for contents
        void AddItem(LayoutItem* item)
        {
            m_items.emplace_back(item);
        }

        Direction GetDirection()
        {
            return m_direction;
        }

        void SetDirection(const Direction direction)
        {
            m_direction = direction;
        }

    protected:

        std::vector<LayoutItem*> m_items;
        Direction m_direction{forward};

    };

    class qor_pp_module_interface(QOR_WINGUI) VertcialLayout : public Layout
    {
    public:

        VertcialLayout() = default;
        virtual ~VertcialLayout() = default;
        virtual void Place(Size position, Size extent);
    };

    class HorizontalLayout : public Layout
    {
    public:

        HorizontalLayout() = default;
        virtual ~HorizontalLayout() = default;
        virtual void Place(Size position, Size extent);
    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_LAYOUT
