// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/factories/windowclass.md

#ifndef QOR_PP_H_WINDOWS_GUI_WINDOWCLASS
#define QOR_PP_H_WINDOWS_GUI_WINDOWCLASS

#include <string>

#include "src/platform/os/windows/common/handles/handle.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/brush.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/icon.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/cursor.h"
#include "src/platform/os/windows/ui/gui/view/handlers/base.h"
#include "classstyle.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    typedef long long (__stdcall *messageFunc)(void*, unsigned int, unsigned long long, long long);
    
    class qor_pp_module_interface(QOR_WINWIDGETS) WindowClass
    {
    public:
        WindowClass();
        virtual ~WindowClass() = default;

        unsigned int Style();
        messageFunc WindowProc();
        int ClassExtra();
        int WindowExtra();
        const PrimitiveHandle& Instance();
        const PrimitiveHandle& Icon();
        const PrimitiveHandle& Cursor();
        const Handle& BackgroundBrush();
        const TCHAR* MenuName();
        const TCHAR* Name();
        const PrimitiveHandle& SmallIcon();

        void SetStyle(unsigned int style);
        void SetMessageFunction(messageFunc f);
        void SetClassExtra(int extra);
        void SetWindowExtra(int extra);
        void SetInstance(const PrimitiveHandle& hInstance);
        void SetIcon(const class Icon& icon);
        void SetCursor(const class Cursor& cursor);
        void SetBackgroundBrush(const Brush& brush);
        void SetMenuName(const TCHAR* menuName);
        void SetName(const TCHAR* name);
        void SetSmallIcon(const class Icon& icon);     
        
    protected:

        unsigned int m_style{0};
        messageFunc m_messageFunc{nullptr};
        int m_classExtra{0};
        int m_windowExtra{0};
        PrimitiveHandle m_hInstance{nullptr};
        PrimitiveHandle m_hIcon{nullptr};
        PrimitiveHandle m_hCursor{nullptr};
        Handle m_hbrBackground{nullptr};
        tstring m_className;
        tstring m_menuName;
        PrimitiveHandle m_hIconSm{nullptr};
       
    };

    template<typename T>
    struct windowclass_of
    {
        typedef WindowClass type;
    };

    //Preprocessor macro shorthand for declaring a windowclass_of specialisation
#   define qor_pp_declare_windowclass_of(_CLASS,_WINDOWCLASS)\
    template<> struct windowclass_of< _CLASS >\
    {\
        typedef _WINDOWCLASS type;\
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_WINDOWCLASS