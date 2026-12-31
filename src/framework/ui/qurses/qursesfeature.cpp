// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/qursesfeature.md

#include "src/configuration/configuration.h"

#include "src/framework/ui/qurses/qursesfeature.h"
#include "src/framework/ui/qurses/core/screen.h"

namespace qor { namespace ui {

    Qurses::Qurses()
    {
    }

    Qurses::~Qurses() noexcept
    {
    }

    void Qurses::Setup()
    {
        qurses::Screen::InitScr();
    }

    void Qurses::Shutdown()
    {
        qurses::Screen& screen = qurses::Screen::Get();

        if (screen.alive())
        {
            screen.EndWin();
        }
    }

    bool Qurses::HasResize()
    {
        return false;
    }

    bool Qurses::HasColor()
    {
        return false;
    }

    bool Qurses::HasClipboard()
    {
        return false;
    }

    bool Qurses::HasWide()
    {
        return false;
    }

}}//qor::ui