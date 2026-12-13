// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/factories/windowfactory.md

#include "src/configuration/configuration.h"

#include "windowfactory.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/ui/gui/perthread.h"
#include "src/platform/os/windows/ui/gui/view/layout/layout.h"
#include "src/platform/os/windows/ui/gui/view/handlers/toplevel.h"

#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;
using namespace qor::platform::win::gui::view;

#undef RegisterClass
#undef GetClassName

namespace qor{ namespace platform { namespace win{

    WindowFactory::WindowFactory(void* instance) : m_instance(instance)
    {
        auto windowClass = AddWindowClass(L"MainWindow");
        RegisterClass(windowClass, new_ref<HandlerFactory<TopLevelWindowHandler>>());
    }

    long long qor_pp_compiler_stdcallconvention WindowFactory::WndProc(void* hwnd, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        Window* window = (Window*)(User32::GetPropT((HWND)hwnd, TEXT("QOR")));

        if(window == nullptr)
        {
            auto perThread = new_ref<PerThread>();
            ref_of<Window>::type windowRef = perThread->GetWindowCreationInProgress();
            window = windowRef.operator->();
            if(window)
            {
                User32::SetPropT((HWND)(hwnd), TEXT("QOR"), (HANDLE)(window));
                window->SetHandle(PrimitiveHandle(hwnd));
            }
        }

        if(window != nullptr)
        {
            auto handler = window->GetHandler();
            long long lResult = -1;
            if(handler.IsNotNull() && handler->ProcessMessage(*window, lResult, msg, wParam, lParam))
            {
                return lResult == -1 ? DefWindowProc((HWND)hwnd, msg, wParam, lParam) : lResult;
            }
        }

        return DefWindowProc((HWND)hwnd, msg, wParam, lParam);
    }

    ref_of<WindowClass>::type WindowFactory::AddWindowClass(const tstring& windowClassName)
    {
        ref_of<WindowClass>::type windowClass;
        auto it = m_windowClassMap.find(windowClassName);
        if(it == m_windowClassMap.end())
        {
            windowClass = new_ref<WindowClass>();
            windowClass->SetName(windowClassName.c_str());
            PrimitiveHandle hinstance(m_instance);
            windowClass->SetInstance(hinstance);
            hinstance = nullptr;
            windowClass->SetClassExtra(0);
            windowClass->SetWindowExtra(0);
            //U20 - the only path the ownership model runs today, and it hands out handles whose owners are already dead.
            //(Note landed by the winqor_api_user review; its entry is src/platform/os/windows/api_layer/user/registers/u20.md,
            //opened 30 Oct 2026 (session 9, cursor.cpp) and closed 11 Nov 2026 by decision D47. The cites are that
            //entry's, carried as written - nothing in this file was re-audited for them. The Icon half was measured,
            //not inferred, on 1 Nov 2026 (session 18, icon.cpp).)
            //Icon(IDI_APPLICATION) reaches Icon(const wchar_t*) at ui/gui/gdiobjects/icon.cpp:52-56, which sets
            //m_owning = true for a LoadIconT result, so ~Icon runs DestroyIcon on a handle the OS owns at the end of
            //this full-expression. Measured: LoadIconW(NULL, IDI_APPLICATION) -> 0x1002B, the same value every load,
            //DestroyIcon on it returns 1 with GetLastError 1402 (ERROR_INVALID_HANDLE), a second DestroyIcon on the
            //same value also returns 1, and GetIconInfo on it still succeeds - the predefined ids are not handle-table
            //entries at all (the value sits in the low word), so the contract is violated and the OS absorbs it.
            //Cursor(IDC_ARROW) is not owning - IDC_ARROW reaches Cursor(const wchar_t*) at cursor.cpp:49-53, which sets
            //m_owning = false, so no DestroyCursor runs - but ~Cursor never clears m_handle and PrimitiveHandle has no
            //release or reset API (common/handles/handle.h:9-47), so ~PrimitiveHandle (common/handles/handle.cpp:27-33)
            //raises its "may indicate a resource leak" warning for this temporary on every AddWindowClass call.
            //Icon(nullptr) also reaches Icon(const wchar_t*), not the handle ctor: PrimitiveHandle(void*) at
            //handle.h:14 is not explicit, but the standard conversion nullptr -> const wchar_t* outranks the user-defined
            //one. So this line asks the OS for an icon with a null name - LoadIconW(NULL, nullptr) -> NULL with
            //GetLastError 1813 (ERROR_RESOURCE_NAME_NOT_FOUND) - and ~Icon then calls DestroyIcon(NULL) -> 0 with
            //GetLastError 1402. The "no small icon" intent is served only by a failure path, and the layer reports no
            //error on HICON returns (U2), so a caller cannot tell "no icon wanted" from "icon load failed"; m_handle is
            //null either way. Selecting Icon(const wchar_t*) also means these two temporaries call a wrapper at all -
            //in a narrow TU the same spelling would silently take the handle ctor and call none (the U26-shaped fork).
            //All three temporaries end their lifetime on these lines, while windowclass.cpp:123-136 keeps their handles.
            //Recorded, not fixed: which ctor and which flag this factory passes is winqor_gui behaviour - the rule U20
            //states, closed by D47 as cannot be fixed within winqor_api_user.


            windowClass->SetIcon(Icon(IDI_APPLICATION));
            windowClass->SetCursor(Cursor(IDC_ARROW));
            windowClass->SetBackgroundBrush(Brush(COLOR_WINDOW));
            windowClass->SetSmallIcon(Icon(nullptr));
            windowClass->SetMessageFunction(WndProc);
            m_windowClassMap.insert(std::make_pair(windowClassName, windowClassData{ windowClass, nullptr}));
        }
        return windowClass;
    }

