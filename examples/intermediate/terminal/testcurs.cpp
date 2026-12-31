// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// Portions derived from PDCurses testcurs (John Burnell); see the Qurses port plan.

#ifndef _XOPEN_SOURCE_EXTENDED
# define _XOPEN_SOURCE_EXTENDED 1
#endif

#include "src/configuration/configuration.h"

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <locale.h>
#include <wchar.h>
#include <vector>

#include "src/framework/ui/qurses/qurses.h"

#include "testcurs.h"

using namespace qor;
using namespace qor::ui;
using namespace qor::ui::qurses;

namespace termapp {

    static int width, height;

    struct commands
    {
        const char *text;
        void (*function)(Window *);
    };

    void introTest(Window *);
    void scrollTest(Window *);
    void inputTest(Window *);
    void outputTest(Window *);
    void padTest(Window *);
    void acsTest(Window *);
    void attrTest(Window *);
    void resizeTest(Window *);
    void colorTest(Window *);
    void clipboardTest(Window *);
    void wideTest(Window *);

    void display_menu(const std::vector<commands>& menu, int old_option, int new_option);
    void curTest(void);
    void Continue(Window *win);
    void Continue2(void);

    static Window* CreateTestWindow(Screen& screen)
    {
        if (screen.HasColors())
            screen.StartColor();

        width  = 60;
        height = 13;

        return Window::Create(height, width, (screen.Lines() - height) / 2,
                              (screen.Cols() - width) / 2);
    }

    void Continue(Window *win)
    {
        win->MvAddStr(10, 1, " Press any key to continue");
        win->wrefresh();
        Screen::Get().Raw();
        win->GetCh();
    }

    void Continue2(void)
    {
        Screen& screen = Screen::Get();
        screen.Move(screen.Lines() - 1, 1);
        screen.ClrToEol();
        screen.MvAddStr(screen.Lines() - 2, 1, " Press any key to continue");
        screen.Refresh();
        screen.Raw();
        screen.GetCh();
    }

    void curTest(void)
    {
        Screen& screen = Screen::Get();
        do {
            int c = screen.GetCh();
            if (c == KEY_UP)
                screen.Move(screen.StdScr().GetCurY() - 1, screen.StdScr().GetCurX());
            else if (c == KEY_DOWN)
                screen.Move(screen.StdScr().GetCurY() + 1, screen.StdScr().GetCurX());
            else if (c == KEY_LEFT)
                screen.Move(screen.StdScr().GetCurY(), screen.StdScr().GetCurX() - 1);
            else if (c == KEY_RIGHT)
                screen.Move(screen.StdScr().GetCurY(), screen.StdScr().GetCurX() + 1);
            else if (c == 'i')
                screen.CursSet(screen.CursorVisibility() == 1 ? 2 : 1);
            else
                break;
        } while (true);
    }

    void introTest(Window *win)
    {
        Screen& screen = Screen::Get();
        win->Erase();
        win->Move(height / 2 - 5, width / 2);
        win->VLine(ACS_VLINE, 10);
        win->Move(height / 2, width / 2 - 10);
        win->HLine(ACS_HLINE, 20);
        Continue(win);

        screen.Beep();
        win->Erase();

        win->Box(ACS_VLINE, ACS_HLINE);
        win->wrefresh();

        screen.CBreak();
        win->MvAddStr(1, 1,
            "You should have a rectangle in the middle of the screen");
        win->MvAddStr(2, 1, "You should have heard a beep");
        Continue(win);

        screen.Flash();
        win->MvAddStr(3, 1, "You should have seen a flash");
        Continue(win);
    }

    void scrollTest(Window *win)
    {
        Screen& screen = Screen::Get();
        int i, OldY;
        win->Erase();
        win->MvAddStr(height - 2, 1, "The window will now scroll slowly");
        win->Box(ACS_VLINE, ACS_HLINE);
        win->wrefresh();
        win->ScrollOk(true);
        screen.Napms(500);

        for (i = 1; i <= height; i++)
        {
            screen.Napms(150);
            win->Scroll();
            win->wrefresh();
        };

        OldY = win->GetMaxY();
        win->MvAddStr(6, 1, "The top of the window will scroll");
        win->Move(1, 1);
        win->SetScrReg(0, 4);
        win->Box(ACS_VLINE, ACS_HLINE);
        win->wrefresh();

        for (i = 1; i <= 5; i++)
        {
            screen.Napms(500);
            win->Scroll();
            win->wrefresh();
        }

        win->MvAddStr(3, 1, "The bottom of the window will scroll");
        win->Move(8, 1);
        win->SetScrReg(5, --OldY);
        win->Box(ACS_VLINE, ACS_HLINE);
        win->wrefresh();

        for (i = 5; i <= OldY; i++)
        {
            screen.Napms(300);
            win->Scroll(-1);
            win->wrefresh();
        }

        win->SetScrReg(0, OldY);
    }

