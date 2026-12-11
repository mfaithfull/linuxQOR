// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/controllers/n_r/popupmenu.md

#ifndef QOR_PP_H_WINDOWS_GUI_POPUPMENU
#define QOR_PP_H_WINDOWS_GUI_POPUPMENU

#include "../i_m/menu.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{

    struct TrackMenuParams
    {
        unsigned int    cbSize{sizeof(TrackMenuParams)};    //Size of structure
        Rect            rcExclude;                          //Screen coordinates of rectangle to exclude when positioning
    };

    class qor_pp_module_interface(QOR_WINGUI) PopupMenu : public Menu
    {
    public:

        PopupMenu();
        PopupMenu(int id);
        PopupMenu(const PrimitiveHandle& h);
        PopupMenu(const PopupMenu& m);

        bool Track(unsigned int flags, int x, int y, Window* window, TrackMenuParams& params);
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_POPUPMENU