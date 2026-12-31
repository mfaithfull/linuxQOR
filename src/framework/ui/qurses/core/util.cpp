// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/core/util.md

#include "src/configuration/configuration.h"

/* Phase 4 (docs/CPP_PLAN4.md step 3): pdcurses/util.c converted into
 * qurses free functions.
 *
 * The stateless helpers (Unctrl/filter/UseEnv/GetCChar/SetCChar/WUnctrl
 * and the PDC_mbtowc/PDC_mbstowcs/PDC_wcstombs UTF-8 helpers, kept per
 * decision 8) become namespace qurses free functions; DelayOutput routes
 * through Screen::Napms. The C API entry points are extern "C"
 * trampolines (decisions 1 and 2).
 */

#include "src/framework/ui/qurses/core/screen.h"
#include "src/framework/ui/qurses/chtype.h"

#include <stdlib.h>
#include <string.h>

namespace qor { namespace ui { namespace qurses {

char* Unctrl(chtype c)
{
    static char strbuf[3] = {0, 0, 0};

    chtype ic;


    ic = c & A_CHARTEXT;

    if (ic >= 0x20 && ic != 0x7f)       /* normal characters */
    {
        strbuf[0] = static_cast<char>(ic);
        strbuf[1] = '\0';
        return strbuf;
    }

    strbuf[0] = '^';            /* '^' prefix */

    if (ic == 0x7f)             /* 0x7f == DEL */
        strbuf[1] = '?';
    else                    /* other control */
        strbuf[1] = static_cast<char>(ic + '@');

    return strbuf;
}

void filter()
{
}

void UseEnv(bool x)
{
    (void) x;

}

int DelayOutput(int ms)
{

    return Screen::Get().Napms(ms);
}

int GetCChar(const cchar_t *wcval, wchar_t *wch, attr_t *attrs,
             short *color_pair, void *opts)
{
    (void) opts;

    if (!wcval)
        return ERR;

    if (wch)
    {
        if (!attrs || !color_pair)
            return ERR;

        *wch = static_cast<wchar_t>(*wcval & A_CHARTEXT);
        *attrs = *wcval & (A_ATTRIBUTES & ~A_COLOR);
        *color_pair = static_cast<short>(PAIR_NUMBER(*wcval & A_COLOR));

        if (*wch)
            *++wch = L'\0';

        return OK;
    }
    else
        return ((*wcval & A_CHARTEXT) != L'\0');
}

int SetCChar(cchar_t *wcval, const wchar_t *wch, const attr_t attrs,
             short color_pair, const void *opts)
{
    (void) opts;

    if (!wcval || !wch)
        return ERR;

    *wcval = static_cast<cchar_t>(*wch) | attrs | COLOR_PAIR(color_pair);

    return OK;
}

wchar_t* WUnctrl(cchar_t *wc)
{
    static wchar_t strbuf[3] = {0, 0, 0};

    cchar_t ic;


    if (!wc)
        return nullptr;

    ic = *wc & A_CHARTEXT;

    if (ic >= 0x20 && ic != 0x7f)       /* normal characters */
    {
        strbuf[0] = static_cast<wchar_t>(ic);
        strbuf[1] = L'\0';
        return strbuf;
    }

    strbuf[0] = '^';            /* '^' prefix */

    if (ic == 0x7f)             /* 0x7f == DEL */
        strbuf[1] = L'?';
    else                    /* other control */
        strbuf[1] = static_cast<wchar_t>(ic + '@');

    return strbuf;
}

/* PDC's own UTF-8 decoder (Plan 2 decision 5) — not the libc versions. */

int mbtowc(wchar_t *pwc, const char *s, size_t n)
{
    wchar_t key;
    int i = -1;
    const unsigned char *string;

    if (!s || (n < 1))
        return -1;

    if (!*s)
        return 0;

    string = reinterpret_cast<const unsigned char *>(s);

    key = string[0];

    /* Simplistic UTF-8 decoder -- only does the BMP, minimal validation */

    if (key & 0x80)
    {
        if ((key & 0xe0) == 0xc0)
        {
            if (1 < n)
            {
                key = static_cast<wchar_t>(((key & 0x1f) << 6) |
                                           (string[1] & 0x3f));
                i = 2;
            }
        }
        else if ((key & 0xe0) == 0xe0)
        {
            if (2 < n)
            {
                key = static_cast<wchar_t>(((key & 0x0f) << 12) |
                                           ((string[1] & 0x3f) << 6) |
                                           (string[2] & 0x3f));
                i = 3;
            }
        }
    }
    else
        i = 1;

    if (i)
        *pwc = key;

    return i;
}

size_t mbstowcs(wchar_t *dest, const char *src, size_t n)
{
    size_t i = 0, len;

    if (!src || !dest)
        return 0;

    len = strlen(src);

    while (*src && i < n)
    {
        int retval = mbtowc(dest + i, src, len);

        if (retval < 1)
            return static_cast<size_t>(-1);

        src += retval;
        len -= static_cast<size_t>(retval);
        i++;
    }
    dest[i] = 0;
    return i;
}

size_t wcstombs(char *dest, const wchar_t *src, size_t n)
{
    size_t i = 0;

    if (!src || !dest)
        return 0;

    while (*src && i < n)
    {
        chtype code = static_cast<chtype>(*src++);

        if (code < 0x80)
        {
            dest[i] = static_cast<char>(code);
            i++;
        }
        else
            if (code < 0x800)
            {
                dest[i] = static_cast<char>(((code & 0x07c0) >> 6) | 0xc0);
                dest[i + 1] = static_cast<char>((code & 0x003f) | 0x80);
                i += 2;
            }
            else
            {
                dest[i] = static_cast<char>(((code & 0xf000) >> 12) | 0xe0);
                dest[i + 1] = static_cast<char>(((code & 0x0fc0) >> 6) | 0x80);
                dest[i + 2] = static_cast<char>((code & 0x003f) | 0x80);
                i += 3;
            }
    }
    dest[i] = '\0';
    return i;
}

}}}//qor::ui::qurses

/*----------------------------------------------------------------------
 * extern "C": the public curses.h trampolines (unctrl/filter/use_env/
 * delay_output/getcchar/setcchar/wunctrl) are removed in step 5; callers use
 * the qor::ui::qurses:: free functions (screen.h). The PDC_ charset converters stay —
 * they are consumed by the backends and move to qurses/core/charset.cpp in a
 * later step.
 *----------------------------------------------------------------------*/

extern "C" {

int PDC_mbtowc(wchar_t *pwc, const char *s, size_t n)
{
    return qor::ui::qurses::mbtowc(pwc, s, n);
}

size_t PDC_mbstowcs(wchar_t *dest, const char *src, size_t n)
{
    return qor::ui::qurses::mbstowcs(dest, src, n);
}

size_t PDC_wcstombs(char *dest, const wchar_t *src, size_t n)
{
    return qor::ui::qurses::wcstombs(dest, src, n);
}

}