    void inputTest(Window *win)
    {
        Screen& screen = Screen::Get();
        int w, h, bx, by, sw, sh, i, c, num = 0;
        char buffer[80];
        Window *subWin;
        static const char spinner[5] = "/-\\|";
        int spinner_count = 0;

        win->Clear();

        win->GetMaxY(h, w);
        win->GetBegYx(by, bx);

        sw = w / 3;
        sh = h / 3;

        if ((subWin = Window::CreateSub(win, sh, sw, by + h - sh - 2,
                                        bx + w - sw - 2))
            == nullptr)
            return;

        if (screen.HasColors())
        {
            screen.InitPair(2, COLOR_WHITE, COLOR_RED);
            subWin->Bkgd(COLOR_PAIR(2) | A_BOLD);
        }
        else
            subWin->Bkgd(A_BOLD);

        subWin->Box(ACS_VLINE, ACS_HLINE);
        win->wrefresh();

        screen.NoCBreak();

        win->Clear();
        win->MvAddStr(1, 1,
            "Press keys (or mouse buttons) to show their names");
        win->MvAddStr(2, 1, "Press spacebar to finish");
        win->wrefresh();

        win->Keypad(true);
        screen.Raw();
        screen.NoEcho();

        win->Timeout(200);

        if (screen.platform().has_mouse())
        {
            screen.MouseSet(ALL_MOUSE_EVENTS);
            screen.ReturnKeyModifiers(true);
        }
        screen.CursSet(0);        /* turn cursor off */

        while (1)
        {
            while (1)
            {
                c = win->GetCh();

                if (c == ERR)
                {
                    spinner_count++;
                    if (spinner_count == 4)
                        spinner_count = 0;
                    win->MvAddCh(3, 3, spinner[spinner_count]);
                    win->wrefresh();
                }
                else
                    break;
            }
            win->Move(4, 18);
            win->ClrToEol();
            win->MvAddStr(3, 5, "Key Pressed: ");
            win->ClrToEol();

            if (c >= KEY_MIN)
                win->PrintW("%s", KeyName(c));
            else if (isprint(c))
                win->PrintW("%c", c);
            else
                win->PrintW("%s", Unctrl(c));

            if (c == KEY_MOUSE)
            {
                int button = 0;
                screen.RequestMousePos();

                const MOUSE_STATUS& ms = screen.mouse_status();

                if (ms.changes & 1)
                    button = 1;
                else if (ms.changes & 2)
                    button = 2;
                else if (ms.changes & 4)
                    button = 3;

                if (button && (ms.button[button - 1] &
                    BUTTON_MODIFIER_MASK))
                {
                    win->AddStr(" Modifier(s):");

                    if (ms.button[button - 1] & BUTTON_SHIFT)
                        win->AddStr(" SHIFT");

                    if (ms.button[button - 1] & BUTTON_CONTROL)
                        win->AddStr(" CONTROL");

                    if (ms.button[button - 1] & BUTTON_ALT)
                        win->AddStr(" ALT");
                }

                win->Move(4, 18);
                win->ClrToEol();
                win->PrintW("Button %d: ", button);

                if (ms.changes & PDC_MOUSE_MOVED)
                    win->AddStr("moved: ");
                else if (ms.changes & PDC_MOUSE_WHEEL_UP)
                    win->AddStr("wheel up: ");
                else if (ms.changes & PDC_MOUSE_WHEEL_DOWN)
                    win->AddStr("wheel dn: ");
                else if (ms.changes & PDC_MOUSE_WHEEL_LEFT)
                    win->AddStr("wheel lt: ");
                else if (ms.changes & PDC_MOUSE_WHEEL_RIGHT)
                    win->AddStr("wheel rt: ");
                else if ((ms.button[button - 1] &
                    BUTTON_ACTION_MASK) == BUTTON_PRESSED)
                    win->AddStr("pressed: ");
                else if ((ms.button[button - 1] &
                    BUTTON_ACTION_MASK) == BUTTON_CLICKED)
                    win->AddStr("clicked: ");
                else if ((ms.button[button - 1] &
                    BUTTON_ACTION_MASK) == BUTTON_DOUBLE_CLICKED)
                    win->AddStr("double: ");
                else
                    win->AddStr("released: ");

                win->PrintW("Position: Y: %d X: %d", ms.y, ms.x);
            }
            else if (screen.GetKeyModifiers())
            {
                win->AddStr(" Modifier(s):");
                if (screen.GetKeyModifiers() & PDC_KEY_MODIFIER_SHIFT)
                    win->AddStr(" SHIFT");

                if (screen.GetKeyModifiers() & PDC_KEY_MODIFIER_CONTROL)
                    win->AddStr(" CONTROL");

                if (screen.GetKeyModifiers() & PDC_KEY_MODIFIER_ALT)
                    win->AddStr(" ALT");

                if (screen.GetKeyModifiers() & PDC_KEY_MODIFIER_NUMLOCK)
                    win->AddStr(" NUMLOCK");
            }
            win->wrefresh();

            if (c == ' ')
                break;
        }

        win->Timeout(-1);  /* turn off timeout() */
        screen.CursSet(1);        /* turn cursor back on */

        if (screen.platform().has_mouse())
        {
            screen.MouseSet(0);
            screen.ReturnKeyModifiers(false);
        }
        win->Clear();
        win->MvAddStr(2, 1, "Press some keys for 5 seconds");
        win->MvAddStr(1, 1, "Pressing ^C should do nothing");
        win->wrefresh();

        subWin->Erase();
        subWin->Box(ACS_VLINE, ACS_HLINE);

        for (i = 0; i < 5; i++)
        {
            subWin->MvPrintW(1, 1, "Time = %d", i);
            subWin->wrefresh();
            screen.Napms(1000);
            screen.FlushInp();
        }

        subWin->DelWin();
        win->Erase();
        screen.Flash();
        win->wrefresh();
        screen.Napms(500);
        screen.FlushInp();

        win->MvAddStr(2, 1, "Press a key, followed by ENTER");
        win->Move(9, 10);
        win->wrefresh();
        screen.Echo();

        win->Keypad(true);
        screen.Raw();
        win->GetNStr(buffer, 3);
        screen.FlushInp();

        win->Move(9, 10);
        win->DelCh();
        win->MvAddStr(4, 1, "The character should now have been deleted");
        Continue(win);

        screen.Refresh();
        win->Clear();
        screen.Echo();
        buffer[0] = '\0';
        win->MvAddStr(3, 2, "The window should have moved");
        win->MvAddStr(4, 2,
                  "This text should have appeared without you pressing a key");
        win->MvAddStr(6, 2, "Enter a number then a string seperated by space");
        win->MvWin(2, 1);
        win->wrefresh();
        win->MvScanW(7, 6, "%d %s", &num, buffer);
        win->MvPrintW(8, 6, "String: %s Number: %d", buffer, num);
        Continue(win);

        screen.Refresh();
        win->Clear();
        screen.Echo();
        win->MvAddStr(3, 2, "Enter a 5 character string: ");
        win->GetNStr(buffer, 5);
        win->MvPrintW(4, 2, "String: %s", buffer);
        Continue(win);
    }

