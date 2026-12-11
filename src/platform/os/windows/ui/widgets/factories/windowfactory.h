// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/factories/windowfactory.md

#ifndef QOR_PP_H_WINDOWS_GUI_WINDOWFACTORY
#define QOR_PP_H_WINDOWS_GUI_WINDOWFACTORY

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/reference/newref.h"
#include "src/platform/os/windows/common/structures.h"
#include "src/platform/os/windows/common/handles/handle.h"
#include "src/platform/os/windows/ui/gui/controllers/i_m/menu.h"
#include "windowclassregistration.h"
#include "src/platform/os/windows/ui/gui/window.h"
#include "src/platform/os/windows/ui/widgets/windows/a_h/button.h"
#include "src/platform/os/windows/ui/gui/controllers/windowcontroller.h"
#include "src/platform/os/windows/ui/widgets/controllers/a_h/buttoncontroller.h"
#include "src/platform/os/windows/ui/widgets/controllers/a_h/editcontroller.h"
#include "src/platform/os/windows/ui/widgets/controllers/i_m/listboxcontroller.h"
#include "src/platform/os/windows/ui/widgets/controllers/a_h/comboboxcontroller.h"
#include "src/platform/os/windows/ui/gui/view/handlers/abstractwindowhandler.h"
#include "windowstyle.h"
#include "handlerfactory.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    //Make Window instances from a WindowClass and a WindowViewState
    //Each Window has a Controller and a Handler
    class qor_pp_module_interface(QOR_WINWIDGETS) WindowFactory
    {
    public:

        WindowFactory(void* instance);
        virtual ~WindowFactory() = default;

        ref_of<WindowController>::type Create(tstring className, const tstring& windowName, unsigned long style = (0x00000000L | 0x00C00000L | 0x00080000L | 0x00040000L | 0x00020000L | 0x00010000L), unsigned long exStyle = 0, int x = ((int)0x80000000), int y = ((int)0x80000000), int width = ((int)0x80000000), int height = ((int)0x80000000), ref_of<Window>::type parent = ref_of<Window>::type(), ref_of<Menu>::type menu = ref_of<Menu>::type(), void* param = nullptr);
        ref_of<WindowController>::type Create(ref_of<WindowClass>::type windowClass, const tstring& windowName, unsigned long style = (0x00000000L | 0x00C00000L | 0x00080000L | 0x00040000L | 0x00020000L | 0x00010000L), unsigned long exStyle = 0, int x = ((int)0x80000000), int y = ((int)0x80000000), int width = ((int)0x80000000), int height = ((int)0x80000000), ref_of<Window>::type parent = ref_of<Window>::type(), ref_of<Menu>::type menu = ref_of<Menu>::type(), void* param = nullptr);
        ref_of<WindowClass>::type AddWindowClass(const tstring& windowClassName);
        bool RegisterClass(ref_of<WindowClass>::type windowClass, ref_of<AbstractHandlerFactory>::type handlerFactory);
        bool RegisterClass(const tstring& windowClassName, ref_of<AbstractHandlerFactory>::type handlerFactory);
        bool SetHandlerForBuiltinClass(const tstring& windowClassName, ref_of<AbstractHandlerFactory>::type handlerFactory);
        ref_of<WindowController>::type CreateMain(const tstring& windowName, unsigned long style = (0x00000000L | 0x00C00000L | 0x00080000L | 0x00040000L | 0x00020000L | 0x00010000L), unsigned long exStyle = 0, int x = ((int)0x80000000), int y = ((int)0x80000000), int width = ((int)0x80000000), int height = ((int)0x80000000), ref_of<Window>::type parent = ref_of<Window>::type(), ref_of<Menu>::type menu = ref_of<Menu>::type(), void* param = nullptr);
        ref_of<ButtonController>::type CreateButton(ref_of<Window>::type parent, const tstring& buttonText, unsigned long style, unsigned long exStyle, int x, int y, int width, int height);
        ref_of<EditController>::type CreateEdit(ref_of<Window>::type parent, unsigned long style, unsigned long exStyle, int x, int y, int width, int height);
        ref_of<ListBoxController>::type CreateListBox(ref_of<Window>::type parent, unsigned long style, unsigned long exStyle, int x, int y, int width, int height);
        ref_of<ComboBoxController>::type CreateComboBox(ref_of<Window>::type parent, unsigned long style, unsigned long exStyle, int x, int y, int width, int height);

    private:

        static long long qor_pp_compiler_stdcallconvention WndProc(void* hwnd, unsigned int msg, unsigned long long wParam, long long lParam);
        ref_of<AbstractHandlerFactory>::type GetHandlerFactoryForClass(const tstring& className);

        struct windowClassData
        {
            ref_of<WindowClass>::type windowClass;
            WindowClassRegistration* registration{nullptr};
            ref_of<AbstractHandlerFactory>::type m_handlerFactory;
        };

        std::map< tstring, windowClassData > m_windowClassMap;

        void* m_instance;
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_WINDOWFACTORY