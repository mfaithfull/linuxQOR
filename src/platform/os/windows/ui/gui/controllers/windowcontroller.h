// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/controllers/windowcontroller.md

#ifndef QOR_PP_H_WINDOWS_GUI_WINDOWCONTROLLER
#define QOR_PP_H_WINDOWS_GUI_WINDOWCONTROLLER

#include <vector>

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/reference/newref.h"
#include "src/platform/os/windows/common/structures.h"
#include "src/platform/os/windows/common/handles/handle.h"
#include "../window.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/devicecontext.h"
#include "src/platform/os/windows/common/drawing/size.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/region.h"
#include "../perthread.h"

#ifdef SendMessage
#   undef SendMessage
#   undef GetProp
#   undef RemoveProp
#   undef SetProp
#   undef GetClassName
#endif

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{

    struct qor_pp_module_interface(QOR_WINGUI) Dwm_BlurBehind
    {
        unsigned long dwFlags;
        int fEnable;
        void* hRgnBlur;
        int fTransitionOnMaximized;
    };

    constexpr int countTitleBarChildren = 5;

    //Titlebar information.
    struct qor_pp_module_interface(QOR_WINGUI) TitleBarInfo
    {
        unsigned long cbSize{sizeof(TitleBarInfo)};
        Rect rcTitleBar;
        unsigned long rgstate[countTitleBarChildren + 1];
    };

    struct qor_pp_module_interface(QOR_WINGUI) WindowInfo
    {
        unsigned long cbSize{sizeof(WindowInfo)};
        Rect rcWindow;
        Rect rcClient;
        unsigned long dwStyle;
        unsigned long dwExStyle;
        unsigned long dwWindowStatus;
        unsigned int cxWindowBorders;
        unsigned int cyWindowBorders;
        unsigned short atomWindowType;
        unsigned short wCreatorVersion;
    };

    //U26 (api_layer/user, closed 11 Nov 2026 as D45) - the layout is verified, the contract is not enforced. Measured
    //field-by-field against the SDK WINDOWPLACEMENT: 44 bytes, every offset identical on both arches, so the
    //reinterpret_cast at windowcontroller.cpp:252 (GetPlacement) and :382 (SetPlacement) into the layer's
    //user32.h:176 GetWindowPlacement / :206 SetWindowPlacement is sound. What is unsound is the SDK precondition:
    //both entry points require lpwndpl->length == sizeof(WINDOWPLACEMENT) (winuser.h:4768, :4775), and length here
    //has no initializer - the same uninitialization as ScrollInfo::nPos in controllers/s_s/scrollbarcontroller.h - so a default-constructed placement asks the layer
    //to act on an indeterminate length. Latent: WindowController::GetPlacement (this header :186) and SetPlacement
    //(:210) have 0 in-tree callers anywhere in src, examples or test. The fix is this published header: initialize
    //length{sizeof(WindowPlacement)} and pin the mirror with static_assert(sizeof(WindowPlacement) == sizeof(WINDOWPLACEMENT)).
    //winqor_gui surface, so the U20 rule records it rather than performing it.
    struct qor_pp_module_interface(QOR_WINGUI) WindowPlacement
    {
        unsigned int  length{sizeof(WindowPlacement)};
        unsigned int  flags;
        unsigned int  showCmd;
        Point ptMinPosition;
        Point ptMaxPosition;
        Rect  rcNormalPosition;
    #ifdef _MAC
        Rect  rcDevice;
    #endif
    };

    struct qor_pp_module_interface(QOR_WINGUI) UpdateLayeredWindowInfo
    {
        unsigned long cbSize{sizeof(UpdateLayeredWindowInfo)};
        void* hdcDst;
        const Point* pptDst;
        const Size* psize;
        void* hdcSrc;
        const Point* pptSrc;
        unsigned long crKey;
        const BlendFunction* pblend;
        unsigned long dwFlags;
        const Rect* prcDirty;
    };

    struct qor_pp_module_interface(QOR_WINGUI) AltTabInfo
    {
        unsigned long cbSize{sizeof(AltTabInfo)};
        int cItems;
        int cColumns;
        int cRows;
        int iColFocus;
        int iRowFocus;
        int cxItem;
        int cyItem;
        Point ptStart;
    };

    //Menubar information
    struct qor_pp_module_interface(QOR_WINGUI) MenuBarInfo
    {
        unsigned long cbSize{sizeof(MenuBarInfo)};
        Rect rcBar;          // rect of bar, popup, item
        void* hMenu;         // real menu handle of bar, popup
        void* hwndMenu;       // hwnd of item submenu if one
        int fBarFocused:1;  // bar, popup has the focus
        int fFocused:1;     // item has the focus
        int fUnused:30;     // reserved
    };

    class qor_pp_module_interface(QOR_WINGUI) WindowController
    {
    public:

        WindowController()
        {
            m_perThread = new_ref<PerThread>();
        }

        WindowController(ref_of<Window>::type window) : m_window(window)
        {
            m_perThread = new_ref<PerThread>();
            m_window->SetController(this);
        }

        virtual ~WindowController() = default;

        bool AdjustRect(Rect& rect, unsigned long style, bool menu, unsigned long exStyle);
        bool AdjustRectForDpi(Rect& rect, unsigned long style, bool menu, unsigned long exStyle, unsigned int dpi);
        bool Enable(bool enable);
        bool IsEnabled();
        bool RegisterHotKey(int id, unsigned int modifiers, unsigned int vk);
        bool UnregisterHotKey(int id);
        bool Animate(unsigned long time, unsigned long flags);
        unsigned int ArrangeIconicWindows();
        bool BringToTop();
        unsigned short CascadeChildWindows(unsigned short flags);
        unsigned short CascadeWindows(unsigned int how, const Rect* rect, std::vector<ref_of<Window>::type>& childWindows);
        Window* ChildWindowFromPoint(Point point);
        Window* ChildWindowFromPoint(Point point, unsigned int flags);
        bool Close();
        bool DeregisterShellHook();
        bool EndTask(bool shutDown, bool force);
        bool EnumChildWindows(wndenumproc lpEnumFunc, long long lParam);

/*
        static HWND FindWindowExT(HWND hwndParent, HWND hwndChildAfter, LPCTSTR lpszClass, LPCTSTR lpszWindow);
*/
        bool GetAltTabInfo(int item, AltTabInfo& ati, std::wstring& itemText);
        Window* GetAncestor(unsigned int flags);
        bool GetClientRect(Rect& rect);
        Window* GetLastActivePopup();
        bool GetColourKey(unsigned long& colourKey);
        bool GetAlpha(unsigned char& alpha);
        Window* GetParent();
        bool GetTitleBarInfo(TitleBarInfo& ti);
        Window* GetTopChild();
        Window* GetRelatedWindow(unsigned cmd);
        bool GetInfo(WindowInfo& wi);
        std::wstring GetModuleFileNameW();
        bool GetPlacement(WindowPlacement& placement);
        bool GetRect(Rect& rc);
        std::wstring GetText();
        int GetTextLengthT();
        unsigned long GetThreadProcessId(unsigned long& processId);

        bool IsChild(ref_of<Window>::type window);
        bool IsHungApp();
        bool IsIconic();
        bool Is();
        bool IsUnicode();
        bool IsVisible();
        bool IsZoomed();
        void LogicalToPhysicalPoint(Point& point);
        bool Move(int x, int y, int width, int height, bool repaint);
        bool OpenIcon();
        void PhysicalToLogicalPoint(Point& point);
        Window* RealChildWindowFromPoint(Point parentClientCoords);
        std::wstring RealGetClass(size_t bufferSize);
        bool RegisterShellHook();
        bool SetAsForeground();
        bool SetColourKey(unsigned long crKey);
        bool SetAlpha(unsigned char alpha);
        Window* SetParent(ref_of<Window>::type newParent);
        bool SetPlacement(const WindowPlacement& placement);
        bool SetPos(Window* insertAfter, int x, int y, int cx, int cy, unsigned int flags);
        bool SetPosTop(int x, int y, int cx, int cy, unsigned int flags);
        bool SetPosBottom(int x, int y, int cx, int cy, unsigned int flags);
        bool SetPosTopmost(int x, int y, int cx, int cy, unsigned int flags);
        bool SetPosNoTopmost(int x, int y, int cx, int cy, unsigned int flags);
        bool SetText(std::wstring& text);
        bool ShowOwnedPopups(bool show);
        bool Show(int how = swNormal);
        bool ShowAsync(int how = swNormal);
        void SwitchToThis(bool altTab);
        unsigned short TileChildren(unsigned int how, Rect& rc, std::vector<ref_of<Window>::type>& children);
        bool UpdateLayered(ref_of<DeviceContext>::type dcDst, Point& ptDest, Size& size, ref_of<DeviceContext>::type dcSrc, Point& ptSrc, unsigned long crKey, BlendFunction* blend, unsigned long flags);
        bool UpdateLayeredIndirect(const UpdateLayeredWindowInfo* pULWInfo);

        bool DrawMenuBar();
        Menu* GetMenu();
        bool GetMenuBarInfo(long idObject, long idItem, MenuBarInfo& mbi);
        bool GetMenuItemRect(ref_of<Menu>::type menu, unsigned int item, Rect& rc);
        Menu* GetSystemMenu(bool revert);
        int GetMenuItemFromPoint(Menu* menu, Point& point);
        bool HiliteMenuItem(ref_of<Menu>::type menu, unsigned int itemHilite, unsigned int hilite);
        int MenuItemFromPoint(ref_of<Menu>::type menu, Point screenPoint);
        bool SetMenu(ref_of<Menu>::type menu);

        DeviceContext* BeginPaint(PaintStruct& paint);
        bool DrawAnimatedRects(int idAni, const Rect* rcFrom, const Rect* rcTo);
        bool DrawCaption(ref_of<DeviceContext>::type dc, const Rect* rc, unsigned int flags);
        bool EndPaint(const PaintStruct& paint);
        bool GetUpdateRect(Rect& rect, bool erase);
        int GetUpdateRgn(ref_of<Region>::type region, bool erase);
        ref_of<DeviceContext>::type GetDC();
        int GetRgn(ref_of<Region>::type region);
        int GetRgnBox(Rect& rc);
        bool InvalidateRect(const Rect* rect, bool erase);
        bool InvalidateRgn(ref_of<Region>::type region, bool erase);
        bool LockUpdate();
        bool Redraw(const Rect* rcUpdate, ref_of<Region>::type rgnUpdate, unsigned int flags);
        int SetRgn(ref_of<Region>::type region, bool redraw);
        bool Update();
        bool ValidateRect(const Rect* rect);
        bool ValidateRgn(ref_of<Region>::type region);
        ref_of<DeviceContext>::type GetADC();
        ref_of<DeviceContext>::type GetADC(ref_of<Region>::type rgnClip, unsigned flags);
        int ReleaseDC(ref_of<DeviceContext>::type dc);
        bool ClientToScreen(Point& point);
        bool ScreenToClient(Point& point);
        int MapPoints(ref_of<Window>::type wndTo, std::vector<Point>& points);
        int TranslateAccelerator(ref_of<AcceleratorTable>::type accTable, Message* msg);
        bool HideCaret();
        bool ShowCaret();

        bool DragDetect(Point pt);
        Monitor* ToMonitor(unsigned long flags);
        int EnumProps(propenumproc lpEnumFunc);
/*
        static int EnumPropsExT(HWND hWnd, PROPENUMPROCEX lpEnumFunc, LPARAM lParam);
        */
        void* GetProp(const TCHAR* name);
        void* RemoveProp(const TCHAR* name);
        bool SetProp(const TCHAR* name, void* data);
        bool Flash(bool bInvert);
        unsigned long long GetClassLongPtrT(int index);
        long long SendMessage(unsigned int msg, unsigned long long wParam, long long lParam);
        int GetClassName(tstring& className, int maxCount);
        unsigned short GetClassWord(int index);
        long GetWindowLongT(int index);
        long SetWindowLongT(int index, long newLong);
        unsigned long long SetClassLongPtrT(int index, long long newValue);
        unsigned short SetClassWord(int index, unsigned short newValue);
        long long SetWindowLongPtrT(int index, long long newValue);
        long long GetWindowLongPtrT(int index);
        long long SendIMEMessageEx(long long param);
        unsigned int GetDPI();
        bool SetContextHelpId(unsigned long contextHelpId);
        unsigned long GetContextHelpId();
        bool Help(const tstring& help, unsigned int command, unsigned long long data);
        void NotifyEvent(unsigned long event, long object, long child);
        bool KillTimer(unsigned long long idEvent);
        unsigned long long SetTimer(unsigned long long idEvent, unsigned int elapse, TimerProc timerFunc);
        /*
        BOOL PrintWindow(HWND hwnd, HDC hdcBlt, UINT nFlags);
*/
        //Shell interaction
        void DragAcceptFiles(bool accept);

        //DWM interaction
        void DwmEnableBlurBehindWindow(const Dwm_BlurBehind* pBlurBehind);

        //long ExtendFrameIntoClientArea(const MARGINS* pMarInset);
        //HRESULT GetWindowAttribute(HWND hwnd,DWORD dwAttribute, PVOID pvAttribute, DWORD cbAttribute);
        //HRESULT InvalidateIconicBitmaps(HWND hwnd);
        //HRESULT RegisterThumbnail(HWND hwndDestination, HWND hwndSource, PHTHUMBNAIL phThumbnailId);
        //HRESULT SetIconicLivePreviewBitmap(HWND hwnd, HBITMAP hbmp, POINT* pptClient, DWORD dwSITFlags);
        //HRESULT SetIconicThumbnail(HWND hwnd, HBITMAP hbmp, DWORD dwSITFlags);
        //HRESULT SetWindowAttribute(HWND hwnd, DWORD dwAttribute, LPCVOID pvAttribute, DWORD cbAttribute);
        //HRESULT TransitionOwnedWindow(HWND hwnd, DWMTRANSITION_OWNEDWINDOW_TARGET target);

        void SetTheme(const wchar_t* subAppName, const wchar_t* subIdList);

        Window* SetFocus();
        bool Destroy();

        ref_of<Window>::type GetWindow();
        unsigned long GetStyle() const;
        virtual unsigned short GetId() const;

    protected:

        ref_of<Window>::type m_window;
        ref_of<PerThread>::type m_perThread;
    };

}}}//qor::platform::nswindow

#endif//QOR_PP_H_WINDOWS_GUI_WINDOWCONTROLLER