    void outputTest(Window *win)
    {
        Screen& screen = Screen::Get();
        Window *win1;
        char Buffer[80];
        chtype ch;
        int by, bx;

        screen.platform().set_blink(true);
        screen.NL();
        win->Clear();
        win->MvAddStr(1, 1, "You should now have a screen in the upper "
                             " left corner, and this text should have wrapped");
        win->AddStr("\nThis text should be down\n");
        win->AddStr("and broken into two here ^");
        Continue(win);

        win->Clear();
        win->AttrOn(A_BOLD);
        win->MvAddStr(1, 1, "A new window will appear with this text in it");
        win->MvAddStr(8, 1, "Press any key to continue");
        win->wrefresh();
        win->GetCh();

        win->GetBegYx(by, bx);

        if (screen.Lines() < 24 || screen.Cols() < 75)
        {
            win->MvAddStr(5, 1, "Some tests have been skipped as they require a");
            win->MvAddStr(6, 1, "display of at least 24 LINES by 75 COLUMNS");
            Continue(win);
        }
        else
        {
            win1 = Window::Create(10, 50, 14, 25);

            if (win1 == nullptr)
            {
                screen.EndWin();
                return;
            }

            if (screen.HasColors())
            {
                screen.InitPair(3, COLOR_BLUE, COLOR_WHITE);
                win1->Bkgd(COLOR_PAIR(3));
            }
            else
                win1->Bkgd(A_NORMAL);

            win1->Clear();
            win1->MvAddStr(5, 1, "This text should appear; using overlay option");
            Window::CopyWin(win, win1, 0, 0, 0, 0, 9, 49, 1);
            win1->Box(ACS_VLINE, ACS_HLINE);
            win1->Move(8, 26);
            win1->wrefresh();
            win1->GetCh();

            win1->Clear();

            win1->AttrOn(A_BLINK);
            win1->MvAddStr(4, 1,
                      "This blinking text should appear in only the second window");
            win1->AttrOff(A_BLINK);

            win1->MvWin(by, bx);
            Window::Overlay(win, win1);
            win1->MvWin(14, 25);
            win1->Move(8, 26);
            win1->wrefresh();
            win1->GetCh();

            win1->DelWin();
        }

        screen.Clear();
        win->Clear();
        win->wrefresh();
        win->MvAddStr(6, 2, "This line shouldn't appear");
        win->MvAddStr(4, 2, "Only half of the next line is visible");
        win->MvAddStr(5, 2, "Only half of the next line is visible");
        win->Move(6, 1);
        win->ClrToBot();
        win->Move(5, 20);
        win->ClrToEol();
        win->MvAddStr(8, 2, "This line also shouldn't appear");
        win->Move(8, 1);
        win->InsDelLn(-1);
        Continue(win);

        win->Move(5, 9);
        ch = win->Inch();

        win->Clear();
        win->Move(6, 2);
        win->AddStr("The next char should be l:  ");
        win->InsCh(ch);
        Continue(win);

        win->MvInsStr(6, 2, "A1B2C3D4E5");
        Continue(win);

        win->Move(5, 1);
        win->InsDelLn(1);
        win->MvAddStr(5, 2, "The lines below should have moved down");
        Continue(win);

        win->Clear();
        win->Move(2, 2);
        win->PrintW("This is a formatted string in a window: %d %s\n",
                42, "is it");
        win->MvAddStr(10, 1, "Enter a string: ");
        win->wrefresh();
        screen.Echo();
        win->ScanW("%s", Buffer);

        screen.PrintW("This is a formatted string in stdscr: %d %s\n", 42, "is it");
        screen.MvAddStr(10, 1, "Enter a string: ");
        screen.ScanW("%s", Buffer);

        win->Clear();
        screen.CursSet(2);
        win->MvAddStr(1, 1, "The cursor should be in high-visibility mode");
        Continue(win);

        win->Clear();
        screen.CursSet(0);
        win->MvAddStr(1, 1, "The cursor should have disappeared");
        Continue(win);

        win->Clear();
        screen.CursSet(1);
        win->MvAddStr(1, 1, "The cursor should be normal");
        Continue(win);

        if (screen.HasColors())
        {
            win->Clear();
            win->MvAddStr(1, 1, "Colors should change after you press a key");
            Continue(win);

            screen.InitPair(1, COLOR_RED, COLOR_WHITE);
            win->wrefresh();
        }
        win->Erase();
        win->MvAddStr(1, 1, "Information About Your Terminal");
        win->MvAddStr(3, 1, termname());
        win->MvAddStr(4, 1, longname());

        if (termattrs() & A_BLINK)
            win->MvAddStr(5, 1, "This terminal claims to support blinking.");
        else
            win->MvAddStr(5, 1, "This terminal does NOT support blinking.");

        win->MvAddNStr(7, 5, "Have a nice day!ok", 16);
        win->wrefresh();

        win->MvInNStr(7, 5, Buffer, 18);
        screen.MvAddStr(screen.Lines() - 2, 10, Buffer);
        screen.Refresh();
        Continue(win);
        screen.platform().set_blink(false);
    }

