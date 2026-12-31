// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/panel.md

#ifndef QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_PANEL
#define QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_PANEL

#include "src/configuration/configuration.h"
#include "src/framework/ui/qurses/core/window.h"

namespace qor { namespace ui { namespace qurses {

class Screen;

class Panel;

/* PanelObs — one obscuring relationship between two panels
 * (docs/CPP_PLAN6.md §7): the PANELOBS linked list becomes a direct
 * member chain owned by Panel::obscure_. */
struct PanelObs {
    PanelObs* above_ = nullptr;
    Panel* panel_ = nullptr;
};

/* Panel — owns its stack state directly (docs/CPP_PLAN6.md §7).
 *
 * The C ::panel struct is gone: win_/start_y_/end_y_/start_x_/end_x_/
 * below_/above_/user_/obscure_ are direct members. PanelStack manages the
 * doubly-linked list and the obscuring relationships; Panel::handle() and
 * the ::panel* registry bridge are removed. */
class qor_pp_module_interface(QOR_QURSES) Panel {
public:
    ~Panel();

    static Panel* Create(Window& win);
    int Del();
    int Show();
    int Hide();
    int Top();
    int Bottom();
    int Move(int y, int x);
    Panel* Above() const;
    Panel* Below() const;
    bool Hidden() const;
    const void* UserPtr() const;
    int SetUserPtr(const void* p);
    int ReplaceWindow(Window& win);

private:
    Panel() = default;
    explicit Panel(Window& win);

    Window* win_ = nullptr;
    int start_y_ = 0;
    int end_y_ = 0;
    int start_x_ = 0;
    int end_x_ = 0;
    Panel* below_ = nullptr;
    Panel* above_ = nullptr;
    const void* user_ = nullptr;
    PanelObs* obscure_ = nullptr;

    friend class PanelStack;
    friend class Screen;

public:
    Window* GetWindow() const;
};

/* PanelStack — owns the panel stack state (docs/CPP_PLAN4.md §3.3).
 *
 * The leaky globals from panel.c (_bottom_panel, _top_panel,
 * _stdscr_pseudo_panel) become private members of this singleton.
 * PanelStack manages the doubly-linked list of panels and the obscuring
 * relationships between them; everything is typed Panel* now (§7).
 */
class qor_pp_module_interface(QOR_QURSES) PanelStack {
public:
    static PanelStack& instance();

    Panel* bottom() const { return bottom_; }
    Panel* top() const { return top_; }
    const Panel* stdscrPseudoPanel() const { return &stdscr_pseudo_panel_; }

    void initializeStdscrPseudoPanel();
    void calculateObscure();

    int BottomPanel(Panel* pan);
    int DelPanel(Panel* pan);
    int HidePanel(Panel* pan);
    int MovePanel(Panel* pan, int starty, int startx);
    Panel* NewPanel(Window& win);
    Panel* PanelAbove(const Panel* pan) const;
    Panel* PanelBelow(const Panel* pan) const;
    int PanelHidden(const Panel* pan) const;
    const void* PanelUserPtr(const Panel* pan) const;
    Window* PanelWindow(const Panel* pan) const;
    int ReplacePanel(Panel* pan, Window& win);
    int SetPanelUserPtr(Panel* pan, const void* uptr);
    int ShowPanel(Panel* pan);
    int TopPanel(Panel* pan);
    void UpdatePanels();

private:
    PanelStack() = default;

    static bool panelsOverlapped(Panel* pan1, Panel* pan2);
    static void freeObscure(Panel* pan);
    void pairwiseOverride(Panel* pan, Panel* pan2);
    void override(Panel* pan, int show);
    bool panelIsLinked(const Panel* pan) const;
    void panelLinkTop(Panel* pan);
    void panelLinkBottom(Panel* pan);
    void panelUnlink(Panel* pan);

    Panel* bottom_ = nullptr;
    Panel* top_ = nullptr;
    Panel stdscr_pseudo_panel_;

    friend class Panel;
};

}}}//qor::ui::qurses

#endif//QOR_PP_H_FRAMEWORK_UI_QURSES_CORE_PANEL
