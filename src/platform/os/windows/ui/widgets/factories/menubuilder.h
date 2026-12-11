// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/factories/menubuilder.md

#ifndef QOR_PP_H_WINDOWS_GUI_MENUBUILDER
#define QOR_PP_H_WINDOWS_GUI_MENUBUILDER

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/reference/newref.h"
#include "src/platform/os/windows/common/structures.h"
#include "src/platform/os/windows/common/handles/handle.h"
#include "src/platform/os/windows/ui/gui/controllers/i_m/menu.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    struct MenuItemTemplateHeader
    {
        unsigned short version{0};
        unsigned short offset{0};
    };

    struct MenuItemTemplate
    {
        unsigned short mtOption;
        unsigned short mtID;
        TCHAR mtString[1];
    };

    struct MenuExTemplateHeader
    {
        unsigned short version{1};
        unsigned short offset{4};
        unsigned long helpId;
    };

    struct MenuExTemplateItem 
    {
        unsigned long dwType;
        unsigned long dwState;
        unsigned int  uId;
        unsigned short  wFlags;        
    };

    class qor_pp_module_interface(QOR_WINWIDGETS) MenuBuilder
    {
    public:

        MenuBuilder() = default;
        virtual ~MenuBuilder() = default;

        void SetHelpId(unsigned long helpId);
        unsigned int AddItem(const tstring& item, unsigned long type, unsigned long state, unsigned short flags);
        ref_of<Menu>::type Build();

    private:
        size_t CalcBufferNeeded();        
        unsigned long m_helpId{0};
        std::vector<std::pair<MenuExTemplateItem, tstring>> m_items{};
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_MENUBUILDER