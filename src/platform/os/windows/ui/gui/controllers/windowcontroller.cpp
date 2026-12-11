// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/controllers/windowcontroller.md

#include "src/configuration/configuration.h"

#include "windowcontroller.h"
#include "../perthread.h"

#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"
#include "src/platform/os/windows/api_layer/dwm/dwm.h"
#include "src/platform/os/windows/api_layer/shell/shell.h"
#include "src/platform/os/windows/api_layer/uxtheme/uxtheme.h"

using namespace qor::win::api;
#undef GetModuleFileName
#undef GetAltTabInfo
#undef TranslateAccelerator
#undef EnumProps
#undef SendMessage
#undef GetProp
#undef SetProp
#undef RemoveProp
#undef GetClassName

#define WINDOW_HANDLE (HWND)(m_window->GetHandle().Use())
namespace qor{ namespace platform { namespace win{

    ref_of<Window>::type WindowController::GetWindow()
    {
        return m_window;
    }

    unsigned long WindowController::GetStyle() const
    {
        return static_cast<unsigned long>(User32::GetWindowLongPtrT(WINDOW_HANDLE, GWL_STYLE));
    }

    bool WindowController::AdjustRect(Rect& rect, unsigned long style, bool menu, unsigned long exStyle)
    {
        return User32::AdjustWindowRectEx(reinterpret_cast<LPRECT>(&rect), style, menu ? TRUE : FALSE, exStyle) ? true : false;
    }

    bool WindowController::AdjustRectForDpi(Rect& rect, unsigned long style, bool menu, unsigned long exStyle, unsigned int dpi)
    {
        return User32::AdjustWindowRectExForDpi(reinterpret_cast<LPRECT>(&rect), style, menu ? TRUE : FALSE, exStyle, dpi) ? true : false;
    }

    bool WindowController::Enable(bool enable)
    {
        return User32::EnableWindow(WINDOW_HANDLE, enable ? TRUE : FALSE) ? true : false;
    }