    bool WindowFactory::RegisterClass(ref_of<WindowClass>::type windowClass, ref_of<AbstractHandlerFactory>::type handlerFactory)
    {
        return RegisterClass(windowClass->Name(), handlerFactory);
    }

    bool WindowFactory::RegisterClass(const tstring& windowClassName, ref_of<AbstractHandlerFactory>::type handlerFactory)
    {
        bool result = false;
        auto it = m_windowClassMap.find(windowClassName);
        if(it != m_windowClassMap.end())
        {
            it->second.registration = new WindowClassRegistration(it->second.windowClass()());
            it->second.m_handlerFactory = handlerFactory;
            result = true;
        }
        return result;
    }

    bool WindowFactory::SetHandlerForBuiltinClass(const tstring& windowClassName, ref_of<AbstractHandlerFactory>::type handlerFactory)
    {
        bool result = false;
        auto it = m_windowClassMap.find(windowClassName);
        if(it != m_windowClassMap.end())
        {
            it->second.m_handlerFactory = handlerFactory;
            result = true;
        }
        return result;
    }

    ref_of<AbstractHandlerFactory>::type WindowFactory::GetHandlerFactoryForClass(const tstring& className)
    {
        ref_of<AbstractHandlerFactory>::type handlerFactory;
        auto it = m_windowClassMap.find(className.c_str());
        if(it != m_windowClassMap.end())
        {
            handlerFactory = it->second.m_handlerFactory;
        }
        return handlerFactory;
    }

    ref_of<WindowController>::type WindowFactory::Create(ref_of<WindowClass>::type windowClass, const tstring& windowName, unsigned long style, unsigned long exStyle, int x, int y, int width, int height, ref_of<Window>::type parent, ref_of<Menu>::type menu, void* param)
    {
        return Create(windowClass->Name(), windowName, style, exStyle, x, y, width, height, parent, menu, param);
    }

    ref_of<WindowController>::type WindowFactory::Create(tstring className, const tstring& windowName, unsigned long style, unsigned long exStyle, int x, int y, int width, int height, ref_of<Window>::type parent, ref_of<Menu>::type menu, void* param)
    {
        ref_of<Window>::type window = new_ref<Window>();
        auto handlerFactory = GetHandlerFactoryForClass(className);
        window->SetHandler(handlerFactory->Create());
        window->SetLayout(new_ref<VertcialLayout>());
        auto perThread = new_ref<PerThread>();
        perThread->SetWindowCreationInProgress(window);
        User32::CreateWindowExT(exStyle, className.c_str(), windowName.c_str(), style, x, y, width, height, (HWND)(parent.IsNotNull() ? parent->GetHandle().Use() : nullptr), (HMENU)(menu.IsNotNull() ? menu->GetHandle().Use() : nullptr), (HINSTANCE)(m_instance), param);
        return new_ref<WindowController>(window);
    }

    ref_of<WindowController>::type WindowFactory::CreateMain(const tstring& windowName, unsigned long style, unsigned long exStyle, int x, int y, int width, int height, ref_of<Window>::type parent, ref_of<Menu>::type menu, void* param)
    {
        ref_of<Window>::type window = new_ref<Window>();
        auto handlerFactory = GetHandlerFactoryForClass(qor_pp_text("MainWindow"));
        window->SetHandler(handlerFactory->Create());
        window->SetLayout(new_ref<VertcialLayout>());
        auto perThread = new_ref<PerThread>();
        perThread->SetWindowCreationInProgress(window);
        User32::CreateWindowExT(exStyle, qor_pp_text("MainWindow"), windowName.c_str(), style, x, y, width, height, (HWND)(parent.IsNotNull() ? parent->GetHandle().Use() : nullptr), (HMENU)(menu.IsNotNull() ? menu->GetHandle().Use() : nullptr), (HINSTANCE)(m_instance), param);
        auto controller = new_ref<WindowController>(window);
        controller->ShowAsync();
        return controller;
    }

