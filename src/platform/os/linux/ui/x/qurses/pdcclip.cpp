// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/linux/ui/x/qurses/pdcclip.md

#include "src/configuration/configuration.h"

/* PDCurses */

#include "pdcx11.h"

#include "x11_platform.h"

#include <stdlib.h>

#include "Xmu/StdSel.h"
#include "Xmu/Atoms.h"

using namespace qor::ui::qurses;
using namespace qor::ui::lin::x::qurses;

static char *tmpsel = NULL;
static unsigned long tmpsel_length = 0;

static char *xc_selection = NULL;
static long xc_selection_len = 0;

#ifndef X_HAVE_UTF8_STRING
static Atom XA_UTF8_STRING(Display *dpy)
{
    static AtomPtr p = NULL;

    if (!p)
        p = XmuMakeAtom("UTF8_STRING");

    return XmuInternAtom(dpy, p);
}
#endif

static Boolean _convert_proc(Widget w, Atom *selection, Atom *target,
                             Atom *type_return, XtPointer *value_return,
                             unsigned long *length_return, int *format_return)
{

    if (*target == XA_TARGETS(XtDisplay(pdc_toplevel)))
    {
        XSelectionRequestEvent *req = XtGetSelectionRequest(w,
            *selection, (XtRequestId)NULL);

        Atom *targetP;
        XPointer std_targets;
        unsigned long std_length;

        XmuConvertStandardSelection(pdc_toplevel, req->time, selection,
                                    target, type_return, &std_targets,
                                    &std_length, format_return);

        *length_return = std_length + 2;
        *value_return = XtMalloc(sizeof(Atom) * (*length_return));

        targetP = *(Atom**)value_return;
        *targetP++ = XA_STRING;
        *targetP++ = XA_UTF8_STRING(XtDisplay(pdc_toplevel));

        memmove((void *)targetP, (const void *)std_targets,
                sizeof(Atom) * std_length);

        XtFree((char *)std_targets);
        *type_return = XA_ATOM;
        *format_return = 8;

        return True;
    }
    else if (*target == XA_UTF8_STRING(XtDisplay(pdc_toplevel)) ||
             *target == XA_STRING)
    {
        char *data = XtMalloc(tmpsel_length + 1);
        char *tmp = tmpsel;
        int ret_length = 0;

        while (*tmp)
            data[ret_length++] = *tmp++;

        data[ret_length] = '\0';

        *value_return = data;
        *length_return = ret_length;
        *format_return = 8;
        *type_return = *target;

        return True;
    }
    else
        return XmuConvertStandardSelection(pdc_toplevel, CurrentTime,
            selection, target, type_return, (XPointer*)value_return,
            length_return, format_return);
}

static void _lose_ownership(Widget, Atom *)
{

    if (tmpsel)
        free(tmpsel);

    tmpsel = NULL;
    tmpsel_length = 0;
}

static void _get_selection(Widget, XtPointer, Atom *,
                           Atom *, XtPointer value,
                           unsigned long *length, int *)
{

    if (value)
    {
        xc_selection = (char *)value;
        xc_selection_len = (long)(*length);
    }
    else
        xc_selection_len = 0;
}

int X11Platform::getclipboard(char **contents, long *length)
{
    XEvent event;


    if (!screen_.alive())
        return CLIP_ACCESS_ERROR;

    xc_selection = NULL;
    xc_selection_len = -1;

    XtGetSelectionValue(pdc_toplevel, XA_PRIMARY,
                        XA_UTF8_STRING(XtDisplay(pdc_toplevel)),
                        _get_selection, (XtPointer)NULL, 0);

    while (-1 == xc_selection_len)
    {
        XtAppNextEvent(pdc_app_context, &event);
        XtDispatchEvent(&event);
    }

    if (xc_selection && xc_selection_len)
    {
        *contents = (char *)malloc(xc_selection_len + 1);

        if (!*contents)
            return CLIP_MEMORY_ERROR;

        memcpy(*contents, xc_selection, xc_selection_len);

        (*contents)[xc_selection_len] = '\0';
        *length = xc_selection_len;

        return CLIP_SUCCESS;
    }

    return CLIP_EMPTY;
}

int X11Platform::setclipboard(const char *contents, long length)
{
    long pos;
    int status;


    if (!screen_.alive())
        return CLIP_ACCESS_ERROR;

    if (length > (long)tmpsel_length)
    {
        if (!tmpsel_length)
            tmpsel = (char *)malloc(length + 1);
        else
            tmpsel = (char *)realloc(tmpsel, length + 1);
    }

    for (pos = 0; pos < length; pos++)
        tmpsel[pos] = contents[pos];

    tmpsel_length = length;
    tmpsel[length] = 0;

    if (XtOwnSelection(pdc_toplevel, XA_PRIMARY, CurrentTime,
                       _convert_proc, _lose_ownership, NULL) == False)
    {
        status = CLIP_ACCESS_ERROR;
        free(tmpsel);
        tmpsel = NULL;
        tmpsel_length = 0;
    }
    else
        status = CLIP_SUCCESS;

    return status;
}

int X11Platform::freeclipboard(char *contents)
{

    free(contents);
    return CLIP_SUCCESS;
}

int X11Platform::clearclipboard(void)
{

    return CLIP_SUCCESS;
}