    void resizeTest(Window *dummy)
    {
        Screen& screen = Screen::Get();
        Window *win1;
        int nwidth = 135, nheight = 52;
        int owidth = screen.Cols(), oheight = screen.Lines();

        screen.Savetty();

        screen.ResizeTerm(nheight, nwidth);

        screen.Clear();
        screen.Refresh();

        win1 = Window::Create(10, 50, 14, 25);

        if (win1 == nullptr)
        {
            screen.EndWin();
            return;
        }

        if (screen.HasColors())
        {
            screen.InitPair(3, COLOR_BLUE, COLOR_WHITE);
            win1->AttrSet(COLOR_PAIR(3));
        }

        win1->Clear();
        win1->MvAddStr(0, 0, "The screen may now be resized");
        win1->MvPrintW(1, 4, "Given size: %d by %d", nwidth, nheight);
        win1->MvPrintW(2, 4, "Actual size: %d by %d", screen.Cols(), screen.Lines());
        Continue(win1);

        win1->Clear();
        screen.Resetty();

        win1->MvAddStr(0, 0, "The screen should now be reset");
        win1->MvPrintW(1, 6, "Old size: %d by %d", owidth, oheight);
        win1->MvPrintW(2, 6, "Size now: %d by %d", screen.Cols(), screen.Lines());
        Continue(win1);

        win1->DelWin();

        screen.Clear();
        screen.Refresh();
    }

    void padTest(Window *dummy)
    {
        Screen& screen = Screen::Get();
        Window *pad, *spad;

        pad = Window::createPad(50, 100);
        pad->AttrOn(A_REVERSE);
        pad->MvAddStr(5, 2, "This is a new pad");
        pad->AttrSet(0);
        pad->MvAddStr(8, 0,
            "The end of this line should be truncated here:except  now");
        pad->MvAddStr(11, 1, "This line should not appear.It will now");
        pad->Move(10, 1);
        pad->ClrToEol();
        pad->MvAddStr(10, 1, " Press any key to continue");
        pad->Prefresh(0, 0, 0, 0, 10, 45);
        pad->Keypad(true);
        screen.Raw();
        pad->GetCh();

        spad = Window::createSubPad(pad, 12, 25, 7, 52);
        spad->MvAddStr(2, 2, "This is a new subpad");
        spad->Box(0, 0);
        pad->Prefresh(0, 0, 0, 0, 15, 75);
        pad->Keypad(true);
        screen.Raw();
        pad->GetCh();

        pad->MvAddStr(35, 2, "This is displayed at line 35 in the pad");
        pad->MvAddStr(40, 1, " Press any key to continue");
        pad->Prefresh(30, 0, 0, 0, 10, 45);
        pad->Keypad(true);
        screen.Raw();
        pad->GetCh();

        pad->DelWin();
    }

    void clipboardTest(Window *win)
    {
        Screen& screen = Screen::Get();
        static const char *text =
            "This string placed in clipboard by the Qurses test program, testcurs.";
        char *ptr = nullptr;
        long i, length = 0;

        screen.MvAddStr(1, 1,
                 "This test will display the contents of the system clipboard");

        Continue2();

        screen.StdScr().ScrollOk(true);
        i = screen.platform().getclipboard(&ptr, &length);

        switch(i)
        {
        case CLIP_ACCESS_ERROR:
            screen.MvAddStr(3, 1, "There was an error accessing the clipboard");
            screen.Refresh();
            break;

        case CLIP_MEMORY_ERROR:
            screen.MvAddStr(3, 1,
                "Unable to allocate memory for clipboard contents");
            break;

        case CLIP_EMPTY:
            screen.MvAddStr(3, 1, "There was no text in the clipboard");
            break;

        default:
            screen.StdScr().SetScrReg(0, screen.Lines() - 1);
            screen.Clear();
            screen.MvAddStr(1, 1, "Clipboard contents...");
            screen.MvPrintW(2, 1, "%s\n", ptr);
        }

        Continue2();

        screen.Clear();
        screen.MvAddStr(1, 1,
            "This test will place the following string in the system clipboard:");
        screen.MvAddStr(2, 1, text);

        i = screen.platform().setclipboard(text, strlen(text));

        switch(i)
        {
        case CLIP_ACCESS_ERROR:
            screen.MvAddStr(3, 1, "There was an error accessing the clipboard");
            break;

        case CLIP_MEMORY_ERROR:
            screen.MvAddStr(3, 1,
                "Unable to allocate memory for clipboard contents");
            break;

        default:
            screen.MvAddStr(3, 1, "The string was placed in the clipboard successfully");
        }

        Continue2();

        screen.Clear();
        screen.MvAddStr(1, 1,
            "The clipboard will now be cleared");

        i = screen.platform().clearclipboard();
        switch(i)
        {
        case CLIP_ACCESS_ERROR:
            screen.MvAddStr(3, 1, "There was an error accessing the clipboard");
            screen.Refresh();
            break;

        default:
            screen.MvAddStr(3, 1, "The clipboard was cleared successfully");
        }

        Continue2();
    }

