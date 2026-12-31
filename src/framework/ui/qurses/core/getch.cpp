// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/getch.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 4): pdcurses/getch.c converted into the
 * C++ qor::ui::qurses::Window / qor::ui::qurses::Screen classes.
 *
 * wgetch/mwgetch/wget_wch/mvwget_wch are Window methods; the stdscr wrappers
 * (mvgetch/get_wch/mvget_wch) and the buffer/ungetch/modifier operations
 * (ungetch/flushinp/get_key_modifiers/return_key_modifiers/unget_wch) are
 * Screen methods. The static helpers (_get_box/_highlight/_copy/_paste/
 * _mouse_key, getch.c:97-303) become file-local functions (design §4
 * visibility mapping: "private method or file-local free function").
 *
 * The clipboard _copy/_paste used the "#define TMP wtmp / #define PASTE
 * wpaste" code-sharing dance (getch.c:141-144, 183-184; Plan 2 §3.2; §10
 * gotcha 13). It is replaced by direct wtmp/wpaste usage — one option, not
 * both.
 *
 * The input buffers (in_buffer_/ungot_buffer_) and selection state
 * (sel_start_/sel_end_) are Screen members (step 7c, §6): initscr.cpp
 * allocates and initializes them, and the logic that manipulates them
 * lives here. The C API entry points are extern "C" trampolines
 * (decisions 1 and 2).
 */

#include "src/framework/ui/qurses/core/window.h"
#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/chtype.h"

#include <stdlib.h>

