// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/factories/classstyle.md

#ifndef QOR_PP_H_WINDOWS_GUI_FACTORY_CLASSSTYLE
#define QOR_PP_H_WINDOWS_GUI_FACTORY_CLASSSTYLE

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/reference/newref.h"
#include "src/platform/os/windows/common/structures.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) ClassStyle final
    {
    public:

        operator unsigned int()
        {
            return m_style;
        }

        bool IsVRedraw();
        bool IsHRedraw();
        bool IsDblClicks();
        bool IsOwnDC();
        bool IsClassDC();
        bool IsParentDC();
        bool IsNoClose();
        bool IsSaveBits();
        bool IsByteAlignClient();
        bool IsByteAlignWindow();
        bool IsGlobalClass();
        bool IsIME();
        bool IsDropShadow();

        void SetVRedraw(bool value = true);
        void SetHRedraw(bool value = true);
        void SetDbClicks(bool value = true);
        void SetOwnDC(bool value = true);
        void SetClassDC(bool value = true);
        void SetParentDC(bool value = true);
        void SetNoClose(bool value = true);
        void SetSaveBits(bool value = true);
        void SetByteAlignClient(bool value = true);
        void SetByteAlignWindow(bool value = true);
        void SetGlobalClass(bool value = true);
        void SetIME(bool value = true);
        void SetDropShadow(bool value = true);

    private:

        static const unsigned int vRedraw      {0x0001};
        static const unsigned int hRedraw      {0x0002};
        static const unsigned int dblClicks    {0x0008};
        static const unsigned int ownDC        {0x0020};
        static const unsigned int classDC      {0x0040};
        static const unsigned int parentDC     {0x0080};
        static const unsigned int noClose      {0x0200};
        static const unsigned int saveBits     {0x0800};
        static const unsigned int byteAlignClient{0x1000};
        static const unsigned int byteAlignWindow{0x2000};
        static const unsigned int globalClass   {0x4000};
        static const unsigned int ime       {0x00010000};
        static const unsigned int dropShadow{0x00020000};
        
        unsigned int m_style{0};
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_FACTORY_CLASSSTYLE