    void acsTest(Window *win)
    {
        Screen& screen = Screen::Get();
        const int ACSNUM = 32;
        static const char *acs_names[] =
        {
            "ACS_ULCORNER", "ACS_URCORNER", "ACS_LLCORNER", "ACS_LRCORNER",
            "ACS_LTEE", "ACS_RTEE", "ACS_TTEE", "ACS_BTEE", "ACS_HLINE",
            "ACS_VLINE", "ACS_PLUS",

            "ACS_S1", "ACS_S9", "ACS_DIAMOND", "ACS_CKBOARD", "ACS_DEGREE",
            "ACS_PLMINUS", "ACS_BULLET",

            "ACS_LARROW", "ACS_RARROW", "ACS_UARROW", "ACS_DARROW",
            "ACS_BOARD", "ACS_LANTERN", "ACS_BLOCK",

            "ACS_S3", "ACS_S7", "ACS_LEQUAL", "ACS_GEQUAL",
            "ACS_PI", "ACS_NEQUAL", "ACS_STERLING"
        };

        chtype acs_values[ACSNUM];

        const chtype *wacs_values[] =
        {
            &screen.AcsMap()['l'], &screen.AcsMap()['k'], &screen.AcsMap()['m'],
            &screen.AcsMap()['j'], &screen.AcsMap()['t'], &screen.AcsMap()['u'],
            &screen.AcsMap()['w'], &screen.AcsMap()['v'], &screen.AcsMap()['q'],
            &screen.AcsMap()['x'], &screen.AcsMap()['n'],

            &screen.AcsMap()['o'], &screen.AcsMap()['s'], &screen.AcsMap()['`'],
            &screen.AcsMap()['a'], &screen.AcsMap()['f'], &screen.AcsMap()['g'],
            &screen.AcsMap()['~'],

            &screen.AcsMap()[','], &screen.AcsMap()['+'], &screen.AcsMap()['-'],
            &screen.AcsMap()['.'], &screen.AcsMap()['h'], &screen.AcsMap()['i'],
            &screen.AcsMap()['0'],

            &screen.AcsMap()['p'], &screen.AcsMap()['r'], &screen.AcsMap()['y'],
            &screen.AcsMap()['z'], &screen.AcsMap()['{'], &screen.AcsMap()['|'],
            &screen.AcsMap()['}']
        };

        static const wchar_t russian[] = {0x0420, 0x0443, 0x0441, 0x0441,
            0x043a, 0x0438, 0x0439, L' ', 0x044f, 0x0437, 0x044b, 0x043a, 0};

        static const wchar_t greek[] = {0x0395, 0x03bb, 0x03bb, 0x03b7,
            0x03bd, 0x03b9, 0x03ba, 0x03ac, 0};

        static const wchar_t georgian[] = {0x10e5, 0x10d0, 0x10e0, 0x10d7,
            0x10e3, 0x10da, 0x10d8, L' ', 0x10d4, 0x10dc, 0x10d0, 0};

        int i, tmarg = (screen.Lines() - 22) / 2;

        screen.AttrSet(A_BOLD);
        screen.MvAddStr(tmarg, (screen.Cols() - 23) / 2, "Alternate Character Set");
        screen.AttrSet(A_NORMAL);

        tmarg += 3;

#define A(b,c) acs_values[b] = ACS_##c

        A(0,ULCORNER); A(1,URCORNER); A(2,LLCORNER); A(3,LRCORNER);
        A(4,LTEE);     A(5,RTEE);     A(6,TTEE);     A(7,BTEE);
        A(8,HLINE);    A(9,VLINE);    A(10,PLUS);    A(11,S1);
        A(12,S9);      A(13,DIAMOND); A(14,CKBOARD); A(15,DEGREE);

        A(16,PLMINUS); A(17,BULLET);  A(18,LARROW);  A(19,RARROW);
        A(20,UARROW);  A(21,DARROW);  A(22,BOARD);   A(23,LANTERN);
        A(24,BLOCK);
        A(25,S3);      A(26,S7);      A(27,LEQUAL);  A(28,GEQUAL);
        A(29,PI);      A(30,NEQUAL);  A(31,STERLING);

#undef A

        for (i = 0; i < ACSNUM; i++)
        {
            screen.Move((i % 8) * 2 + tmarg, (i / 8) * (screen.Cols() / 4) + (screen.Cols() / 8 - 7));
            screen.AddCh(acs_values[i]);
            screen.PrintW(" %s", acs_names[i]);
        }

        screen.MvAddStr(tmarg + 18, 3, "Press any key to continue");
        curTest();

        screen.Clear();

        screen.AttrSet(A_BOLD);
        screen.MvAddStr(tmarg - 3, (screen.Cols() - 28) / 2, "Wide Alternate Character Set");
        screen.AttrSet(A_NORMAL);

        for (i = 0; i < ACSNUM; i++)
        {
            screen.Move((i % 8) * 2 + tmarg, (i / 8) * (screen.Cols() / 4) + (screen.Cols() / 8 - 7));
            screen.AddWCh(wacs_values[i]);
            screen.PrintW(" W%s", acs_names[i]);
        }

        /* Spanish, Russian, Greek, Georgian */

        screen.MvAddWStr(tmarg + 16, screen.Cols() / 8 - 5, L"Espa\xf1ol");
        screen.MvAddWStr(tmarg + 16, 3 * (screen.Cols() / 8) - 5, russian);
        screen.MvAddWStr(tmarg + 16, 5 * (screen.Cols() / 8) - 5, greek);
        screen.MvAddWStr(tmarg + 16, 7 * (screen.Cols() / 8) - 5, georgian);

        screen.MvAddStr(tmarg + 18, 3, "Press any key to continue");
        curTest();
    }