    ref_of<ButtonController>::type WindowFactory::CreateButton(ref_of<Window>::type parent, const tstring& buttonText, unsigned long style, unsigned long exStyle, int x, int y, int width, int height)
    {
        auto perThread = new_ref<PerThread>();
        auto button = new_ref<ButtonController>(new_ref<Button>(
            PrimitiveHandle(
                User32::CreateWindowExT(exStyle, qor_pp_text("BUTTON"), buttonText.c_str(), style | WS_CHILD | WS_VISIBLE, x, y, width, height,
                    (HWND)(parent.IsNotNull() ? parent->GetHandle().Use() : nullptr),
                    (HMENU)(unsigned long long)(perThread->NextResourceId()),
                    (HINSTANCE)GetWindowLongPtr((HWND)(parent.IsNotNull() ? parent->GetHandle().Use() : nullptr), GWLP_HINSTANCE),
                    nullptr))));
        if(parent.IsNotNull())
        {
            auto layout = parent->GetLayout().AsRef<Layout>();
            if(layout.IsNotNull())
            {
                layout->AddItem(button->GetWindow()->GetLayout());
            }
        }
        return button;
    }

    ref_of<EditController>::type WindowFactory::CreateEdit(ref_of<Window>::type parent, unsigned long style, unsigned long exStyle, int x, int y, int width, int height)
    {
        auto perThread = new_ref<PerThread>();
        auto edit = new_ref<EditController>(new_ref<Edit>(
            PrimitiveHandle(
                User32::CreateWindowExT(
                    exStyle, qor_pp_text("EDIT"), qor_pp_text(""), style | WS_BORDER | WS_CHILD | WS_VISIBLE | WS_VSCROLL, x, y, width, height,
                    (HWND)(parent.IsNotNull() ? parent->GetHandle().Use() : nullptr),
                    (HMENU)(unsigned long long)(perThread->NextResourceId()),
                    (HINSTANCE)GetWindowLongPtr((HWND)(parent.IsNotNull() ? parent->GetHandle().Use() : nullptr), GWLP_HINSTANCE),
                    nullptr))));
        if(parent.IsNotNull())
        {
            auto layout = parent->GetLayout().AsRef<Layout>();
            if(layout.IsNotNull())
            {
                layout->AddItem(edit->GetWindow()->GetLayout());
            }
        }
        return edit;
    }

    ref_of<ListBoxController>::type WindowFactory::CreateListBox(ref_of<Window>::type parent, unsigned long style, unsigned long exStyle, int x, int y, int width, int height)
    {
        auto perThread = new_ref<PerThread>();
        auto listbox = new_ref<ListBoxController>(new_ref<ListBox>(
            PrimitiveHandle(
                User32::CreateWindowExT(
                    exStyle, qor_pp_text("LISTBOX"), qor_pp_text(""), style | WS_BORDER | WS_CHILD | WS_VISIBLE | WS_VSCROLL, x, y, width, height,
                    (HWND)(parent.IsNotNull() ? parent->GetHandle().Use() : nullptr),
                    (HMENU)(unsigned long long)(perThread->NextResourceId()),
                    (HINSTANCE)GetWindowLongPtr((HWND)(parent.IsNotNull() ? parent->GetHandle().Use() : nullptr), GWLP_HINSTANCE),
                    nullptr))));
        if(parent.IsNotNull())
        {
            auto layout = parent->GetLayout().AsRef<Layout>();
            if(layout.IsNotNull())
            {
                layout->AddItem(listbox->GetWindow()->GetLayout());
            }
        }
        return listbox;
    }

    ref_of<ComboBoxController>::type WindowFactory::CreateComboBox(ref_of<Window>::type parent, unsigned long style, unsigned long exStyle, int x, int y, int width, int height)
    {
        auto perThread = new_ref<PerThread>();
        auto combobox = new_ref<ComboBoxController>(new_ref<ComboBox>(
            PrimitiveHandle(
                User32::CreateWindowExT(
                    exStyle, qor_pp_text("COMBOBOX"), qor_pp_text(""), style | WS_BORDER | WS_CHILD | WS_VISIBLE | WS_VSCROLL, x, y, width, height,
                    (HWND)(parent.IsNotNull() ? parent->GetHandle().Use() : nullptr),
                    (HMENU)(unsigned long long)(perThread->NextResourceId()),
                    (HINSTANCE)GetWindowLongPtr((HWND)(parent.IsNotNull() ? parent->GetHandle().Use() : nullptr), GWLP_HINSTANCE),
                    nullptr))));
        if(parent.IsNotNull())
        {
            auto layout = parent->GetLayout().AsRef<Layout>();
            if(layout.IsNotNull())
            {
                layout->AddItem(combobox->GetWindow()->GetLayout());
            }
        }
        return combobox;
    }

}}}//qor::platform::win
