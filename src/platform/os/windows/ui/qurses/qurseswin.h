// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/qurses/qurseswin.md

#ifndef QOR_PP_H_OS_WINDOWS_UI_QURSES_QURSESWIN
#define QOR_PP_H_OS_WINDOWS_UI_QURSES_QURSESWIN

#include "src/configuration/configuration.h"
#include "src/framework/ui/qurses/qursesfeature.h"
#include "src/qor/memory/reference/reference.h"
#include "wincon_platform.h"

namespace qor { namespace ui { namespace win {

    class qor_pp_module_interface(QOR_WINQURSES) Qurses : public qor::ui::Qurses
    {
    public:

        Qurses();
        ~Qurses() noexcept;
        Qurses(Qurses&& other) = delete;
        Qurses(const Qurses& other) = delete;
        Qurses& operator=(Qurses&& other) = delete;
        Qurses& operator=(const Qurses& other) = delete;

        virtual void Setup();
        virtual void Shutdown();

        virtual bool HasResize();
        virtual bool HasColor();
        virtual bool HasClipboard();
        virtual bool HasWide();

    private:

        ref_of<qurses::WinConPlatform>::type m_platform;

    };

}}}//qor::ui::win

#endif//QOR_PP_H_OS_WINDOWS_UI_QURSES_QURSESWIN