    void attrTest(Window *win)
    {
        Screen& screen = Screen::Get();
        int tmarg = (screen.Lines() - 16) / 2;
        int col1 = (screen.Cols() - 36) / 2, col2 = col1 + 20;

        screen.AttrSet(A_BOLD);
        screen.MvAddStr(tmarg, (screen.Cols() - 20) / 2, "Character Attributes");
        screen.AttrSet(A_NORMAL);

        screen.Refresh();

        screen.platform().set_blink(true);
        screen.platform().set_bold(true);

        screen.AttrSet(A_ITALIC);
        screen.MvAddStr(tmarg + 3, col1, "A_ITALIC");
        screen.AttrSet(A_NORMAL);

        screen.AttrSet(A_BOLD);
        screen.MvAddStr(tmarg + 5, col1, "A_BOLD");
        screen.AttrSet(A_NORMAL);

        screen.AttrSet(A_BLINK);
        screen.MvAddStr(tmarg + 7, col1, "A_BLINK");
        screen.AttrSet(A_NORMAL);

        screen.AttrSet(A_REVERSE);
        screen.MvAddStr(tmarg + 9, col1, "A_REVERSE");
        screen.AttrSet(A_NORMAL);

        screen.AttrSet(A_STANDOUT);
        screen.MvAddStr(tmarg + 11, col1, "A_STANDOUT");
        screen.AttrSet(A_NORMAL);

        screen.AttrSet(A_UNDERLINE);
        screen.MvAddStr(tmarg + 13, col1, "A_UNDERLINE");
        screen.AttrSet(A_NORMAL);

        screen.AttrSet(A_ITALIC|A_UNDERLINE);
        screen.MvAddStr(tmarg + 3, col2, "Underlined Italic");
        screen.AttrSet(A_NORMAL);

        screen.AttrSet(A_BOLD|A_UNDERLINE);
        screen.MvAddStr(tmarg + 5, col2, "Underlined Bold");
        screen.AttrSet(A_NORMAL);

        screen.AttrSet(A_BLINK|A_UNDERLINE);
        screen.MvAddStr(tmarg + 7, col2, "Underlined Blink");
        screen.AttrSet(A_NORMAL);

        screen.AttrSet(A_LEFT);
        screen.MvAddStr(tmarg + 9, col2, "A_LEFT");
        screen.AttrSet(A_NORMAL);

        screen.AttrSet(A_RIGHT);
        screen.MvAddStr(tmarg + 11, col2, "A_RIGHT");
        screen.AttrSet(A_NORMAL);

        screen.AttrSet(A_BLINK|A_REVERSE);
        screen.MvAddStr(tmarg + 13, col2, "Reverse Blink");
        screen.AttrSet(A_NORMAL);

        screen.MvAddStr(tmarg + 16, 3, "Press any key to continue");
        curTest();

        screen.platform().set_bold(false);
        screen.platform().set_blink(false);
    }

    static void remap(int tmarg, const short *colors)
    {
        Screen& screen = Screen::Get();
        struct
        {
            short red, green, blue;
        } orgcolors[16];
        int i, maxcol = (screen.Colors() >= 16) ? 16 : 8;

        for (i = 0; i < maxcol; i++)
            screen.ColorContent(i, &(orgcolors[i].red),
                             &(orgcolors[i].green),
                             &(orgcolors[i].blue));

        screen.AttrSet(A_BOLD);
        screen.MvAddStr(tmarg, (screen.Cols() - 22) / 2, " init_color() Example ");
        screen.AttrSet(A_NORMAL);

        screen.Refresh();

        for (i = 0; i < 8; i++)
        {
            screen.InitColor(colors[i], i * 125, 0, i * 125);

            if (screen.Colors() >= 16)
                screen.InitColor(colors[i] + 8, 0, i * 125, 0);
        }

        screen.MvAddStr(tmarg + 19, 3, "Press any key to continue");
        curTest();

        for (i = 0; i < maxcol; i++)
            screen.InitColor(i, orgcolors[i].red,
                          orgcolors[i].green,
                          orgcolors[i].blue);
    }

