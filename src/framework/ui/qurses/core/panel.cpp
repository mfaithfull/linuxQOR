// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/panel.md

#include "src/configuration/configuration.h"

#include "src/framework/ui/qurses/core/panel.h"

#include "src/framework/ui/qurses/core/screen.h"

namespace qor { namespace ui { namespace qurses {

/* PanelStack implementation */

PanelStack& PanelStack::instance()
{
    static PanelStack stack;
    return stack;
}

void PanelStack::initializeStdscrPseudoPanel()
{
    if (!stdscr_pseudo_panel_.win_)
    {
        stdscr_pseudo_panel_.win_ = &Screen::Get().StdScr();
        stdscr_pseudo_panel_.start_y_ = 0;
        stdscr_pseudo_panel_.start_x_ = 0;
        stdscr_pseudo_panel_.end_y_ = Screen::Get().Lines();
        stdscr_pseudo_panel_.end_x_ = Screen::Get().Cols();
        stdscr_pseudo_panel_.user_ = "stdscr";
        stdscr_pseudo_panel_.obscure_ = nullptr;
    }
}

bool PanelStack::panelsOverlapped(Panel* pan1, Panel* pan2)
{
    if (!pan1 || !pan2)
        return false;

    return ((pan1->start_y_ >= pan2->start_y_ && pan1->start_y_ < pan2->end_y_)
         || (pan2->start_y_ >= pan1->start_y_ && pan2->start_y_ < pan1->end_y_))
        && ((pan1->start_x_ >= pan2->start_x_ && pan1->start_x_ < pan2->end_x_)
         || (pan2->start_x_ >= pan1->start_x_ && pan2->start_x_ < pan1->end_x_));
}

void PanelStack::freeObscure(Panel* pan)
{
    PanelObs* tobs = pan->obscure_;  /* "this" one */
    PanelObs* nobs;                 /* "next" one */

    while (tobs)
    {
        nobs = tobs->above_;
        delete tobs;
        tobs = nobs;
    }
    pan->obscure_ = nullptr;
}

void PanelStack::pairwiseOverride(Panel* pan, Panel* pan2)
{
    const int sy1 = pan->start_y_, sy2 = pan2->start_y_;
    const int end_y = QMin(pan->end_y_, pan2->end_y_);
    int y = QMax(sy1, sy2);

    while (y < end_y)
    {
        Window* w1 = pan->win_;
        Window* w2 = pan2->win_;

        if (w1 && w2 && w1->IsLineTouched(y - sy1))
            w2->TouchLine(y - sy2, 1);
        y++;
    }
}

void PanelStack::override(Panel* pan, int show)
{
    Panel* pan2;
    PanelObs* tobs = pan->obscure_;      /* "this" one */

    if (show == 1)
    {
        Window* w = pan->win_;
        if (w)
            w->TouchWin();
    }
    else if (!show)
    {
        Window* w = pan->win_;
        if (w)
            w->TouchWin();

        Window* ws = stdscr_pseudo_panel_.win_;
        if (ws)
            ws->TouchWin();
    }
    else if (show == -1)
        while (tobs && (tobs->panel_ != pan))
            tobs = tobs->above_;

    while (tobs)
    {
        if ((pan2 = tobs->panel_) != pan)
            pairwiseOverride(pan, pan2);

        tobs = tobs->above_;
    }
    pairwiseOverride(&stdscr_pseudo_panel_, pan);
}

void PanelStack::calculateObscure()
{
    Panel* pan = bottom_;
    PanelObs* lobs;     /* last one */

    while (pan)
    {
        if (pan->obscure_)
            freeObscure(pan);

        lobs = nullptr;
        Panel* pan2 = bottom_;

        while (pan2)
        {
            if (panelsOverlapped(pan, pan2))
            {
                PanelObs* tobs = new PanelObs;

                tobs->panel_ = pan2;
                tobs->above_ = nullptr;

                if (lobs)
                    lobs->above_ = tobs;
                else
                    pan->obscure_ = tobs;

                lobs = tobs;
            }

            pan2 = pan2->above_;
        }

        override(pan, 1);
        pan = pan->above_;
    }
}

bool PanelStack::panelIsLinked(const Panel* pan) const
{
    const Panel* pan2 = bottom_;

    while (pan2)
    {
        if (pan2 == pan)
            return true;

        pan2 = pan2->above_;
    }

    return false;
}

void PanelStack::panelLinkTop(Panel* pan)
{
    pan->above_ = nullptr;
    pan->below_ = nullptr;

    if (top_)
    {
        top_->above_ = pan;
        pan->below_ = top_;
    }

    top_ = pan;

    if (!bottom_)
        bottom_ = pan;

    calculateObscure();
}

void PanelStack::panelLinkBottom(Panel* pan)
{
    pan->above_ = nullptr;
    pan->below_ = nullptr;

    if (bottom_)
    {
        bottom_->below_ = pan;
        pan->above_ = bottom_;
    }

    bottom_ = pan;

    if (!top_)
        top_ = pan;

    calculateObscure();
}

void PanelStack::panelUnlink(Panel* pan)
{
    Panel* prev;
    Panel* next;

    override(pan, 0);
    freeObscure(pan);

    prev = pan->below_;
    next = pan->above_;

    if (prev)
    {
        prev->above_ = next;
        if (next)
            next->below_ = prev;
    }
    else if (next)
        next->below_ = prev;

    if (pan == bottom_)
        bottom_ = next;

    if (pan == top_)
        top_ = prev;

    calculateObscure();

    pan->above_ = nullptr;
    pan->below_ = nullptr;
}

int PanelStack::BottomPanel(Panel* pan)
{
    if (!pan)
        return ERR;

    if (pan == bottom_)
        return OK;

    if (panelIsLinked(pan))
        HidePanel(pan);

    panelLinkBottom(pan);

    return OK;
}

int PanelStack::DelPanel(Panel* pan)
{
    if (pan)
    {
        if (panelIsLinked(pan))
            HidePanel(pan);

        freeObscure(pan);
        delete pan;
        return OK;
    }

    return ERR;
}

int PanelStack::HidePanel(Panel* pan)
{
    if (!pan)
        return ERR;

    if (!panelIsLinked(pan))
    {
        pan->above_ = nullptr;
        pan->below_ = nullptr;
        return ERR;
    }

    panelUnlink(pan);

    return OK;
}

int PanelStack::MovePanel(Panel* pan, int starty, int startx)
{
    if (!pan)
        return ERR;

    if (panelIsLinked(pan))
        override(pan, 0);

    Window* win = pan->win_;
    if (!win)
        return ERR;

    if (win->MvWin(starty, startx) == ERR)
        return ERR;

    int begy, begx, maxy, maxx;
    win->GetBegYx(begy, begx);
    win->GetMaxY(maxy, maxx);
    pan->start_y_ = begy;
    pan->start_x_ = begx;
    pan->end_y_ = begy + maxy;
    pan->end_x_ = begx + maxx;

    if (panelIsLinked(pan))
        calculateObscure();

    return OK;
}

Panel* PanelStack::NewPanel(Window& win)
{
    initializeStdscrPseudoPanel();

    Panel* pan = new Panel(win);

    int begy, begx, maxy, maxx;
    win.GetBegYx(begy, begx);
    win.GetMaxY(maxy, maxx);

    pan->start_y_ = begy;
    pan->start_x_ = begx;
    pan->end_y_ = begy + maxy;
    pan->end_x_ = begx + maxx;

    ShowPanel(pan);

    return pan;
}

Panel* PanelStack::PanelAbove(const Panel* pan) const
{
    return pan ? pan->above_ : bottom_;
}

Panel* PanelStack::PanelBelow(const Panel* pan) const
{
    return pan ? pan->below_ : top_;
}

int PanelStack::PanelHidden(const Panel* pan) const
{
    if (!pan)
        return ERR;

    return panelIsLinked(pan) ? ERR : OK;
}

const void* PanelStack::PanelUserPtr(const Panel* pan) const
{
    return pan ? pan->user_ : nullptr;
}

Window* PanelStack::PanelWindow(const Panel* pan) const
{
    if (!pan)
        return nullptr;

    return pan->win_;
}

int PanelStack::ReplacePanel(Panel* pan, Window& win)
{
    if (!pan)
        return ERR;

    if (panelIsLinked(pan))
        override(pan, 0);

    pan->win_ = &win;
    int begy, begx, maxy, maxx;
    win.GetBegYx(begy, begx);
    win.GetMaxY(maxy, maxx);
    pan->start_y_ = begy;
    pan->start_x_ = begx;
    pan->end_y_ = begy + maxy;
    pan->end_x_ = begx + maxx;

    if (panelIsLinked(pan))
        calculateObscure();

    return OK;
}

int PanelStack::SetPanelUserPtr(Panel* pan, const void* uptr)
{
    if (!pan)
        return ERR;

    pan->user_ = uptr;
    return OK;
}

int PanelStack::ShowPanel(Panel* pan)
{
    if (!pan)
        return ERR;

    if (pan == top_)
        return OK;

    if (panelIsLinked(pan))
        HidePanel(pan);

    panelLinkTop(pan);

    return OK;
}

int PanelStack::TopPanel(Panel* pan)
{
    return ShowPanel(pan);
}

void PanelStack::UpdatePanels()
{
    Panel* pan = bottom_;

    while (pan)
    {
        override(pan, -1);
        pan = pan->above_;
    }

    if (Screen::Get().StdScr().IsWinTouched())
    {
        Window* ws = stdscr_pseudo_panel_.win_;
        if (ws)
            ws->wnoutrefresh();
    }

    pan = bottom_;

    while (pan)
    {
        Window* w = pan->win_;

        if ((w && w->IsWinTouched()) || !pan->above_)
        {
            if (w)
                w->wnoutrefresh();
        }

        pan = pan->above_;
    }
}

/* Panel class implementation */

Panel::~Panel()
{
    /* Defensive: release the obscuring chain if the panel is deleted
     * without going through DelPanel. Does NOT delete the window. */
    PanelStack::freeObscure(this);
}

Panel::Panel(qor::ui::qurses::Window& win) : win_(&win)
{
}

Panel* Panel::Create(qor::ui::qurses::Window& win)
{
    return PanelStack::instance().NewPanel(win);
}

int Panel::Del()
{
    return PanelStack::instance().DelPanel(this);
}

int Panel::Show()
{
    return PanelStack::instance().ShowPanel(this);
}

int Panel::Hide()
{
    return PanelStack::instance().HidePanel(this);
}

int Panel::Top()
{
    return PanelStack::instance().TopPanel(this);
}

int Panel::Bottom()
{
    return PanelStack::instance().BottomPanel(this);
}

int Panel::Move(int y, int x)
{
    return PanelStack::instance().MovePanel(this, y, x);
}

Panel* Panel::Above() const
{
    return PanelStack::instance().PanelAbove(this);
}

Panel* Panel::Below() const
{
    return PanelStack::instance().PanelBelow(this);
}

bool Panel::Hidden() const
{
    return PanelStack::instance().PanelHidden(this) == OK;
}

const void* Panel::UserPtr() const
{
    return PanelStack::instance().PanelUserPtr(this);
}

int Panel::SetUserPtr(const void* p)
{
    return PanelStack::instance().SetPanelUserPtr(this, p);
}

Window* Panel::GetWindow() const
{
    return win_;
}

int Panel::ReplaceWindow(qor::ui::qurses::Window& win)
{
    return PanelStack::instance().ReplacePanel(this, win);
}

}}}//qor::ui::qurses
