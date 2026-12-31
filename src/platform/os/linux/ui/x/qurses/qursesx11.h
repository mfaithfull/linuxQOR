// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/linux/ui/x/qurses/qursesx11.md

#ifndef QOR_PP_H_OS_LINUX_UI_X_QURSES_QURSEX11
#define QOR_PP_H_OS_LINUX_UI_X_QURSES_QURSEX11

#include "src/configuration/configuration.h"
#include "src/framework/ui/qurses/qursesfeature.h"
#include "src/qor/memory/reference/reference.h"
#include "x11_platform.h"

namespace qor { namespace ui { namespace lin { namespace x {

    class qor_pp_module_interface(QOR_LINQURSES) Qurses : public qor::ui::Qurses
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

        ref_of<qurses::X11Platform>::type m_platform;

    };

}}}}//qor::ui::lin::x

#endif//QOR_PP_H_OS_LINUX_UI_X_QURSES_QURSEX11