    static void extended(int tmarg)
    {
        Screen& screen = Screen::Get();
        int i, x, y, z, lmarg = (screen.Cols() - 77) / 2;

        screen.Erase();

        screen.CursSet(0);

        screen.AttrSet(A_BOLD);
        screen.MvAddStr(tmarg, (screen.Cols() - 15) / 2, "Extended Colors");
        screen.AttrSet(A_NORMAL);

        screen.MvAddStr(tmarg + 3, lmarg, "6x6x6 Color Cube (16-231):");

        for (i = 16; i < 256; i++)
            screen.InitPair(i, COLOR_BLACK, i);

        for (i = 16, x = 0; x < 6; x++)
            for (z = 0; z < 6; z++)
                for (y = 0; y < 6; y++)
                {
                    chtype ch = ' ' | COLOR_PAIR(i++);

                    screen.MvAddCh(tmarg + 5 + y, z * 13 + x * 2 + lmarg, ch);
                    screen.AddCh(ch);
                }

        screen.MvAddStr(tmarg + 13, lmarg, "Greyscale (232-255):");

        for (x = 0; x < 24; x++)
        {
            chtype ch = ' ' | COLOR_PAIR(232 + x);

            screen.MvAddCh(tmarg + 15, x * 2 + lmarg, ch);
            screen.AddCh(ch);
        }

        screen.Refresh();
        screen.CursSet(1);

        screen.MvAddStr(tmarg + 19, 3, "Press any key to continue");
        curTest();
    }

    static void gradient(int tmarg)
    {
        Screen& screen = Screen::Get();
        int i;
        short cnum = 256, pnum = 16;

        screen.Erase();
        screen.Refresh();

        screen.CursSet(0);

        screen.AttrSet(A_BOLD);
        screen.MvAddStr(tmarg, (screen.Cols() - 17) / 2, "Colors Beyond 256");
        screen.AttrSet(A_NORMAL);

        for (i = 0; i < 3; i++)
        {
            int j;
            const char *output_text[3] = {
                "Red on green to white on black | "
                "   (gradients work just as well with",
                "Blue on yellow to black on red | "
                "palettes, if you have enough colors)",
                "White on red to green on blue,  underlined (if available)" };
            const int len = (int)strlen(output_text[i]);

            screen.Move(tmarg + 3 + i, (screen.Cols() - 69) / 2);
            for (j = 0; j < len; j++)
            {
                const int oval = j * 1000 / len;
                const int reverse = 1000 - oval;

                if (!i)
                {
                    screen.InitColor(cnum, 1000, oval, oval);
                    screen.InitColor(cnum + 1, 0, reverse, 0);
                }
                else if (i == 1)
                {
                    screen.InitColor(cnum, 0, 0, reverse);
                    screen.InitColor(cnum + 1, 1000, reverse, 0);
                }
                else
                {
                    screen.InitColor(cnum, reverse, 1000, reverse);
                    screen.InitColor(cnum + 1, reverse, 0, oval);
                }
                screen.InitPair(pnum, cnum, cnum + 1);
                screen.AttrSet(COLOR_PAIR(pnum));
                if (i == 2)
                    screen.AttrOn(A_UNDERLINE);
                screen.AddCh(output_text[i][j]);

                cnum += 2;
                pnum++;
            }
        }

        screen.Refresh();
        screen.CursSet(1);

        screen.AttrSet(A_NORMAL);
        screen.MvAddStr(tmarg + 19, 3, "Press any key to continue");
        curTest();
    }

    void colorTest(Window *win)
    {
        Screen& screen = Screen::Get();
        static const short colors[] =
        {
            COLOR_BLACK, COLOR_RED, COLOR_GREEN, COLOR_BLUE,
            COLOR_CYAN, COLOR_MAGENTA, COLOR_YELLOW, COLOR_WHITE
        };

        static const char *colornames[] =
        {
            "COLOR_BLACK", "COLOR_RED", "COLOR_GREEN", "COLOR_BLUE",
            "COLOR_CYAN", "COLOR_MAGENTA", "COLOR_YELLOW", "COLOR_WHITE"
        };

        bool widecol = (screen.Colors() >= 16);
        chtype fill = widecol ? ' ' : '@';

        int i, j, tmarg, col1, col2, col3;

        if (!screen.HasColors())
            return;

        tmarg = (screen.Lines() - 19) / 2;
        col1 = (screen.Cols() - 60) / 2;
        col2 = col1 + 20;
        col3 = col2 + 20;

        screen.AttrSet(A_BOLD);
        screen.MvAddStr(tmarg, (screen.Cols() - 22) / 2, "Color Attribute Macros");
        screen.AttrSet(A_NORMAL);

        if (widecol)
        {
            screen.MvAddStr(tmarg + 3, col2 + 3, "Colors 0-7");
            screen.MvAddStr(tmarg + 3, col3 + 2, "Colors 8-15");
        }
        else
        {
            screen.MvAddStr(tmarg + 3, col2 + 4, "A_NORMAL");
            screen.MvAddStr(tmarg + 3, col3 + 5, "A_BOLD");
        }

        for (i = 0; i < 8; i++)
        {
            if (widecol)
            {
                screen.InitPair(i + 4, COLOR_BLACK, colors[i]);
                screen.InitPair(i + 12, COLOR_BLACK, colors[i] + 8);
            }
            else
                screen.InitPair(i + 4, colors[i], COLOR_BLACK);

            screen.MvAddStr(tmarg + i + 5, col1, colornames[i]);

            for (j = 0; j < 16; j++)
            {
                screen.MvAddCh(tmarg + i + 5, col2 + j, fill | COLOR_PAIR(i + 4));
                screen.MvAddCh(tmarg + i + 5, col3 + j, fill | (widecol ?
                        COLOR_PAIR(i + 12) : (COLOR_PAIR(i + 4) | A_BOLD) ));
            }
        }

        screen.MvPrintW(tmarg + 15, col1, "COLORS = %d", screen.Colors());
        screen.MvPrintW(tmarg + 16, col1, "COLOR_PAIRS = %d", screen.ColorPairs());

        screen.MvAddStr(tmarg + 19, 3, "Press any key to continue");
        curTest();

        if (screen.CanChangeColor())
            remap(tmarg, colors);

        if (screen.Colors() >= 256)
            extended(tmarg);

        if (screen.CanChangeColor() && screen.Colors() >= 768)
            gradient(tmarg);
    }

