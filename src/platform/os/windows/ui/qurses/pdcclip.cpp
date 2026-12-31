// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/qurses/pdcclip.md

#include "src/configuration/configuration.h"

#include "pdcwin.h"

#include "wincon_platform.h"

#include <string.h>

using namespace qor::ui::qurses;
using namespace qor::ui::win::qurses;

/*man-start**************************************************************

clipboard
---------

### Synopsis

    int PDC_getclipboard(char **contents, long *length);
    int PDC_setclipboard(const char *contents, long length);
    int PDC_freeclipboard(char *contents);
    int PDC_clearclipboard(void);

### Description

   PDC_getclipboard() gets the textual contents of the system's
   clipboard. This function returns the contents of the clipboard in the
   contents argument. It is the responsibility of the caller to free the
   memory returned, via PDC_freeclipboard(). The length of the clipboard
   contents is returned in the length argument.

   PDC_setclipboard() copies the supplied text into the system's
   clipboard, emptying the clipboard prior to the copy.

   PDC_clearclipboard() clears the internal clipboard.

### Return Values

    CLIP_SUCCESS        the call was successful
    CLIP_MEMORY_ERROR   unable to allocate sufficient memory for
                            the clipboard contents
    CLIP_EMPTY          the clipboard contains no text
    CLIP_ACCESS_ERROR   no clipboard support

### Portability

   Function              | X/Open | ncurses | NetBSD
   :---------------------|:------:|:-------:|:------:
   PDC_getclipboard      |    -   |    -    |   -
   PDC_setclipboard      |    -   |    -    |   -
   PDC_freeclipboard     |    -   |    -    |   -
   PDC_clearclipboard    |    -   |    -    |   -

**man-end****************************************************************/

# define PDC_TEXT CF_UNICODETEXT

int WinConPlatform::getclipboard(char **contents, long *length)
{
    HANDLE handle;
    long len;

    

    if (!OpenClipboard(NULL))
        return CLIP_ACCESS_ERROR;

    if ((handle = GetClipboardData(PDC_TEXT)) == NULL)
    {
        CloseClipboard();
        return CLIP_EMPTY;
    }

    len = (long)(wcslen((wchar_t *)handle) * 3);
    *contents = (char *)GlobalAlloc(GMEM_FIXED, len + 1);

    if (!*contents)
    {
        CloseClipboard();
        return CLIP_MEMORY_ERROR;
    }

    len = (long)qor::ui::qurses::wcstombs((char *)*contents, (wchar_t *)handle, len);
    *length = len;
    CloseClipboard();

    return CLIP_SUCCESS;
}

int WinConPlatform::setclipboard(const char *contents, long length)
{
    HGLOBAL ptr1;
    LPTSTR ptr2;

    

    if (!OpenClipboard(NULL))
        return CLIP_ACCESS_ERROR;

    ptr1 = GlobalAlloc(GMEM_MOVEABLE|GMEM_DDESHARE,
        (length + 1) * sizeof(TCHAR));

    if (!ptr1)
        return CLIP_MEMORY_ERROR;

    ptr2 = (LPTSTR)GlobalLock(ptr1);

    qor::ui::qurses::mbstowcs((wchar_t *)ptr2, contents, length);
    GlobalUnlock(ptr1);
    EmptyClipboard();

    if (!SetClipboardData(PDC_TEXT, ptr1))
    {
        GlobalFree(ptr1);
        return CLIP_ACCESS_ERROR;
    }

    CloseClipboard();
    GlobalFree(ptr1);

    return CLIP_SUCCESS;
}

int WinConPlatform::freeclipboard(char *contents)
{
    

    GlobalFree(contents);
    return CLIP_SUCCESS;
}

int WinConPlatform::clearclipboard(void)
{
    BOOL result = FALSE;

    

    if (OpenClipboard(NULL))
    {
        result = EmptyClipboard();
        CloseClipboard();
    }

    return result ? CLIP_SUCCESS : CLIP_ACCESS_ERROR;
}
