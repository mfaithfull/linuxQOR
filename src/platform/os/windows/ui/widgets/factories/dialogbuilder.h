// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/factories/dialogbuilder.md

#ifndef QOR_PP_H_WINDOWS_GUI_DIALOGBUILDER
#define QOR_PP_H_WINDOWS_GUI_DIALOGBUILDER

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/reference/newref.h"
#include "src/platform/os/windows/common/structures.h"
#include "src/platform/os/windows/common/handles/handle.h"
#include "src/platform/os/windows/ui/widgets/windows/a_h/dialog.h"

namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) DialogItemViewModel
    {   
    public:     
        DialogItemViewModel(short x, short y, short width, short height, unsigned long style, unsigned long exStyle = 0, unsigned short id = 0);
        virtual ~DialogItemViewModel() = default;

        unsigned long m_style;
        unsigned long m_ExStyle;
        short m_xPos;
        short m_yPos;
        short m_width;
        short m_height;
        unsigned short m_id;

    };

    class qor_pp_module_interface(QOR_WINWIDGETS) StaticDialogItemViewModel : public DialogItemViewModel
    {   
    public:     
        StaticDialogItemViewModel(const std::wstring& message, short x, short y, short width, short height, unsigned long style, unsigned long exStyle = 0, unsigned short id = 0, unsigned short creationData = 0);
        virtual ~StaticDialogItemViewModel() = default;

        unsigned short m_classHeader{0xFFFF};
        unsigned short m_classId{0x0082};
        std::wstring m_message;
        unsigned short m_creationData;
    };

    class qor_pp_module_interface(QOR_WINWIDGETS) ButtonDialogItemViewModel : public DialogItemViewModel
    {   
    public:     
        ButtonDialogItemViewModel(const std::wstring& message, short x, short y, short width, short height, unsigned long style, unsigned long exStyle = 0, unsigned short id = 0, unsigned short creationData = 0);
        virtual ~ButtonDialogItemViewModel() = default;

        unsigned short m_classHeader{0xFFFF};
        unsigned short m_classId{0x0080};
        std::wstring m_message;
        unsigned short m_creationData;
    };

    class qor_pp_module_interface(QOR_WINWIDGETS) DialogBuilder
    {
    public:

        DialogBuilder() = default;
        virtual ~DialogBuilder() = default;
        
        unsigned int AddStatic(const std::wstring& message, short x, short y, short width, short height, unsigned long style, unsigned long exStyle = 0, unsigned short id = 0, unsigned short creationData = 0);
        unsigned int AddButton(const std::wstring& message, short x, short y, short width, short height, unsigned long style, unsigned long exStyle = 0, unsigned short id = 0, unsigned short creationData = 0);
        unsigned int AddEdit();
        unsigned int AddList();
        unsigned int AddCombo();
        unsigned int AddScroll();
        //unsigned int AddLayout();

        ref_of<Dialog>::type Build();

    private:

        size_t CalcBufferNeeded();        

        unsigned long m_style;
        unsigned long m_dwExtendedStyle;
        unsigned short m_countItems;
        short xPos;
        short yPos;
        short width;
        short height;
        short m_menuId;
        short m_pfontPointSize;
        std::wstring m_title;
        std::wstring m_fontTypeface;
        
        std::vector<ref_of<DialogItemViewModel>::type> m_items{};
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_DIALOGBUILDER