    void wideTest(Window *win)
    {
        Screen& screen = Screen::Get();
        wchar_t tmp[513];
        size_t i;

        screen.AttrSet(A_BOLD);
        screen.MvAddStr(1, (screen.Cols() - 25) / 2, "Wide Character Input Test");
        screen.AttrSet(A_NORMAL);

        screen.MvAddStr(4, 1, "Enter a string: ");

        screen.Echo();

        screen.GetWStr((wint_t *)tmp);
        screen.AddStr("\n\n String:\n\n ");
        screen.AddWStr(tmp);
        screen.AddStr("\n\n\n Hex:\n\n ");

        for (i = 0; i < wcslen(tmp); i++)
        {
            screen.PrintW("%04x ", tmp[i]);
            screen.AddNWStr(tmp + i, 1);
            screen.AddStr("  ");
        }

        screen.NoEcho();

        Continue2();
    }

    static std::vector<commands> BuildMenu(Qurses& feature)
    {
        std::vector<commands> menu;

        menu.push_back({"Intro Test", introTest});
        menu.push_back({"Pad Test", padTest});

        if (feature.HasResize())
            menu.push_back({"Resize Test", resizeTest});

        menu.push_back({"Scroll Test", scrollTest});
        menu.push_back({"Input Test", inputTest});
        menu.push_back({"Output Test", outputTest});
        menu.push_back({"ACS Test", acsTest});
        menu.push_back({"Attrib Test", attrTest});

        if (feature.HasColor())
            menu.push_back({"Color Test", colorTest});

        if (feature.HasClipboard())
            menu.push_back({"Clipboard Test", clipboardTest});

        if (feature.HasWide())
            menu.push_back({"Wide Input", wideTest});

        return menu;
    }

    void display_menu(const std::vector<commands>& menu, int old_option, int new_option)
    {
        Screen& screen = Screen::Get();
        const int numOptions = static_cast<int>(menu.size());
        int lmarg = (screen.Cols() - 14) / 2,
            tmarg = (screen.Lines() - (numOptions + 2)) / 2;

        if (old_option == -1)
        {
            screen.AttrSet(A_BOLD);
            screen.MvAddStr(tmarg - 3, lmarg - 5, "Qurses Test Program");
            screen.AttrSet(A_NORMAL);

            for (int i = 0; i < numOptions; i++)
                screen.MvAddStr(tmarg + i, lmarg, menu[i].text);
        }
        else
            screen.MvAddStr(tmarg + old_option, lmarg, menu[old_option].text);

        screen.AttrSet(A_REVERSE);
        screen.MvAddStr(tmarg + new_option, lmarg, menu[new_option].text);
        screen.AttrSet(A_NORMAL);

        screen.MvAddStr(tmarg + numOptions + 2, lmarg - 23,
                 "Use Up and Down Arrows to select - Enter to run - Q to quit");
        screen.Refresh();
    }

    void RunTestCurs(Qurses& feature)
    {
        setlocale(LC_ALL, "");

        Screen& screen = Screen::Get();

        Window* win = CreateTestWindow(screen);

        if (win == nullptr)
            return;

        if (screen.HasColors())
        {
            screen.InitPair(1, COLOR_WHITE, COLOR_BLUE);
            win->Bkgd(COLOR_PAIR(1));
        }
        else
            win->Bkgd(A_REVERSE);

        std::vector<commands> menu = BuildMenu(feature);
        const int numOptions = static_cast<int>(menu.size());
        int old_option = -1, new_option = 0;
        bool quit = false;

        screen.Erase();
        display_menu(menu, old_option, new_option);

        while (1)
        {
            screen.NoEcho();
            screen.StdScr().Keypad(true);
            screen.Raw();

            int key = screen.GetCh();

            switch(key)
            {
            case 10:
            case 13:
            case KEY_ENTER:
                old_option = -1;
                screen.Erase();
                screen.Refresh();
                (*menu[new_option].function)(win);
                screen.Erase();
                display_menu(menu, old_option, new_option);
                break;

            case KEY_PPAGE:
            case KEY_HOME:
                old_option = new_option;
                new_option = 0;
                display_menu(menu, old_option, new_option);
                break;

            case KEY_NPAGE:
            case KEY_END:
                old_option = new_option;
                new_option = numOptions - 1;
                display_menu(menu, old_option, new_option);
                break;

            case KEY_UP:
                old_option = new_option;
                new_option = (new_option == 0) ?
                    new_option : new_option - 1;
                display_menu(menu, old_option, new_option);
                break;

            case KEY_DOWN:
                old_option = new_option;
                new_option = (new_option == numOptions - 1) ?
                    new_option : new_option + 1;
                display_menu(menu, old_option, new_option);
                break;

            case KEY_RESIZE:
                screen.ResizeTerm(0, 0);
                old_option = -1;
                screen.Erase();
                display_menu(menu, old_option, new_option);
                break;

            case 'Q':
            case 'q':
                quit = true;
            }

            if (quit)
                break;
        }

        win->DelWin();
    }

}//termapp