namespace qor { namespace ui { namespace qurses {

/*----------------------------------------------------------------------
 * Input helpers (formerly the getch.c file-static functions)
 *----------------------------------------------------------------------*/

/* formerly _get_box: bounding box of the current selection */

int Window::getBox(int *y_start, int *y_end, int *x_start, int *x_end)
{
    int start, end;

    if (Screen::Get().sel_start_ < Screen::Get().sel_end_)
    {
        start = Screen::Get().sel_start_;
        end = Screen::Get().sel_end_;
    }
    else
    {
        start = Screen::Get().sel_end_;
        end = Screen::Get().sel_start_;
    }

    *y_start = start / Screen::Get().cols_;
    *x_start = start % Screen::Get().cols_;

    *y_end = end / Screen::Get().cols_;
    *x_end = end % Screen::Get().cols_;

    return (end - start) + (*y_end - *y_start);
}

/* formerly _highlight: toggle A_REVERSE over the selection, refresh curscr */

void Window::highlight()
{
    int i, j, y_start, y_end, x_start, x_end;

    if (-1 == Screen::Get().sel_start_)
        return;

    getBox(&y_start, &y_end, &x_start, &x_end);

    for (j = y_start; j <= y_end; j++)
        for (i = (j == y_start ? x_start : 0);
             i < (j == y_end ? x_end : Screen::Get().cols_); i++)
            Screen::Get().curscr_->lines_[j][i] ^= A_REVERSE;

    Screen::Get().CursCr().wrefresh();
}

/* formerly _copy: copy the selection to the clipboard (TMP -> wtmp) */

void Window::copySelection()
{
    wchar_t *wtmp;
    char *tmp;
    long pos;
    int i, j, y_start, y_end, x_start, x_end, len;

    if (-1 == Screen::Get().sel_start_)
        return;

    len = getBox(&y_start, &y_end, &x_start, &x_end);

    if (!len)
        return;

    wtmp = static_cast<wchar_t*>(malloc((len + 1) * sizeof(wchar_t)));
    len *= 4;
    tmp = static_cast<char*>(malloc(len + 1));

    for (j = y_start, pos = 0; j <= y_end; j++)
    {
        for (i = (j == y_start ? x_start : 0);
             i < (j == y_end ? x_end : Screen::Get().cols_); i++)
            wtmp[pos++] = static_cast<wchar_t>(Screen::Get().curscr_->lines_[j][i] & A_CHARTEXT);

        while (y_start != y_end && pos > 0 && wtmp[pos - 1] == 32)
            pos--;

        if (j < y_end)
            wtmp[pos++] = 10;
    }
    wtmp[pos] = 0;

    pos = static_cast<long>(::PDC_wcstombs(tmp, wtmp, static_cast<size_t>(len)));

    Screen::Get().platform().setclipboard(tmp, pos);
    free(tmp);
    free(wtmp);
}

/* formerly _paste: push clipboard text onto the ungetch stack (PASTE -> wpaste) */

int Window::pasteClipboard()
{
    wchar_t *wpaste;
    char *paste;
    long len, newmax;
    int key;

    key = Screen::Get().platform().getclipboard(&paste, &len);
    if (CLIP_SUCCESS != key || !len)
        return -1;

    wpaste = static_cast<wchar_t*>(malloc(len * sizeof(wchar_t)));
    len = static_cast<long>(::PDC_mbstowcs(wpaste, paste, static_cast<size_t>(len)));
    newmax = len + Screen::Get().ungot_index_;
    if (newmax > Screen::Get().ungot_max_)
    {
        Screen::Get().ungot_buffer_.resize(static_cast<size_t>(newmax));
        Screen::Get().ungot_max_ = static_cast<int>(newmax);
    }
    while (len > 1)
        Screen::Get().UngetCh(wpaste[--len]);
    key = wpaste[0];
    free(wpaste);
    Screen::Get().platform().freeclipboard(paste);
    Screen::Get().key_modifiers_ = 0;

    return key;
}

/* formerly _mouse_key: filter mouse events; translate slk clicks to function keys */

int Window::mouseKey()
{
    int i, key = KEY_MOUSE, changes = Screen::Get().mouse_status_.changes;
    unsigned long mbe = Screen::Get().trap_mbe_;

    /* Selection highlighting? */

    if ((!mbe || (Screen::Get().mouse_status_.button[0] & BUTTON_SHIFT)) && changes & 1)
    {
        i = Screen::Get().mouse_status_.y * Screen::Get().cols_ + Screen::Get().mouse_status_.x;
        switch (Screen::Get().mouse_status_.button[0] & BUTTON_ACTION_MASK)
        {
        case BUTTON_PRESSED:
            highlight();
            Screen::Get().sel_start_ = Screen::Get().sel_end_ = i;
            return -1;
        case BUTTON_MOVED:
            highlight();
            Screen::Get().sel_end_ = i;
            highlight();
            return -1;
        case BUTTON_RELEASED:
            copySelection();
            return -1;
        }
    }
    else if ((!mbe || (Screen::Get().mouse_status_.button[1] & BUTTON_SHIFT)) &&
             changes & 2 && (Screen::Get().mouse_status_.button[1] &
             BUTTON_ACTION_MASK) == BUTTON_CLICKED)
    {
        Screen::Get().key_code_ = false;
        return pasteClipboard();
    }

    /* Filter unwanted mouse events */

    for (i = 0; i < 3; i++)
    {
        if (changes & (1 << i))
        {
            int shf = i * 5;
            short button = Screen::Get().mouse_status_.button[i] & BUTTON_ACTION_MASK;

            if (   (!(mbe & (static_cast<unsigned long>(BUTTON1_PRESSED) << shf)) &&
                    (button == BUTTON_PRESSED))

                || (!(mbe & (static_cast<unsigned long>(BUTTON1_CLICKED) << shf)) &&
                    (button == BUTTON_CLICKED))

                || (!(mbe & (static_cast<unsigned long>(BUTTON1_DOUBLE_CLICKED) << shf)) &&
                    (button == BUTTON_DOUBLE_CLICKED))

                || (!(mbe & (static_cast<unsigned long>(BUTTON1_MOVED) << shf)) &&
                    (button == BUTTON_MOVED))

                || (!(mbe & (static_cast<unsigned long>(BUTTON1_RELEASED) << shf)) &&
                    (button == BUTTON_RELEASED))
            )
                Screen::Get().mouse_status_.changes ^= (1 << i);
        }
    }

    if (changes & PDC_MOUSE_MOVED)
    {
        if (!(mbe & static_cast<unsigned long>(BUTTON1_MOVED|BUTTON2_MOVED|BUTTON3_MOVED)))
            Screen::Get().mouse_status_.changes ^= PDC_MOUSE_MOVED;
    }

    if (changes & (PDC_MOUSE_WHEEL_UP|PDC_MOUSE_WHEEL_DOWN))
    {
        if (!(mbe & MOUSE_WHEEL_SCROLL))
            Screen::Get().mouse_status_.changes &=
                ~(PDC_MOUSE_WHEEL_UP|PDC_MOUSE_WHEEL_DOWN);
    }

    if (!changes)
        return -1;

    /* Check for click in slk area */

    i = Screen::Get().MouseInSlk(Screen::Get().mouse_status_.y,
                                 Screen::Get().mouse_status_.x);

    if (i)
    {
        if (Screen::Get().mouse_status_.button[0] & (BUTTON_PRESSED|BUTTON_CLICKED))
            key = KEY_F(i);
        else
            key = -1;
    }

    return key;
}

/*----------------------------------------------------------------------
 * Window-level input
 *----------------------------------------------------------------------*/

int Window::GetCh()
{
    int key, waitcount;


    if (!lines_ || !Screen::Get().alive())
        return ERR;

    waitcount = 0;

    /* set the number of 1/20th second napms() calls */

    if (Screen::Get().delay_tenths_)
        waitcount = 2 * Screen::Get().delay_tenths_;
    else
        if (delay_ms_)
        {
            /* Can't really do millisecond intervals, so delay in
               1/20ths of a second (50ms) */

            waitcount = delay_ms_ / 50;
            if (!waitcount)
                waitcount = 1;
        }

    /* refresh window when GetCh is called if there have been changes
       to it and it is not a pad */

    if (!(flags_ & _PAD) && ((!leaveit_ &&
         (beg_x_ + cur_x_ != Screen::Get().curs_col_ ||
          beg_y_ + cur_y_ != Screen::Get().curs_row_)) || IsWinTouched()))
        refresh();

    /* if ungotten char exists, remove and return it */

    if (Screen::Get().ungot_index_)
        return Screen::Get().ungot_buffer_[--(Screen::Get().ungot_index_)];

    /* if normal and data in buffer */

    if ((!Screen::Get().raw_inp_ && !Screen::Get().cbreak_) && (Screen::Get().in_get_index_ < Screen::Get().in_put_index_))
        return Screen::Get().in_buffer_[Screen::Get().in_get_index_++];

    /* prepare to buffer data */

    Screen::Get().in_put_index_ = 0;
    Screen::Get().in_get_index_ = 0;

    /* to get here, no keys are buffered. go and get one. */

    for (;;)            /* loop for any buffering */
    {
        /* is there a keystroke ready? */

        if (!Screen::Get().platform().check_key())
        {
            /* if not, handle timeout() and halfdelay() */

            if (Screen::Get().delay_tenths_ || delay_ms_)
            {
                if (!waitcount)
                    return ERR;

                waitcount--;
            }
            else
                if (nodelay_)
                    return ERR;

            Screen::Get().Napms(50);  /* sleep for 1/20th second */
            continue;   /* then check again */
        }

        /* if there is, fetch it */

        key = Screen::Get().platform().get_key();

        /* copy or paste? */

        if (Screen::Get().key_modifiers_ & PDC_KEY_MODIFIER_SHIFT)
        {
            if (0x03 == key)
            {
                copySelection();
                continue;
            }
            else if (0x16 == key)
                key = pasteClipboard();
        }

        /* filter mouse events; translate mouse clicks in the slk
           area to function keys */

        if (Screen::Get().key_code_ && key == KEY_MOUSE)
            key = mouseKey();

        /* filter special keys if not in keypad mode */

        if (Screen::Get().key_code_ && !use_keypad_)
            key = -1;

        /* unwanted key? loop back */

        if (key == -1)
            continue;

        highlight();
        Screen::Get().sel_start_ = Screen::Get().sel_end_ = -1;

        /* translate CR */

        if (key == '\r' && Screen::Get().autocr_ && !Screen::Get().raw_inp_)
            key = '\n';

        /* if echo is enabled */

        if (Screen::Get().echo_ && !Screen::Get().key_code_)
        {
            AddCh(static_cast<chtype>(key));
            refresh();
        }

        /* if no buffering */

        if (Screen::Get().raw_inp_ || Screen::Get().cbreak_)
            return key;

        /* if no overflow, put data in buffer */

        if (key == '\b')
        {
            if (Screen::Get().in_put_index_ > Screen::Get().in_get_index_)
                Screen::Get().in_put_index_--;
        }
        else
            if (Screen::Get().in_put_index_ < _INBUFSIZ - 2)
                Screen::Get().in_buffer_[Screen::Get().in_put_index_++] = key;

        /* if we got a line */

        if (key == '\n' || key == '\r')
            return Screen::Get().in_buffer_[Screen::Get().in_get_index_++];
    }
}

int Window::MvGetCh(int y, int x)
{

    if (Move(y, x) == ERR)
        return ERR;

    return GetCh();
}

int Window::GetWCh(wint_t *wch)
{
    int key;


    if (!wch)
        return ERR;

    key = GetCh();

    if (key == ERR)
        return ERR;

    *wch = static_cast<wint_t>(key);

    return Screen::Get().key_code_ ? KEY_CODE_YES : OK;
}

int Window::MvGetWCh(int y, int x, wint_t *wch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return GetWCh(wch);
}

/*----------------------------------------------------------------------
 * Screen-level input (stdscr wrappers + buffer / ungetch / modifiers)
 *----------------------------------------------------------------------*/

int Screen::GetCh()
{

    return StdScr().GetCh();
}

int Screen::MvGetCh(int y, int x)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().GetCh();
}

int Screen::GetWCh(wint_t *wch)
{

    return StdScr().GetWCh(wch);
}

int Screen::MvGetWCh(int y, int x, wint_t *wch)
{

    if (Move(y, x) == ERR)
        return ERR;

    return StdScr().GetWCh(wch);
}

int Screen::UngetCh(int ch)
{

    if (ungot_index_ >= ungot_max_)   /* pushback stack full */
        return ERR;

    ungot_buffer_[ungot_index_++] = ch;

    return OK;
}

int Screen::FlushInp()
{

    if (!started_)
        return ERR;

    platform().flushinp();

    in_get_index_ = 1;       /* set indices to kill buffer */
    in_put_index_ = 0;
    ungot_index_ = 0;       /* clear the ungot_buffer_ array */

    return OK;
}

unsigned long Screen::GetKeyModifiers()
{

    if (!started_)
        return static_cast<unsigned long>(ERR);

    return key_modifiers_;
}

int Screen::ReturnKeyModifiers(bool flag)
{

    if (!started_)
        return ERR;

    return_key_modifiers_ = flag;
    return platform().modifiers_set();
}

int Screen::UngetWCh(wchar_t wch)
{
    return UngetCh(wch);
}

}}}//qor::ui::qurses


