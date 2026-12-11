// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/toplevel.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_TOPLEVEL
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_TOPLEVEL

#include "interactive.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    struct TitleBarInfoEx
    {
        unsigned long cbSize{sizeof(TitleBarInfoEx)};
        Rect rcTitleBar;
        unsigned long rgstate[TitleBarChildren + 1];
        Rect rgrect[TitleBarChildren + 1];
    };

    class qor_pp_module_interface(QOR_WINGUI) TopLevelLifetimeHandler : public LifetimeHandler
    {
        long long OnDestroy(Window& window, unsigned int uMsg, unsigned long long wParam, long long lParam);
    };

    class qor_pp_module_interface(QOR_WINGUI) TopLevelWindowHandler : public InteractiveWindowHandler
    {
    public:

        typedef bool(*cmd_callback)(Window& window, WindowController* ctrl);

        struct Command
        {
            WindowController* ctrl;
            cmd_callback cb;
        };

        TopLevelWindowHandler();
        virtual ~TopLevelWindowHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        virtual bool OnActivateApp(bool bActivate, unsigned long dwThreadID);
        virtual bool OnEnterIdle(unsigned short wWhy, Window& who);
        virtual bool OnSysCommand(Window& window, unsigned short code, unsigned short wYPos, unsigned short wXPos, bool bAcceleratorUsed, bool bMnemonic, unsigned long long wParam, long long lParam);
        virtual void OnDropFiles(void* hDropInfo);
        virtual bool OnQueryEndSession(bool bLoggingOff);
        virtual void OnEndSession(bool bEnd, bool bLoggingOff);
        virtual bool OnQueryNewPalette();
        virtual void OnPaletteChanged(Window& changeSource);
        virtual bool OnCommand(Window& window, unsigned short wNotify, unsigned short wID, long long lParam);
        virtual bool OnGetTitleBarInfo(TitleBarInfoEx* titleBarInfo);

        virtual bool OnSysCommandClose(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnSysCommandContextHelp();
        virtual bool OnSysCommandDefault();
        virtual bool OnSysCommandHotKey();
        virtual bool OnSysCommandHScroll();
        virtual bool OnSysCommandVScroll();
        virtual bool OnSysCommandKeyMenu();
        virtual bool OnSysCommandMaximize();
        virtual bool OnSysCommandMinimize();
        virtual bool OnSysCommandMonitorPower();
        virtual bool OnSysCommandMouseMenu();
        virtual bool OnSysCommandMove();
        virtual bool OnSysCommandNextWindow();
        virtual bool OnSysCommandPrevWindow();
        virtual bool OnSysCommandRestore();
        virtual bool OnSysCommandScreenSaver();
        virtual bool OnSysCommandSize();
        virtual bool OnSysCommandTaskList();

        void SetCommandCallback(ref_of<WindowController>::type ctrl, unsigned short notification, cmd_callback cb);

    private:

        unsigned long MakeKey(unsigned short id, unsigned short notification)
        {
            unsigned long lid = (static_cast<unsigned long>(id)) << 16;
            return lid | (static_cast<unsigned long>(notification));
        }

        std::map<unsigned long, Command> m_commandMap;
    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_TOPLEVEL