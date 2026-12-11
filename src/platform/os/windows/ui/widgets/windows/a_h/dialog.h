// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/a_h/dialog.md

#ifndef QOR_PP_H_WINDOWS_GUI_DIALOG
#define QOR_PP_H_WINDOWS_GUI_DIALOG

#include "src/platform/os/windows/ui/gui/window.h"
#include "button.h"
#include "src/platform/os/windows/ui/widgets/windows/s_s/static.h"
//TODO: include controls that can be in dialogs

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) DialogController;

#pragma pack(push, 1)    
    struct DlgTemplateEx
    {
        unsigned short      dlgVer;
        unsigned short      signature;
        unsigned long       helpID;
        unsigned long       exStyle;
        unsigned long       style;
        unsigned short      cDlgItems;
        short     x;
        short     y;
        short     cx;
        short     cy;
        /*
        unsigned short menu[1];
        unsigned short windowClass[1];
        wchar_t     title[1];
        unsigned short      pointsize;
        unsigned short      weight;
        unsigned char      italic;
        unsigned char      charset;
        wchar_t     typeface[1];
        */
    };

    struct DlgItemTemplateEx
    {
        unsigned long     helpID;
        unsigned long     exStyle;
        unsigned long     style;
        short     x;
        short     y;
        short     cx;
        short     cy;
        unsigned long     id;
        /*
        wchar_t windowClass[1];
        wchar_t title[1];
        unsigned short      extraCount;
        */
    };

    struct DlgTemplate
    {
        unsigned long style;
        unsigned long dwExtendedStyle;
        unsigned short cdit;
        short x;
        short y;
        short cx;
        short cy;
    };

    struct DlgItemTemplate
    {
        unsigned long style;
        unsigned long dwExtendedStyle;
        short x;
        short y;
        short cx;
        short cy;
        unsigned short id;
    };
#pragma pack(pop)
    //Dialog Styles
 
    constexpr unsigned long DSABSALIGN         = 0x01;
    constexpr unsigned long DSSYSMODAL         = 0x02;
    constexpr unsigned long DSLOCALEDIT        = 0x20;   /* 16-bit: Edit items get Local storage. 32-bit and up: meaningless. */
    constexpr unsigned long DSSETFONT          = 0x40;   /* User specified font for Dlg controls */
    constexpr unsigned long DSMODALFRAME       = 0x80;   /* Can be combined with WS_CAPTION  */
    constexpr unsigned long DSNOIDLEMSG        = 0x100;  /* WM_ENTERIDLE message will not be sent */
    constexpr unsigned long DSSETFOREGROUND    = 0x200;  /* not in win3.1 */
    constexpr unsigned long DS3DLOOK           = 0x0004;
    constexpr unsigned long DSFIXEDSYS         = 0x0008;
    constexpr unsigned long DSNOFAILCREATE     = 0x0010;
    constexpr unsigned long DSCONTROL          = 0x0400;
    constexpr unsigned long DSCENTER           = 0x0800;
    constexpr unsigned long DSCENTERMOUSE      = 0x1000;
    constexpr unsigned long DSCONTEXTHELP      = 0x2000;
    constexpr unsigned long DSSHELLFONT        = (DSSETFONT | DSFIXEDSYS);

    class qor_pp_module_interface(QOR_WINWIDGETS) Dialog
    {
    public:

        Dialog(ref_of<Window>::type parent, const DlgTemplateEx* t);        

        const Handle& GetHandle() const;
        void SetHandle(const PrimitiveHandle& h);

        virtual int OnInit();
        virtual int OnEnd(int id);

        static long long qor_pp_compiler_stdcallconvention DlgProc(void* hDlg, unsigned int msg, unsigned long long wParam, long long lParam);

        static unsigned short* WAlign(unsigned short* in, int alignment) 
        {
            return (unsigned short*)(((unsigned long long)in + alignment - 1) & -alignment);
        }

        static int WriteString(const char* multiByteSource, wchar_t* wideStringDest);

    protected:

        Handle m_handle;

    private:

        long long m_result{0};

    };
        
}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_DIALOG