    bool WindowController::IsEnabled()
    {
        return User32::IsWindowEnabled(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::RegisterHotKey(int id, unsigned int modifiers, unsigned int vk)
    {
        return User32::RegisterHotKey(WINDOW_HANDLE, id, modifiers, vk) ? true : false;
    }

    bool WindowController::UnregisterHotKey(int id)
    {
        return User32::UnregisterHotKey(WINDOW_HANDLE, id) ? true : false;
    }

    bool WindowController::Animate(unsigned long time, unsigned long flags)
    {
        return User32::AnimateWindow(WINDOW_HANDLE, time, flags) ? true : false;
    }

    unsigned int WindowController::ArrangeIconicWindows()
    {
        return User32::ArrangeIconicWindows(WINDOW_HANDLE);
    }

    bool WindowController::BringToTop()
    {
        return User32::BringWindowToTop(WINDOW_HANDLE) ? true : false;
    }

    unsigned short WindowController::CascadeChildWindows(unsigned short flags)
    {
        return User32::CascadeChildWindows(WINDOW_HANDLE, flags);
    }

    unsigned short WindowController::CascadeWindows(unsigned int how, const Rect* rect, std::vector<ref_of<Window>::type>& childWindows)
    {
        std::vector<HWND> vecKids;
        vecKids.reserve(childWindows.size());
        for(auto r : childWindows)
        {
            vecKids.push_back((HWND)(r->GetHandle().Use()));
        }
        unsigned int countKids = static_cast<unsigned int>(vecKids.size());
        return User32::CascadeWindows(WINDOW_HANDLE, how, (const ::RECT*)(rect), countKids, vecKids.data());
    }

    Window* WindowController::ChildWindowFromPoint(Point point)
    {
        Window* window = nullptr;
        auto perThread = new_ref<PerThread>();
        HWND hwnd = User32::ChildWindowFromPoint(WINDOW_HANDLE, *(reinterpret_cast<POINT*>(&point)));
        window = perThread->FromHandle(hwnd);
        return window;
    }

    Window* WindowController::ChildWindowFromPoint(Point point, unsigned int flags)
    {
        Window* window = nullptr;
        auto perThread = new_ref<PerThread>();
        HWND hwnd = User32::ChildWindowFromPointEx(WINDOW_HANDLE, *(reinterpret_cast<POINT*>(&point)), flags);
        window = perThread->FromHandle(hwnd);
        return window;
    }

    bool WindowController::Close()
    {
        return User32::CloseWindow(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::DeregisterShellHook()
    {
        return User32::DeregisterShellHookWindow(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::EndTask(bool shutDown, bool force)
    {
        return User32::EndTask(WINDOW_HANDLE, shutDown, force) ? true : false;
    }

    BOOL __stdcall ChildWindowEnumProc(HWND hwnd, LPARAM param)
    {
        //lookup the real callback in perThread and call it
        auto perThread = new_ref<PerThread>();
        wndenumproc enumProc = perThread->GetWindowEnumProc();
        Window* window = perThread->FromHandle(hwnd);
        return (*enumProc)(window, param) ? TRUE : FALSE;
    }

    bool WindowController::EnumChildWindows(wndenumproc enumProc, long long param)
    {
        auto perThread = new_ref<PerThread>();
        perThread->SetWindowEnumProc(enumProc);
        bool result = User32::EnumChildWindows(WINDOW_HANDLE, &ChildWindowEnumProc, param) ? true : false;
        perThread->SetWindowEnumProc(nullptr);
        return result;
    }

    bool WindowController::GetAltTabInfo(int item, AltTabInfo& ati, std::wstring& itemText)
    {
        itemText.resize(512);
        return User32::GetAltTabInfoT(WINDOW_HANDLE, item, reinterpret_cast<PALTTABINFO>(&ati), itemText.data(), static_cast<UINT>(itemText.size() - 1)) ? true : false;
    }

    Window* WindowController::GetAncestor(unsigned int flags)
    {
        Window* window = nullptr;
        auto perThread = new_ref<PerThread>();
        HWND ancestor = User32::GetAncestor(WINDOW_HANDLE, flags);
        window = perThread->FromHandle(ancestor);
        return window;
    }

    bool WindowController::GetClientRect(Rect& rect)
    {
        return User32::GetClientRect(WINDOW_HANDLE, reinterpret_cast<LPRECT>(&rect)) ? true : false;
    }

    Window* WindowController::GetLastActivePopup()
    {
        Window* window = nullptr;
        auto perThread = new_ref<PerThread>();
        HWND lastActivePopup = User32::GetLastActivePopup(WINDOW_HANDLE);
        window = perThread->FromHandle(lastActivePopup);
        return window;
    }

    bool WindowController::GetColourKey(unsigned long& colourKey)
    {
        unsigned long flags = 0x00000001;
        return User32::GetLayeredWindowAttributes(WINDOW_HANDLE, &colourKey, nullptr, &flags) ? true : false;
    }

    bool WindowController::GetAlpha(unsigned char& alpha)
    {
        unsigned long flags = 0x00000002;
        return User32::GetLayeredWindowAttributes(WINDOW_HANDLE, nullptr, &alpha, &flags) ? true : false;
    }

    bool WindowController::GetTitleBarInfo(TitleBarInfo& ti)
    {
        return User32::GetTitleBarInfo(WINDOW_HANDLE, reinterpret_cast<PTITLEBARINFO>(&ti)) ? true : false;
    }

    Window* WindowController::GetTopChild()
    {
        Window* window = nullptr;
        auto perThread = new_ref<PerThread>();
        HWND hwnd = User32::GetTopWindow(WINDOW_HANDLE);
        window = perThread->FromHandle(hwnd);
        return window;
    }

    Window* WindowController::GetRelatedWindow(unsigned cmd)
    {
        Window* window = nullptr;
        auto perThread = new_ref<PerThread>();
        HWND hwnd = User32::GetWindow(WINDOW_HANDLE, cmd);
        window = perThread->FromHandle(hwnd);
        return window;
    }

    bool WindowController::GetInfo(WindowInfo& wi)
    {
        return User32::GetWindowInfo(WINDOW_HANDLE, reinterpret_cast<PWINDOWINFO>(&wi)) ? true : false;
    }

    std::wstring WindowController::GetModuleFileNameW()
    {
        TCHAR buffer[MAX_PATH + 1];
        unsigned int len = User32::GetWindowModuleFileNameT(WINDOW_HANDLE, buffer, MAX_PATH);
        std::wstring fileName = buffer;
        return fileName;
    }

    bool WindowController::GetPlacement(WindowPlacement& placement)
    {
        return User32::GetWindowPlacement(WINDOW_HANDLE, reinterpret_cast<WINDOWPLACEMENT*>(&placement)) ? true : false;
    }

    bool WindowController::GetRect(Rect& rc)
    {
        return User32::GetWindowRect(WINDOW_HANDLE, reinterpret_cast<LPRECT>(&rc)) ? true : false;
    }

    std::wstring WindowController::GetText()
    {
        TCHAR buffer[1024];
        unsigned int len = User32::GetWindowTextT(WINDOW_HANDLE, buffer, 1023);
        std::wstring text = buffer;
        return text;
    }

    int WindowController::GetTextLengthT()
    {
        return User32::GetWindowTextLengthT(WINDOW_HANDLE);
    }

    unsigned long WindowController::GetThreadProcessId(unsigned long& processId)
    {
        return User32::GetWindowThreadProcessId(WINDOW_HANDLE, reinterpret_cast<LPDWORD>(&processId));
    }

    bool WindowController::IsChild(ref_of<Window>::type window)
    {
        return User32::IsChild(WINDOW_HANDLE, (HWND)(window->GetHandle().Use())) ? true : false;
    }

    bool WindowController::IsHungApp()
    {
        return User32::IsHungAppWindow(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::IsIconic()
    {
        return User32::IsIconic(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::Is()
    {
        return User32::IsWindow(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::IsUnicode()
    {
        return User32::IsWindowUnicode(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::IsVisible()
    {
        return User32::IsWindowVisible(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::IsZoomed()
    {
        return User32::IsZoomed(WINDOW_HANDLE) ? true : false;
    }

    void WindowController::LogicalToPhysicalPoint(Point& point)
    {
        User32::LogicalToPhysicalPoint(WINDOW_HANDLE, reinterpret_cast<LPPOINT>(&point));
    }

    bool WindowController::Move(int x, int y, int width, int height, bool repaint)
    {
        return User32::MoveWindow(WINDOW_HANDLE, x, y, width, height, repaint) ? true : false;
    }

    bool WindowController::OpenIcon()
    {
        return User32::OpenIcon(WINDOW_HANDLE) ? true : false;
    }

    void WindowController::PhysicalToLogicalPoint(Point& point)
    {
        User32::PhysicalToLogicalPoint(WINDOW_HANDLE, reinterpret_cast<LPPOINT>(&point));
    }

    Window* WindowController::RealChildWindowFromPoint(Point parentClientCoords)
    {
        Window* window = nullptr;
        auto perThread = new_ref<PerThread>();
        HWND hwnd = User32::RealChildWindowFromPoint(WINDOW_HANDLE, *(reinterpret_cast<POINT*>(&parentClientCoords)));
        window = perThread->FromHandle(hwnd);
        return window;
    }

    std::wstring WindowController::RealGetClass(size_t bufferSize)
    {
        std::vector<TCHAR> buffer(bufferSize);
        UINT len = User32::RealGetWindowClassT(WINDOW_HANDLE, buffer.data(), static_cast<UINT>(bufferSize));
        buffer.resize(len);
        std::wstring windowClass = buffer.data();
        return windowClass;
    }

    bool WindowController::RegisterShellHook()
    {
        return User32::RegisterShellHookWindow(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::SetAsForeground()
    {
        return User32::SetForegroundWindow(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::SetColourKey(unsigned long crKey)
    {
        return User32::SetLayeredWindowAttributes(WINDOW_HANDLE, crKey, 0, 0x00000001) ? true : false;
    }

    bool WindowController::SetAlpha(unsigned char alpha)
    {
        return User32::SetLayeredWindowAttributes(WINDOW_HANDLE, 0, alpha, 0x00000002) ? true : false;
    }

    Window* WindowController::SetParent(ref_of<Window>::type newParent)
    {
        Window* window = nullptr;
        auto perThread = new_ref<PerThread>();
        HWND hwnd = User32::SetParent(WINDOW_HANDLE, (HWND)(newParent->GetHandle().Use()));
        window = perThread->FromHandle(hwnd);
        return window;
    }

    bool WindowController::SetPlacement(const WindowPlacement& placement)
    {
        return User32::SetWindowPlacement(WINDOW_HANDLE, const_cast<WINDOWPLACEMENT*>(reinterpret_cast<const WINDOWPLACEMENT*>(&placement))) ? true : false;
    }

    bool WindowController::SetPos(Window* insertAfter, int x, int y, int cx, int cy, unsigned int flags)
    {
        return User32::SetWindowPos(WINDOW_HANDLE, insertAfter ? (HWND)(insertAfter->GetHandle().Use()) : (HWND)nullptr, x, y, cx, cy, flags) ? true : false;
    }

    bool WindowController::SetPosTop(int x, int y, int cx, int cy, unsigned int flags)
    {
        return User32::SetWindowPos(WINDOW_HANDLE, HWND_TOP, x, y, cx, cy, flags) ? true : false;
    }

    bool WindowController::SetPosBottom(int x, int y, int cx, int cy, unsigned int flags)
    {
        return User32::SetWindowPos(WINDOW_HANDLE, HWND_BOTTOM, x, y, cx, cy, flags) ? true : false;
    }

    bool WindowController::SetPosTopmost(int x, int y, int cx, int cy, unsigned int flags)
    {
        return User32::SetWindowPos(WINDOW_HANDLE, HWND_TOPMOST, x, y, cx, cy, flags) ? true : false;
    }

    bool WindowController::SetPosNoTopmost(int x, int y, int cx, int cy, unsigned int flags)
    {
        return User32::SetWindowPos(WINDOW_HANDLE, HWND_NOTOPMOST, x, y, cx, cy, flags) ? true : false;
    }

    bool WindowController::SetText(std::wstring& text)
    {
        return User32::SetWindowTextT(WINDOW_HANDLE, text.c_str()) ? true : false;
    }

    bool WindowController::ShowOwnedPopups(bool show)
    {
        return User32::ShowOwnedPopups(WINDOW_HANDLE, show ? TRUE : FALSE) ? true : false;
    }

    bool WindowController::Show(int cmd)
    {
        return User32::ShowWindow(WINDOW_HANDLE, cmd) ? true : false;
    }

    bool WindowController::ShowAsync(int cmd)
    {
        return User32::ShowWindowAsync(WINDOW_HANDLE, cmd) ? true : false;
    }

    void WindowController::SwitchToThis(bool altTab)
    {
        User32::SwitchToThisWindow(WINDOW_HANDLE, altTab ? TRUE : FALSE);
    }

    unsigned short WindowController::TileChildren(unsigned int how, Rect& rc, std::vector<ref_of<Window>::type>& children)
    {
        std::vector<HWND> vecChildren;
        vecChildren.reserve(children.size());
        for( auto child : children)
        {
            vecChildren.push_back((HWND)(child->GetHandle().Use()));
        }
        return User32::TileWindows(WINDOW_HANDLE, how, reinterpret_cast<RECT*>(&rc), static_cast<UINT>(vecChildren.size()), vecChildren.data());
    }

    bool WindowController::UpdateLayered(ref_of<DeviceContext>::type dcDst, Point& ptDest, Size& size, ref_of<DeviceContext>::type dcSrc, Point& ptSrc, unsigned long crKey, BlendFunction* blend, unsigned long flags)
    {
        return User32::UpdateLayeredWindow(WINDOW_HANDLE, (HDC)(dcDst->GetHandle().Use()), reinterpret_cast<POINT*>(&ptDest), reinterpret_cast<SIZE*>(&size),
        (HDC)(dcSrc->GetHandle().Use()), reinterpret_cast<POINT*>(&ptSrc), crKey, reinterpret_cast<BLENDFUNCTION*>(blend), flags) ? true : false;
    }

    bool WindowController::UpdateLayeredIndirect(const UpdateLayeredWindowInfo* pULWInfo)
    {
        return User32::UpdateLayeredWindowIndirect(WINDOW_HANDLE, reinterpret_cast<const UPDATELAYEREDWINDOWINFO*>(pULWInfo)) ? true : false;
    }

    Window* WindowController::GetParent()
    {
        Window* window = nullptr;
        auto perThread = new_ref<PerThread>();
        HWND parent = User32::GetParent(WINDOW_HANDLE);
        window = perThread->FromHandle(parent);
        return window;
    }

    bool WindowController::DrawMenuBar()
    {
        return User32::DrawMenuBar(WINDOW_HANDLE) ? true :false;
    }

    Menu* WindowController::GetMenu()
    {
        Menu* menu = nullptr;
        HMENU hmenu = User32::GetMenu(WINDOW_HANDLE);
        menu = m_perThread->MenuFromHandle(hmenu);
        return menu;
    }

    bool WindowController::GetMenuBarInfo(long idObject, long idItem, MenuBarInfo& mbi)
    {
        return User32::GetMenuBarInfo(WINDOW_HANDLE, idObject, idItem, reinterpret_cast<PMENUBARINFO>(&mbi)) ? true : false;
    }

    bool WindowController::GetMenuItemRect(ref_of<Menu>::type menu, unsigned int item, Rect& rc)
    {
        return User32::GetMenuItemRect(WINDOW_HANDLE, (HMENU)(menu->GetHandle().Use()), item, reinterpret_cast<LPRECT>(&rc)) ? true : false;
    }

    Menu* WindowController::GetSystemMenu(bool revert)
    {
        Menu* menu = nullptr;
        HMENU hMenu = User32::GetSystemMenu(WINDOW_HANDLE, revert ? TRUE : FALSE);
        menu = m_perThread->MenuFromHandle(hMenu);
        return menu;
    }

    int WindowController::GetMenuItemFromPoint(Menu* menu, Point& point)
    {
        return User32::MenuItemFromPoint(WINDOW_HANDLE, (HMENU)(menu ? menu->GetHandle().Use() : nullptr), *(reinterpret_cast<POINT*>(&point)));
    }

    bool WindowController::HiliteMenuItem(ref_of<Menu>::type menu, unsigned int itemHilite, unsigned int hilite)
    {
        return User32::HiliteMenuItem(WINDOW_HANDLE, (HMENU)(menu->GetHandle().Use()), itemHilite, hilite) ? true : false;
    }

    int WindowController::MenuItemFromPoint(ref_of<Menu>::type menu, Point screenPoint)
    {
        return User32::MenuItemFromPoint(WINDOW_HANDLE, (HMENU)(menu->GetHandle().Use()), *(reinterpret_cast<POINT*>(&screenPoint)));
    }

    bool WindowController::SetMenu(ref_of<Menu>::type menu)
    {
        return User32::SetMenu(WINDOW_HANDLE, (HMENU)(menu->GetHandle().Use())) ? true : false;
    }

    DeviceContext* WindowController::BeginPaint(PaintStruct& paint)
    {
        DeviceContext* dc = nullptr;
        HDC hdc = User32::BeginPaint(WINDOW_HANDLE, reinterpret_cast<LPPAINTSTRUCT>(&paint));
        dc = m_perThread->DeviceContextFromHandle(hdc);
        return dc;
    }

    bool WindowController::DrawAnimatedRects(int idAni, const Rect* rcFrom, const Rect* rcTo)
    {
        return User32::DrawAnimatedRects(WINDOW_HANDLE, idAni, reinterpret_cast<const RECT*>(rcFrom), reinterpret_cast<const RECT*>(rcTo)) ? true : false;
    }

    bool WindowController::DrawCaption(ref_of<DeviceContext>::type dc, const Rect* rc, unsigned int flags)
    {
        return User32::DrawCaption(WINDOW_HANDLE, (HDC)(dc->GetHandle().Use()), reinterpret_cast<LPCRECT>(rc), flags) ? true : false;
    }

    bool WindowController::EndPaint(const PaintStruct& paint)
    {
        return User32::EndPaint(WINDOW_HANDLE, reinterpret_cast<const PAINTSTRUCT*>(&paint)) ? true : false;
    }

    bool WindowController::GetUpdateRect(Rect& rect, bool erase)
    {
        return User32::GetUpdateRect(WINDOW_HANDLE, reinterpret_cast<LPRECT>(&rect), erase ? TRUE : FALSE) ? true : false;
    }

    int WindowController::GetUpdateRgn(ref_of<Region>::type region, bool erase)
    {
        return User32::GetUpdateRgn(WINDOW_HANDLE, (HRGN)(region->GetHandle().Use()), erase ? TRUE : FALSE);
    }

    ref_of<DeviceContext>::type WindowController::GetDC()
    {
        ref_of<DeviceContext>::type dc;
        HDC hdc = User32::GetWindowDC(WINDOW_HANDLE);
        if(hdc != nullptr)
        {
            dc = m_perThread->DeviceContextFromHandle(hdc);
            dc->MustRelease();
        }
        return dc;
    }

    int WindowController::GetRgn(ref_of<Region>::type region)
    {
        return User32::GetWindowRgn(WINDOW_HANDLE, (HRGN)(region->GetHandle().Use()));
    }

    int WindowController::GetRgnBox(Rect& rc)
    {
        return User32::GetWindowRgnBox(WINDOW_HANDLE, reinterpret_cast<LPRECT>(&rc));
    }

    bool WindowController::InvalidateRect(const Rect* rect, bool erase)
    {
        return User32::InvalidateRect(WINDOW_HANDLE, reinterpret_cast<const RECT*>(rect), erase ? TRUE : FALSE) ? true : false;
    }

    bool WindowController::InvalidateRgn(ref_of<Region>::type region, bool erase)
    {
        return User32::InvalidateRgn(WINDOW_HANDLE, (HRGN)(region->GetHandle().Use()), erase ? TRUE : FALSE) ? true : false;
    }

    bool WindowController::LockUpdate()
    {
        return User32::LockWindowUpdate(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::Redraw(const Rect* rcUpdate, ref_of<Region>::type rgnUpdate, unsigned int flags)
    {
        return User32::RedrawWindow(WINDOW_HANDLE, reinterpret_cast<const RECT*>(rcUpdate), rgnUpdate.IsNull() ? (HRGN)(nullptr) : (HRGN)(rgnUpdate->GetHandle().Use()), flags) ? true : false;
    }

    int WindowController::SetRgn(ref_of<Region>::type region, bool redraw)
    {
        return User32::SetWindowRgn(WINDOW_HANDLE, (HRGN)(region->GetHandle().Use()), redraw ? TRUE : FALSE);
    }

    bool WindowController::Update()
    {
        return User32::UpdateWindow(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::ValidateRect(const Rect* rect)
    {
        return User32::ValidateRect(WINDOW_HANDLE, reinterpret_cast<const RECT*>(rect)) ? true : false;
    }

    bool WindowController::ValidateRgn(ref_of<Region>::type region)
    {
        return User32::ValidateRgn(WINDOW_HANDLE, (HRGN)(region->GetHandle().Use())) ? true : false;
    }

    ref_of<DeviceContext>::type WindowController::GetADC()
    {
        ref_of<DeviceContext>::type dc;
        HDC hdc = User32::GetDC(WINDOW_HANDLE);
        if(hdc != nullptr)
        {
            dc = m_perThread->DeviceContextFromHandle(hdc);
            dc->MustRelease();
        }
        return dc;
    }

    ref_of<DeviceContext>::type WindowController::GetADC(ref_of<Region>::type rgnClip, unsigned flags)
    {
        ref_of<DeviceContext>::type dc;
        HDC hdc = User32::GetDCEx(WINDOW_HANDLE, (HRGN)(rgnClip->GetHandle().Use()), flags);
        if(hdc != nullptr)
        {
            dc = m_perThread->DeviceContextFromHandle(hdc);
            dc->MustRelease();
        }
        return dc;
    }

    int WindowController::ReleaseDC(ref_of<DeviceContext>::type dc)
    {
        return User32::ReleaseDC(WINDOW_HANDLE, (HDC)(dc->GetHandle().Use()));
    }

    bool WindowController::ClientToScreen(Point& point)
    {
        return User32::ClientToScreen(WINDOW_HANDLE, reinterpret_cast<LPPOINT>(&point)) ? true : false;
    }

    bool WindowController::ScreenToClient(Point& point)
    {
        return User32::ScreenToClient(WINDOW_HANDLE, reinterpret_cast<LPPOINT>(&point)) ? true : false;
    }

    int WindowController::MapPoints(ref_of<Window>::type wndTo, std::vector<Point>& points)
    {
        return User32::MapWindowPoints(WINDOW_HANDLE, (HWND)(wndTo->GetHandle().Use()), reinterpret_cast<LPPOINT>(points.data()), static_cast<UINT>(points.size()));
    }

    int WindowController::TranslateAccelerator(ref_of<AcceleratorTable>::type accTable, Message* msg)
    {
        return User32::TranslateAcceleratorT(WINDOW_HANDLE, (HACCEL)(accTable->GetHandle().Use()), reinterpret_cast<LPMSG>(msg));
    }

    bool WindowController::HideCaret()
    {
        return User32::HideCaret(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::ShowCaret()
    {
        return User32::ShowCaret(WINDOW_HANDLE) ? true : false;
    }

    bool WindowController::DragDetect(Point pt)
    {
        return User32::DragDetect(WINDOW_HANDLE, *(reinterpret_cast<POINT*>(&pt))) ? true : false;
    }

    Monitor* WindowController::ToMonitor(unsigned long flags)
    {
        Monitor* monitor = nullptr;
        HMONITOR hmon = User32::MonitorFromWindow(WINDOW_HANDLE, flags);
        monitor = m_perThread->MonitorFromHandle(hmon);
        return monitor;
    }

    int __stdcall PropertiesEnumProc(HWND hwnd, LPCTSTR str, HANDLE handle)
    {
        auto perThread = new_ref<PerThread>();
        propenumproc proc = perThread->GetPropertyEnumProc();
        Window* window = perThread->FromHandle(hwnd);
        return (*proc)(window, str, handle) ? 1 : 0;
    }

    int WindowController::EnumProps(propenumproc enumFunc)
    {
        m_perThread->SetPropertyEnumProc(enumFunc);
        int result = User32::EnumPropsT(WINDOW_HANDLE, &PropertiesEnumProc);
        m_perThread->SetPropertyEnumProc(nullptr);
        return result;
    }

    void* WindowController::GetProp(const TCHAR* name)
    {
        return User32::GetPropT(WINDOW_HANDLE, name);
    }

    void* WindowController::RemoveProp(const TCHAR* name)
    {
        return User32::RemovePropT(WINDOW_HANDLE, name);
    }

    bool WindowController::SetProp(const TCHAR* name, void* data)
    {
        return User32::SetPropT(WINDOW_HANDLE, name, data) ? true : false;
    }

    // U24 (closed D44 - manual gui fix, a single-point exception to the U20 rule): FlashWindow returns the
    // window's prior active state, not a success flag, so reading it as "did it work" was meaningless for the
    // request-attention case. Switched to FlashWindowEx, which returns a genuine success BOOL: FLASHW_ALL |
    // FLASHW_TIMERNOFG flashes the title bar and border and stops once the window becomes foreground; FLASHW_STOP
    // cancels an in-progress flash. FLASHWINFO/FLASHW_* need WINVER >= 0x0500; the FlashWindowEx wrapper
    // (errorhandling.cpp:70) is unchecked - a U2 policy gap, left as-is.
    bool WindowController::Flash(bool invert)
    {
        FLASHWINFO flashInfo;
        flashInfo.cbSize = sizeof(FLASHWINFO);
        flashInfo.hwnd = WINDOW_HANDLE;
        flashInfo.uCount = 1;
        flashInfo.dwTimeout = 200;
        flashInfo.dwFlags = invert ? FLASHW_ALL | FLASHW_TIMERNOFG: FLASHW_STOP;
        return User32::FlashWindowEx(&flashInfo) ? true : false;
    }

    unsigned long long WindowController::GetClassLongPtrT(int index)
    {
        return User32::GetClassLongPtrT(WINDOW_HANDLE, index);
    }

    long long WindowController::SendMessage(unsigned int msg, unsigned long long wParam, long long lParam)
    {
        return User32::SendMessageT(WINDOW_HANDLE, msg, wParam, lParam);
    }

    int WindowController::GetClassName(tstring& className, int maxCount)
    {
        className.resize(maxCount);
        int result = User32::GetClassNameT(WINDOW_HANDLE, className.data(), maxCount);
        className.shrink_to_fit();
        return result;
    }

    unsigned short WindowController::GetClassWord(int index)
    {
        return User32::GetClassWord(WINDOW_HANDLE, index);
    }

    long WindowController::GetWindowLongT(int index)
    {
        return User32::GetWindowLongT(WINDOW_HANDLE, index);
    }

    long WindowController::SetWindowLongT(int index, long newLong)
    {
        return User32::SetWindowLongT(WINDOW_HANDLE, index, newLong);
    }

    unsigned long long WindowController::SetClassLongPtrT(int index, long long newValue)
    {
        return User32::SetClassLongPtrT(WINDOW_HANDLE, index, newValue);
    }

    unsigned short WindowController::SetClassWord(int index, unsigned short newValue)
    {
        return User32::SetClassWord(WINDOW_HANDLE, index, newValue);
    }

    long long WindowController::SetWindowLongPtrT(int index, long long newValue)
    {
        return User32::SetWindowLongPtrT(WINDOW_HANDLE, index, newValue);
    }

    long long WindowController::GetWindowLongPtrT(int index)
    {
        return User32::GetWindowLongPtrT(WINDOW_HANDLE, index);
    }

    long long WindowController::SendIMEMessageEx(long long param)
    {
        return User32::SendIMEMessageExT(WINDOW_HANDLE, param);
    }

    unsigned int WindowController::GetDPI()
    {
        return User32::GetDpiForWindow(WINDOW_HANDLE);
    }

    bool WindowController::SetContextHelpId(unsigned long contextHelpId)
    {
        return User32::SetWindowContextHelpId(WINDOW_HANDLE, contextHelpId);
    }

    unsigned long WindowController::GetContextHelpId()
    {
        return User32::GetWindowContextHelpId(WINDOW_HANDLE);
    }

    bool WindowController::Help(const tstring& help, unsigned int command, unsigned long long data)
    {
        return User32::WinHelpT(WINDOW_HANDLE, help.c_str(), command, data) ? true : false;
    }

    void WindowController::NotifyEvent(unsigned long event, long object, long child)
    {
        return User32::NotifyWinEvent(event, WINDOW_HANDLE, object, child);
    }

    bool WindowController::KillTimer(unsigned long long idEvent)
    {
        return User32::KillTimer(WINDOW_HANDLE, idEvent);
    }

    unsigned long long WindowController::SetTimer(unsigned long long idEvent, unsigned int elapse, TimerProc timerFunc)
    {
        return User32::SetTimer(WINDOW_HANDLE, idEvent, elapse, reinterpret_cast<TIMERPROC>(timerFunc));
    }

    void WindowController::DragAcceptFiles(bool accept)
    {
        Shell::DragAcceptFiles(WINDOW_HANDLE, accept ? TRUE : FALSE);
    }

    void WindowController::DwmEnableBlurBehindWindow(const Dwm_BlurBehind* pBlurBehind)
    {
        HRESULT hresult = DWM::EnableBlurBehindWindow(WINDOW_HANDLE, reinterpret_cast<const DWM_BLURBEHIND*>(pBlurBehind));
        if(hresult != S_OK)
        {
            //TODO: Proces the HRESULT into an error
        }
    }

    void WindowController::SetTheme(const wchar_t* subAppName, const wchar_t* subIdList)
    {
        HRESULT hr = UXTheme::SetWindowTheme(WINDOW_HANDLE, subAppName, subIdList);
        if(hr != S_OK)
        {
            //TODO:: Process the HRESULT into an error
        }
    }

    Window* WindowController::SetFocus()
    {
        Window* window = nullptr;
        HWND hwnd = User32::SetFocus(WINDOW_HANDLE);
        window = m_perThread->FromHandle(hwnd);
        return window;
    }

    bool WindowController::Destroy()
    {
        bool result = User32::DestroyWindow(WINDOW_HANDLE) ? true : false;
        m_window.Dispose();
        return result;
    }

    unsigned short WindowController::GetId() const
    {
        return 0;
    }

}}}//qor::platform::win

#undef WINDOW_HANDLE