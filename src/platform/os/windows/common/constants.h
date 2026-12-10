// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/common/constants.md

#include "src/platform/os/windows/common/structures.h"

#ifndef QOR_PP_H_OS_WINDOWS_COMMON_CONSTANTS
#define QOR_PP_H_OS_WINDOWS_COMMON_CONSTANTS


#define Invalid_Handle_Value ((void* const)(size_t)(-1))
#define Infinite_Timeout            0xFFFFFFFF  // Infinite timeout

#define Success                    0L

#define Status_Wait0        ((unsigned long)0x00000000L)
#define Wait_Failed 		((unsigned long)0xFFFFFFFF)
#define Wait_Object0       	((Status_Wait0 ) + 0 )
#define MaxPath          			260

/* Font Families */
#define FF_DontCare         0x00    /* Don't care or don't know. */
#define FW_Normal           400

// Input Mode flags:
#define EnableProcessedInput              	0x0001
#define EnableLineInput                   	0x0002
#define EnableEchoInput                   	0x0004
#define EnableWindowInput                 	0x0008
#define EnableMouseInput                  	0x0010
#define EnableInsertMode                  	0x0020
#define EnableQuickEditMode              	0x0040
#define EnableExtendedFlags		            0x0080
#define EnableAutoPosition	                0x0100
#define EnablevirtualTerminalInput			0x0200

namespace qor{ namespace platform { namespace win {

	static constexpr unsigned long Std_Input_Handle = ((unsigned long)-10);
	static constexpr unsigned long Std_Output_Handle = ((unsigned long)-11);
	static constexpr unsigned long Std_Error_Handle = ((unsigned long)-12);
/*
	static constexpr unsigned long ICC_LISTVIEW_CLASSES   = 0x00000001; // listview, header
	static constexpr unsigned long ICC_TREEVIEW_CLASSES   = 0x00000002; // treeview, tooltips
	static constexpr unsigned long ICC_BAR_CLASSES        = 0x00000004; // toolbar, statusbar, trackbar, tooltips
	static constexpr unsigned long ICC_TAB_CLASSES        = 0x00000008; // tab, tooltips
	static constexpr unsigned long ICC_UPDOWN_CLASS       = 0x00000010; // updown
	static constexpr unsigned long ICC_PROGRESS_CLASS     = 0x00000020; // progress
	static constexpr unsigned long ICC_HOTKEY_CLASS       = 0x00000040; // hotkey
	static constexpr unsigned long ICC_ANIMATE_CLASS      = 0x00000080; // animate
	static constexpr unsigned long ICC_WIN95_CLASSES      = 0x000000FF;
	static constexpr unsigned long ICC_DATE_CLASSES       = 0x00000100; // month picker, date picker, time picker, updown
	static constexpr unsigned long ICC_USEREX_CLASSES     = 0x00000200; // comboex
	static constexpr unsigned long ICC_COOL_CLASSES       = 0x00000400; // rebar (coolbar) control
	static constexpr unsigned long ICC_INTERNET_CLASSES   = 0x00000800;
	static constexpr unsigned long ICC_PAGESCROLLER_CLASS = 0x00001000;   // page scroller
	static constexpr unsigned long ICC_NATIVEFNTCTL_CLASS = 0x00002000;   // native font control
	static constexpr unsigned long ICC_STANDARD_CLASSES   = 0x00004000;
	static constexpr unsigned long ICC_LINK_CLASS         = 0x00008000;
*/
	constexpr int swHide		= 0;	//Hides the window and activates another window.
	constexpr int swNormal		= 1;	//Activates and displays a window. If the window is minimized, maximized, or arranged, the system restores it to its original size and position. An application should specify this flag when displaying the window for the first time.
	constexpr int swMinimized	= 2;	//Activates the window and displays it as a minimized window.
	constexpr int swMaximized	= 3;	//Activates the window and displays it as a maximized window.
	constexpr int swNoActivate	= 4;	//Displays a window in its most recent size and position. This value is similar to SW_SHOWNORMAL, except that the window is not activated.
	constexpr int swShow		= 5;	//Activates the window and displays it in its current size and position.
	constexpr int swMinimize	= 6;	//Minimizes the specified window and activates the next top-level window in the Z order.
	constexpr int swMinNoActive	= 7;	//Displays the window as a minimized window. This value is similar to SW_SHOWMINIMIZED, except the window is not activated.
	constexpr int swShowNA		= 8;	//Displays the window in its current size and position. This value is similar to SW_SHOW, except that the window is not activated.
	constexpr int swRestore		= 9;	//Activates and displays the window. If the window is minimized, maximized, or arranged, the system restores it to its original size and position. An application should specify this flag when restoring a minimized window.
	constexpr int swDefault		=10;	//Sets the show state based on the SW_ value specified in the STARTUPINFO structure passed to the CreateProcess function by the program that started the application.
	constexpr int swForceMin	=11;	//Minimizes a window, even if the thread that owns the window is not responding. This flag should only be used when minimizing windows from a different thread.

	static const int TitleBarChildren = 5;
	static const int DeviceNameSize = 32;

	//WGL
	// LAYERPLANEDESCRIPTOR flags
	constexpr unsigned long LPDDoubleBuffer        = 0x00000001;
	constexpr unsigned long LPDStereo              = 0x00000002;
	constexpr unsigned long LPDSuppportGDI         = 0x00000010;
	constexpr unsigned long LPDSupportOpenGL      = 0x00000020;
	constexpr unsigned long LPDShareDepth         = 0x00000040;
	constexpr unsigned long LPDShareStencil       = 0x00000080;
	constexpr unsigned long LPDShareAccum         = 0x00000100;
	constexpr unsigned long LPDSwapExchange       = 0x00000200;
	constexpr unsigned long LPDSwapCopy           = 0x00000400;
	constexpr unsigned long LPDTransparent         = 0x00001000;

	constexpr int LPDTypeRGBA        = 0;
	constexpr int LPDTypeColourIndex = 1;

	// wglSwapLayerBuffers flags
	constexpr unsigned long WGLSwapMainPlane      = 0x00000001;
	constexpr unsigned long WGLSwapOverlay1       = 0x00000002;
	constexpr unsigned long WGLSwapOverlay2       = 0x00000004;
	constexpr unsigned long WGLSwapOverlay3       = 0x00000008;
	constexpr unsigned long WGLSwapOverlay4       = 0x00000010;
	constexpr unsigned long WGLSwapOverlay5       = 0x00000020;
	constexpr unsigned long WGLSwapOverlay6       = 0x00000040;
	constexpr unsigned long WGLSwapOverlay7       = 0x00000080;
	constexpr unsigned long WGLSwapOverlay8       = 0x00000100;
	constexpr unsigned long WGLSwapOverlay9       = 0x00000200;
	constexpr unsigned long WGLSwapOverlay10      = 0x00000400;
	constexpr unsigned long WGLSwapOverlay11      = 0x00000800;
	constexpr unsigned long WGLSwapOverlay12      = 0x00001000;
	constexpr unsigned long WGLSwapOverlay13      = 0x00002000;
	constexpr unsigned long WGLSwapOverlay14      = 0x00004000;
	constexpr unsigned long WGLSwapOverlay15      = 0x00008000;
	constexpr unsigned long WGLSwapUnderlay1      = 0x00010000;
	constexpr unsigned long WGLSwapUnderlay2      = 0x00020000;
	constexpr unsigned long WGLSwapUnderlay3      = 0x00040000;
	constexpr unsigned long WGLSwapUnderlay4      = 0x00080000;
	constexpr unsigned long WGLSwapUnderlay5      = 0x00100000;
	constexpr unsigned long WGLSwapUnderlay6      = 0x00200000;
	constexpr unsigned long WGLSwapUnderlay7      = 0x00400000;
	constexpr unsigned long WGLSwapUnderlay8      = 0x00800000;
	constexpr unsigned long WGLSwapUnderlay9      = 0x01000000;
	constexpr unsigned long WGLSwapUnderlay10     = 0x02000000;
	constexpr unsigned long WGLSwapUnderlay11     = 0x04000000;
	constexpr unsigned long WGLSwapUnderlay12     = 0x08000000;
	constexpr unsigned long WGLSwapUnderlay13     = 0x10000000;
	constexpr unsigned long WGLSwapUnderlay14     = 0x20000000;
	constexpr unsigned long WGLSwapUnderlay15     = 0x40000000;

	constexpr int WGLSwapMultipleMax = 16;

	constexpr unsigned long DBTDevTypeDeviceInterface = 0x00000005;  // device interface class
	constexpr unsigned long DBTDevTypeHandle = 0x00000006;  // file system handle

	constexpr unsigned long DCXWindow           	= 0x00000001;
	constexpr unsigned long DCXCache            	= 0x00000002;
	constexpr unsigned long DCXNoResetAttrs			= 0x00000004;
	constexpr unsigned long DCXClipChildren			= 0x00000008;
	constexpr unsigned long DCXClipSiblings			= 0x00000010;
	constexpr unsigned long DCXParentClip			= 0x00000020;
	constexpr unsigned long DCXExcludeRegion		= 0x00000040;
	constexpr unsigned long DCXIntersectRegion		= 0x00000080;
	constexpr unsigned long DCXExcludeUpdate		= 0x00000100;
	constexpr unsigned long DCXIntersectUpdate		= 0x00000200;
	constexpr unsigned long DCXLockWindowUpdate		= 0x00000400;
	constexpr unsigned long DCXValidate         	= 0x00200000;

	constexpr unsigned int DCActive					 = 0x0001;		//The function uses the colors that denote an active caption.
	constexpr unsigned int DCButtons				 = 0x1000;		//If set, the function draws the buttons in the caption bar (to minimize, restore, or close an application).
	constexpr unsigned int DCGradient				 = 0x0020;		//When this flag is set, the function uses COLOR_GRADIENTACTIVECAPTION (if the DC_ACTIVE flag was set) or COLOR_GRADIENTINACTIVECAPTION for the title-bar color.
																	//If this flag is not set, the function uses COLOR_ACTIVECAPTION or COLOR_INACTIVECAPTION for both colors.
	constexpr unsigned int DCIcon					 = 0x0004;		//The function draws the icon when drawing the caption text.
	constexpr unsigned int DCInButton				 = 0x0010;		//The function draws the caption as a button.
	constexpr unsigned int DCSmallCap				 = 0x0002;		//The function draws a small caption, using the current small caption font.
	constexpr unsigned int DCText					 = 0x0008;

	constexpr unsigned int SMCXSCREEN             = 0;
	constexpr unsigned int SMCYSCREEN             = 1;
	constexpr unsigned int SMCXVSCROLL            = 2;
	constexpr unsigned int SMCYHSCROLL            = 3;
	constexpr unsigned int SMCYCAPTION            = 4;
	constexpr unsigned int SMCXBORDER             = 5;
	constexpr unsigned int SMCYBORDER             = 6;
	constexpr unsigned int SMCXDLGFRAME           = 7;
	constexpr unsigned int SMCYDLGFRAME           = 8;
	constexpr unsigned int SMCYVTHUMB             = 9;
	constexpr unsigned int SMCXHTHUMB             = 10;
	constexpr unsigned int SMCXICON               = 11;
	constexpr unsigned int SMCYICON               = 12;
	constexpr unsigned int SMCXCURSOR             = 13;
	constexpr unsigned int SMCYCURSOR             = 14;
	constexpr unsigned int SMCYMENU               = 15;
	constexpr unsigned int SMCXFULLSCREEN         = 16;
	constexpr unsigned int SMCYFULLSCREEN         = 17;
	constexpr unsigned int SMCYKANJIWINDOW        = 18;
	constexpr unsigned int SMMOUSEPRESENT         = 19;
	constexpr unsigned int SMCYVSCROLL            = 20;
	constexpr unsigned int SMCXHSCROLL            = 21;
	constexpr unsigned int SMDEBUG                = 22;
	constexpr unsigned int SMSWAPBUTTON           = 23;
	constexpr unsigned int SMRESERVED1            = 24;
	constexpr unsigned int SMRESERVED2            = 25;
	constexpr unsigned int SMRESERVED3            = 26;
	constexpr unsigned int SMRESERVED4            = 27;
	constexpr unsigned int SMCXMIN                = 28;
	constexpr unsigned int SMCYMIN                = 29;
	constexpr unsigned int SMCXSIZE               = 30;
	constexpr unsigned int SMCYSIZE               = 31;
	constexpr unsigned int SMCXFRAME              = 32;
	constexpr unsigned int SMCYFRAME              = 33;
	constexpr unsigned int SMCXMINTRACK           = 34;
	constexpr unsigned int SMCYMINTRACK           = 35;
	constexpr unsigned int SMCXDOUBLECLK          = 36;
	constexpr unsigned int SMCYDOUBLECLK          = 37;
	constexpr unsigned int SMCXICONSPACING        = 38;
	constexpr unsigned int SMCYICONSPACING        = 39;
	constexpr unsigned int SMMENUDROPALIGNMENT    = 40;
	constexpr unsigned int SMPENWINDOWS           = 41;
	constexpr unsigned int SMDBCSENABLED          = 42;
	constexpr unsigned int SMCMOUSEBUTTONS        = 43;

	constexpr unsigned int SMCXFIXEDFRAME           = SMCXDLGFRAME;
	constexpr unsigned int SMCYFIXEDFRAME           = SMCYDLGFRAME;
	constexpr unsigned int SMCXSIZEFRAME            = SMCXFRAME;
	constexpr unsigned int SMCYSIZEFRAME            = SMCYFRAME;
	constexpr unsigned int SMSECURE               = 44;
	constexpr unsigned int SMCXEDGE               = 45;
	constexpr unsigned int SMCYEDGE               = 46;
	constexpr unsigned int SMCXMINSPACING         = 47;
	constexpr unsigned int SMCYMINSPACING         = 48;
	constexpr unsigned int SMCXSMICON             = 49;
	constexpr unsigned int SMCYSMICON             = 50;
	constexpr unsigned int SMCYSMCAPTION          = 51;
	constexpr unsigned int SMCXSMSIZE             = 52;
	constexpr unsigned int SMCYSMSIZE             = 53;
	constexpr unsigned int SMCXMENUSIZE           = 54;
	constexpr unsigned int SMCYMENUSIZE           = 55;
	constexpr unsigned int SMARRANGE              = 56;
	constexpr unsigned int SMCXMINIMIZED          = 57;
	constexpr unsigned int SMCYMINIMIZED          = 58;
	constexpr unsigned int SMCXMAXTRACK           = 59;
	constexpr unsigned int SMCYMAXTRACK           = 60;
	constexpr unsigned int SMCXMAXIMIZED          = 61;
	constexpr unsigned int SMCYMAXIMIZED          = 62;
	constexpr unsigned int SMNETWORK              = 63;
	constexpr unsigned int SMCLEANBOOT            = 67;
	constexpr unsigned int SMCXDRAG               = 68;
	constexpr unsigned int SMCYDRAG               = 69;
	constexpr unsigned int SMSHOWSOUNDS           = 70;
	constexpr unsigned int SMCXMENUCHECK          = 71;   // Use instead of GetMenuCheckMarkDimensions()
	constexpr unsigned int SMCYMENUCHECK          = 72;
	constexpr unsigned int SMSLOWMACHINE          = 73;
	constexpr unsigned int SMMIDEASTENABLED       = 74;
	constexpr unsigned int SMMOUSEWHEELPRESENT    = 75;
	constexpr unsigned int SMXVIRTUALSCREEN       = 76;
	constexpr unsigned int SMYVIRTUALSCREEN       = 77;
	constexpr unsigned int SMCXVIRTUALSCREEN      = 78;
	constexpr unsigned int SMCYVIRTUALSCREEN      = 79;
	constexpr unsigned int SMCMONITORS            = 80;
	constexpr unsigned int SMSAMEDISPLAYFORMAT    = 81;
	constexpr unsigned int SMIMMENABLED           = 82;
	constexpr unsigned int SMCXFOCUSBORDER        = 83;
	constexpr unsigned int SMCYFOCUSBORDER        = 84;
	constexpr unsigned int SMTABLETPC             = 86;
	constexpr unsigned int SMMEDIACENTER          = 87;
	constexpr unsigned int SMSTARTER              = 88;
	constexpr unsigned int SMSERVERR2             = 89;
	constexpr unsigned int SMMOUSEHORIZONTALWHEELPRESENT    = 91;
	constexpr unsigned int SMCXPADDEDBORDER       = 92;
	constexpr unsigned int SMDIGITIZER            = 94;
	constexpr unsigned int SMMAXIMUMTOUCHES       = 95;
	constexpr unsigned int SMREMOTESESSION        = 0x1000;
	constexpr unsigned int SMSHUTTINGDOWN           = 0x2000;
	constexpr unsigned int SMREMOTECONTROL          = 0x2001;
	constexpr unsigned int SMCARETBLINKINGENABLED   = 0x2002;
	constexpr unsigned int SMCONVERTIBLESLATEMODE   = 0x2003;
	constexpr unsigned int SMSYSTEMDOCKED           = 0x2004;

	enum WINDOWPARTS {
		WPCAPTION = 1,
		WPSMALLCAPTION = 2,
		WPMINCAPTION = 3,
		WPSMALLMINCAPTION = 4,
		WPMAXCAPTION = 5,
		WPSMALLMAXCAPTION = 6,
		WPFRAMELEFT = 7,
		WPFRAMERIGHT = 8,
		WPFRAMEBOTTOM = 9,
		WPSMALLFRAMELEFT = 10,
		WPSMALLFRAMERIGHT = 11,
		WPSMALLFRAMEBOTTOM = 12,
		WPSYSBUTTON = 13,
		WPMDISYSBUTTON = 14,
		WPMINBUTTON = 15,
		WPMDIMINBUTTON = 16,
		WPMAXBUTTON = 17,
		WPCLOSEBUTTON = 18,
		WPSMALLCLOSEBUTTON = 19,
		WPMDICLOSEBUTTON = 20,
		WPRESTOREBUTTON = 21,
		WPMDIRESTOREBUTTON = 22,
		WPHELPBUTTON = 23,
		WPMDIHELPBUTTON = 24,
		WPHORZSCROLL = 25,
		WPHORZTHUMB = 26,
		WPVERTSCROLL = 27,
		WPVERTTHUMB = 28,
		WPDIALOG = 29,
		WPCAPTIONSIZINGTEMPLATE = 30,
		WPSMALLCAPTIONSIZINGTEMPLATE = 31,
		WPFRAMELEFTSIZINGTEMPLATE = 32,
		WPSMALLFRAMELEFTSIZINGTEMPLATE = 33,
		WPFRAMERIGHTSIZINGTEMPLATE = 34,
		WPSMALLFRAMERIGHTSIZINGTEMPLATE = 35,
		WPFRAMEBOTTOMSIZINGTEMPLATE = 36,
		WPSMALLFRAMEBOTTOMSIZINGTEMPLATE = 37,
		WPFRAME = 38,
		WPBORDER = 39,
	};

	enum CAPTIONSTATES
	{
		CSActive = 1,
		CSInactive = 2,
		CSDisabled = 3,
	};

	enum FRAMESTATES
	{
		FSActive = 1,
		FSInactive = 2,
	};

	enum FRAMELEFTSTATES
	{
		FRLActive = 1,
		FRLInactive = 2,
	};

	constexpr long long	HTError			=-2;	//On the screen background or on a dividing line between windows (same as HTNOWHERE, except that the DefWindowProc function produces a system beep to indicate an error).
	constexpr long long	HTTransparent	= -1;	//In a window currently covered by another window in the same thread (the message will be sent to underlying windows in the same thread until one of them returns a code that is not HTTRANSPARENT).
	constexpr long long	HTNowhere		= 0;	//On the screen background or on a dividing line between windows.
	constexpr long long	HTClient		= 1;	//In a client area.
	constexpr long long	HTCaption		= 2;	//In a title bar.
	constexpr long long	HTSysMenu		= 3;	//In a window menu or in a Close button in a child window.
	constexpr long long	HTSize			= 4;	//In a size box (same as HTGROWBOX).
	constexpr long long	HTGrowBox		= 4;	//In a size box (same as HTSIZE).
	constexpr long long	HTMenu			= 5;	//In a menu.
	constexpr long long	HTHScroll		= 6;	//In a horizontal scroll bar.
	constexpr long long	HTVScroll		= 7;	//In the vertical scroll bar.
	constexpr long long	HTMinButton		= 8;	//In a Minimize button.
	constexpr long long	HTReduce		= 8;	//In a Minimize button.
	constexpr long long	HTMaxButton		= 9;	//In a Maximize button.
	constexpr long long	HTZoom			= 9;
	constexpr long long	HTLeft			= 10;	//In the left border of a resizable window (the user can click the mouse to resize the window horizontally).
	constexpr long long	HTRight			= 11;	//In the right border of a resizable window (the user can click the mouse to resize the window horizontally).
	constexpr long long	HTTop			= 12;	//In the upper-horizontal border of a window.
	constexpr long long	HTTopLeft		= 13;	//In the upper-left corner of a window border.
	constexpr long long	HTTopRight		= 14;	//In the upper-right corner of a window border.
	constexpr long long	HTBottom		= 15;	//In the lower-horizontal border of a resizable window (the user can click the mouse to resize the window vertically).
	constexpr long long	HTBottomLeft	= 16;	//In the lower-left corner of a border of a resizable window (the user can click the mouse to resize the window diagonally).
	constexpr long long	HTBottomRight	= 17;	//In the lower-right corner of a border of a resizable window (the user can click the mouse to resize the window diagonally).
	constexpr long long	HTBorder		= 18;	//In the border of a window that does not have a sizing border.
	constexpr long long	HTClose			= 20;	//In a Close button.
	constexpr long long	HTHelp			= 21;	//In a Help button.

 	//DrawText() Format Flags

	constexpr unsigned long	DTTop		= 0x00000000;
	constexpr unsigned long	DTLeft		= 0x00000000;
	constexpr unsigned long	DTCenter	= 0x00000001;
	constexpr unsigned long	DTRight		= 0x00000002;
/*
#define DT_VCENTER                  0x00000004
#define DT_BOTTOM                   0x00000008
#define DT_WORDBREAK                0x00000010
#define DT_SINGLELINE               0x00000020
#define DT_EXPANDTABS               0x00000040
#define DT_TABSTOP                  0x00000080
#define DT_NOCLIP                   0x00000100
#define DT_EXTERNALLEADING          0x00000200
#define DT_CALCRECT                 0x00000400
#define DT_NOPREFIX                 0x00000800
#define DT_INTERNAL                 0x00001000
#define DT_EDITCONTROL              0x00002000
#define DT_PATH_ELLIPSIS            0x00004000
#define DT_END_ELLIPSIS             0x00008000
#define DT_MODIFYSTRING             0x00010000
#define DT_RTLREADING               0x00020000
#define DT_WORD_ELLIPSIS            0x00040000
#define DT_NOFULLWIDTHCHARBREAK     0x00080000
#define DT_HIDEPREFIX               0x00100000
#define DT_PREFIXONLY               0x00200000
*/

	// Ternary raster operations
	constexpr unsigned long	SrcCopy             =0x00CC0020; /* dest = source                   */
	constexpr unsigned long	SrcPaint            =0x00EE0086; /* dest = source OR dest           */
	constexpr unsigned long	SrcAnd              =0x008800C6; /* dest = source AND dest          */
	constexpr unsigned long	Srcinvert           =0x00660046; /* dest = source XOR dest          */
	constexpr unsigned long	SrcErase            =0x00440328; /* dest = source AND (NOT dest )   */
	constexpr unsigned long	NotSrcCopy          =0x00330008; /* dest = (NOT source)             */
	constexpr unsigned long	NotSrcErase         =0x001100A6; /* dest = (NOT src) AND (NOT dest) */
	constexpr unsigned long	MergeCopy           =0x00C000CA; /* dest = (source AND pattern)     */
	constexpr unsigned long	MergePaint          =0x00BB0226; /* dest = (NOT source) OR dest     */
	constexpr unsigned long	PatCopy             =0x00F00021; /* dest = pattern                  */
	constexpr unsigned long	PatPaint            =0x00FB0A09; /* dest = DPSnoo                   */
	constexpr unsigned long	PatInvert           =0x005A0049; /* dest = pattern XOR dest         */
	constexpr unsigned long	DstInvert           =0x00550009; /* dest = (NOT dest)               */
	constexpr unsigned long	Blackness           =0x00000042; /* dest = BLACK                    */
	constexpr unsigned long	Whiteness           =0x00FF0062; /* dest = WHITE                    */
	constexpr unsigned long	NoMirrorBitmap      =0x80000000; /* Do not Mirror the bitmap in this call */
	constexpr unsigned long	CaptureBlt          =0x40000000; /* Include layered windows */

	//PIXELFORMATDESCRIPTOR flags
	constexpr unsigned long	PFDDOUBLEBUFFER            =0x00000001;
	constexpr unsigned long	PFDSTEREO                  =0x00000002;
	constexpr unsigned long	PFDDRAWTOWINDOW          =0x00000004;
	constexpr unsigned long	PFDDRAWTOBITMAP          =0x00000008;
	constexpr unsigned long	PFDSUPPORTGDI             =0x00000010;
	constexpr unsigned long	PFDSUPPORTOPENGL          =0x00000020;
	constexpr unsigned long	PFDGENERICFORMAT          =0x00000040;
	constexpr unsigned long	PFDNEEDPALETTE            =0x00000080;
	constexpr unsigned long	PFDNEEDSYSTEMPALETTE     =0x00000100;
	constexpr unsigned long	PFDSWAPEXCHANGE           =0x00000200;
	constexpr unsigned long	PFDSWAPCOPY               =0x00000400;
	constexpr unsigned long	PFDSWAPLAYERBUFFERS      =0x00000800;
	constexpr unsigned long	PFDGENERICACCELERATED     =0x00001000;
	constexpr unsigned long	PFDSUPPORTDIRECTDRAW      =0x00002000;
	constexpr unsigned long	PFDDIRECT3DACCELERATED    =0x00004000;
	constexpr unsigned long	PFDSUPPORTCOMPOSITION     =0x00008000;

	// PIXELFORMATDESCRIPTOR flags for use in ChoosePixelFormat only
	constexpr unsigned long	PFDDEPTHDONTCARE          =0x20000000;
	constexpr unsigned long	PFDDOUBLEBUFFERDONTCARE   =0x40000000;
	constexpr unsigned long	PFDSTEREODONTCARE         =0x80000000;

	// pixel types */
	constexpr int PFDTYPERGBA         = 0;
	constexpr int PFDTYPECOLORINDEX   = 1;

	// layer types
	constexpr int PFDMAINPLANE       = 0;
	constexpr int PFDOVERLAYPLANE    = 1;
	constexpr int PFDUNDERLAYPLANE   = (-1);

	constexpr long GENERICREAD                     = (0x80000000L);
	constexpr long GENERICWRITE                    = (0x40000000L);
	constexpr long GENERICEXECUTE                  = (0x20000000L);
	constexpr long GENERICALL                      = (0x10000000L);

	constexpr unsigned long FILESHAREREAD                 = 0x00000001;
	constexpr unsigned long FILESHAREWRITE                = 0x00000002;

	constexpr unsigned long PIPE_UNLIMITED_INSTANCES    = 255;

	// DEVPKEY_Device_* keys
	static constexpr DevPropKey DevPropKeyDeviceDeviceDesc = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 2 };
	static constexpr DevPropKey DevPropKeyDeviceHardwareIds = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 3 };
	static constexpr DevPropKey DevPropKeyDeviceCompatibleIds = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 4 };
	static constexpr DevPropKey DevPropKeyDeviceService = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 6 };
	static constexpr DevPropKey DevPropKeyDeviceClass = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 9 };
	static constexpr DevPropKey DevPropKeyDeviceClassGuid = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 10 };
	static constexpr DevPropKey DevPropKeyDeviceDriver = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 11 };
	static constexpr DevPropKey DevPropKeyDeviceConfigFlags = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 12 };
	static constexpr DevPropKey DevPropKeyDeviceManufacturer = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 13 };
	static constexpr DevPropKey DevPropKeyDeviceFriendlyName = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 14 };
	static constexpr DevPropKey DevPropKeyDeviceLocationInfo = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 15 };
	static constexpr DevPropKey DevPropKeyDevicePDOName = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 16 };
	static constexpr DevPropKey DevPropKeyDeviceCapabilities = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 17 };
	static constexpr DevPropKey DevPropKeyDeviceUINumber = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 18 };
	static constexpr DevPropKey DevPropKeyDeviceUpperFilters = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 19 };
	static constexpr DevPropKey DevPropKeyDeviceLowerFilters = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 20 };
	static constexpr DevPropKey DevPropKeyDeviceBusTypeGuid = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 21 };
	static constexpr DevPropKey DevPropKeyDeviceLegacyBusType = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 22 };
	static constexpr DevPropKey DevPropKeyDeviceBusNumber = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 23 };
	static constexpr DevPropKey DevPropKeyDeviceEnumeratorName = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 24 };
	static constexpr DevPropKey DevPropKeyDeviceSecurity = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 25 };
	static constexpr DevPropKey DevPropKeyDeviceSecuritySDS = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 26 };
	static constexpr DevPropKey DevPropKeyDeviceDevType = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 27 };
	static constexpr DevPropKey DevPropKeyDeviceExclusive = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 28 };
	static constexpr DevPropKey DevPropKeyDeviceCharacteristics = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 29 };
	static constexpr DevPropKey DevPropKeyDeviceAddress = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 30 };
	static constexpr DevPropKey DevPropKeyDeviceUINumberDescFormat = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 31 };
	static constexpr DevPropKey DevPropKeyDevicePowerData = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 32 };
	static constexpr DevPropKey DevPropKeyDeviceRemovalPolicy = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 33 };
	static constexpr DevPropKey DevPropKeyDeviceRemovalPolicyDefault = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 34 };
	static constexpr DevPropKey DevPropKeyDeviceRemovalPolicyOverride = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 35 };
	static constexpr DevPropKey DevPropKeyDeviceInstallState = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 36 };
	static constexpr DevPropKey DevPropKeyDeviceLocationPaths = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 37 };
	static constexpr DevPropKey DevPropKeyDeviceBaseContainerId = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 38 };
	static constexpr DevPropKey DevPropKeyDeviceInstanceId = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 256 };
	static constexpr DevPropKey DevPropKeyDeviceDevNodeStatus = { { 0x4340a6c5, 0x93fa, 0x4706, { 0x97, 0x2c, 0x7b, 0x64, 0x80, 0x08, 0xa5, 0xa7 } }, 2 };
	static constexpr DevPropKey DevPropKeyDeviceProblemCode = { { 0x4340a6c5, 0x93fa, 0x4706, { 0x97, 0x2c, 0x7b, 0x64, 0x80, 0x08, 0xa5, 0xa7 } }, 3 };
	static constexpr DevPropKey DevPropKeyDeviceEjectionRelations = { { 0x4340a6c5, 0x93fa, 0x4706, { 0x97, 0x2c, 0x7b, 0x64, 0x80, 0x08, 0xa5, 0xa7 } }, 4 };
	static constexpr DevPropKey DevPropKeyDeviceRemovalRelations = { { 0x4340a6c5, 0x93fa, 0x4706, { 0x97, 0x2c, 0x7b, 0x64, 0x80, 0x08, 0xa5, 0xa7 } }, 5 };
	static constexpr DevPropKey DevPropKeyDevicePowerRelations = { { 0x4340a6c5, 0x93fa, 0x4706, { 0x97, 0x2c, 0x7b, 0x64, 0x80, 0x08, 0xa5, 0xa7 } }, 6 };
	static constexpr DevPropKey DevPropKeyDeviceBusRelations = { { 0x4340a6c5, 0x93fa, 0x4706, { 0x97, 0x2c, 0x7b, 0x64, 0x80, 0x08, 0xa5, 0xa7 } }, 7 };
	static constexpr DevPropKey DevPropKeyDeviceParent = { { 0x4340a6c5, 0x93fa, 0x4706, { 0x97, 0x2c, 0x7b, 0x64, 0x80, 0x08, 0xa5, 0xa7 } }, 8 };
	static constexpr DevPropKey DevPropKeyDeviceChildren = { { 0x4340a6c5, 0x93fa, 0x4706, { 0x97, 0x2c, 0x7b, 0x64, 0x80, 0x08, 0xa5, 0xa7 } }, 9 };
	static constexpr DevPropKey DevPropKeyDeviceSiblings = { { 0x4340a6c5, 0x93fa, 0x4706, { 0x97, 0x2c, 0x7b, 0x64, 0x80, 0x08, 0xa5, 0xa7 } }, 10 };
	static constexpr DevPropKey DevPropKeyDeviceTransportRelations = { { 0x4340a6c5, 0x93fa, 0x4706, { 0x97, 0x2c, 0x7b, 0x64, 0x80, 0x08, 0xa5, 0xa7 } }, 11 };
	static constexpr DevPropKey DevPropKeyDeviceProblemStatus = { { 0x4340a6c5, 0x93fa, 0x4706, { 0x97, 0x2c, 0x7b, 0x64, 0x80, 0x08, 0xa5, 0xa7 } }, 12 };
	static constexpr DevPropKey DevPropKeyDeviceReported = { { 0x80497100, 0x8c73, 0x48b9, { 0xaa, 0xd9, 0xce, 0x38, 0x7e, 0x19, 0xc5, 0x6e } }, 2 };
	static constexpr DevPropKey DevPropKeyDeviceLegacy = { { 0x80497100, 0x8c73, 0x48b9, { 0xaa, 0xd9, 0xce, 0x38, 0x7e, 0x19, 0xc5, 0x6e } }, 3 };
	static constexpr DevPropKey DevPropKeyDeviceContainerId = { { 0x8c7ed206, 0x3f8a, 0x4827, { 0xb3, 0xab, 0xae, 0x9e, 0x1f, 0xae, 0xfc, 0x6c } }, 2 };
	static constexpr DevPropKey DevPropKeyDeviceInLocalMachineContainer = { { 0x8c7ed206, 0x3f8a, 0x4827, { 0xb3, 0xab, 0xae, 0x9e, 0x1f, 0xae, 0xfc, 0x6c } }, 4 };
	static constexpr DevPropKey DevPropKeyDevice_ContainerModelName = { { 0x7d0300e4, 0x4fb7, 0x493d, { 0x8a, 0x95, 0x65, 0x6f, 0x00, 0xe6, 0xa2, 0x71 } }, 2 };
	static constexpr DevPropKey DevPropKeyDevice_ContainerManufacturer = { { 0x7d0300e4, 0x4fb7, 0x493d, { 0x8a, 0x95, 0x65, 0x6f, 0x00, 0xe6, 0xa2, 0x71 } }, 3 };
	static constexpr DevPropKey DevPropKeyDeviceContainerCategories = { { 0x7d0300e4, 0x4fb7, 0x493d, { 0x8a, 0x95, 0x65, 0x6f, 0x00, 0xe6, 0xa2, 0x71 } }, 4 };
	static constexpr DevPropKey DevPropKeyDevice_ContainerIcon = { { 0x7d0300e4, 0x4fb7, 0x493d, { 0x8a, 0x95, 0x65, 0x6f, 0x00, 0xe6, 0xa2, 0x71 } }, 5 };
	static constexpr DevPropKey DevPropKeyDeviceModel = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 39 };
	static constexpr DevPropKey DevPropKeyDeviceModelId = { { 0x80d81ea6, 0x7473, 0x4b0c, { 0x82, 0x16, 0xef, 0xc1, 0x1a, 0x2c, 0x4c, 0x8b } }, 2 };
	static constexpr DevPropKey DevPropKeyDeviceFriendlyNameAttributes = { { 0x80d81ea6, 0x7473, 0x4b0c, { 0x82, 0x16, 0xef, 0xc1, 0x1a, 0x2c, 0x4c, 0x8b } }, 3 };
	static constexpr DevPropKey DevPropKeyDeviceManufacturerAttributes = { { 0x80d81ea6, 0x7473, 0x4b0c, { 0x82, 0x16, 0xef, 0xc1, 0x1a, 0x2c, 0x4c, 0x8b } }, 4 };
	static constexpr DevPropKey DevPropKeyDevicePresenceNotForDevice = { { 0x80d81ea6, 0x7473, 0x4b0c, { 0x82, 0x16, 0xef, 0xc1, 0x1a, 0x2c, 0x4c, 0x8b } }, 5 };
	static constexpr DevPropKey DevPropKeyDeviceSignalStrength = { { 0x80d81ea6, 0x7473, 0x4b0c, { 0x82, 0x16, 0xef, 0xc1, 0x1a, 0x2c, 0x4c, 0x8b } }, 6 };
	static constexpr DevPropKey DevPropKeyDeviceIsAssociateableByUserAction = { { 0x80d81ea6, 0x7473, 0x4b0c, { 0x82, 0x16, 0xef, 0xc1, 0x1a, 0x2c, 0x4c, 0x8b } }, 7 };
	static constexpr DevPropKey DevPropKeyDeviceShowInUninstallUI = { { 0x80d81ea6, 0x7473, 0x4b0c, { 0x82, 0x16, 0xef, 0xc1, 0x1a, 0x2c, 0x4c, 0x8b } }, 8 };
	static constexpr DevPropKey DevPropKeyDeviceCompanionApps = { { 0x6a742654, 0xd0b2, 0x4420, { 0xa5, 0x23, 0xe0, 0x68, 0x35, 0x2a, 0xc1, 0xdf } }, 2 };
	static constexpr DevPropKey DevPropKeyDevicePrimaryCompanionApp = { { 0x6a742654, 0xd0b2, 0x4420, { 0xa5, 0x23, 0xe0, 0x68, 0x35, 0x2a, 0xc1, 0xdf } }, 3 };
	static constexpr DevPropKey DevPropKeyDeviceNumaProximityDomain = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 1 };
	static constexpr DevPropKey DevPropKeyDeviceDHPRebalancePolicy = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 2 };
	static constexpr DevPropKey DevPropKeyDeviceNumaNode = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 3 };
	static constexpr DevPropKey DevPropKeyDeviceBusReportedDeviceDesc = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 4 };
	static constexpr DevPropKey DevPropKeyDeviceIsPresent = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 5 };
	static constexpr DevPropKey DevPropKeyDeviceHasProblem = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 6 };
	static constexpr DevPropKey DevPropKeyDeviceConfigurationId = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 7 };
	static constexpr DevPropKey DevPropKeyDeviceReportedDeviceIdsHash = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 8 };
	static constexpr DevPropKey DevPropKeyDevicePhysicalDeviceLocation = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 9 };
	static constexpr DevPropKey DevPropKeyDeviceBiosDeviceName = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 10 };
	static constexpr DevPropKey DevPropKeyDeviceDriverProblemDesc = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 11 };
	static constexpr DevPropKey DevPropKeyDeviceDebuggerSafe = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 12 };
	static constexpr DevPropKey DevPropKeyDevicePostInstallInProgress = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 13 };
	static constexpr DevPropKey DevPropKeyDeviceStack = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 14 };
	static constexpr DevPropKey DevPropKeyDeviceExtendedConfigurationIds = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 15 };
	static constexpr DevPropKey DevPropKeyDeviceIsRebootRequired = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 16 };
	static constexpr DevPropKey DevPropKeyDeviceFirmwareDate = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 17 };
	static constexpr DevPropKey DevPropKeyDeviceFirmwareVersion = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 18 };
	static constexpr DevPropKey DevPropKeyDeviceFirmwareRevision = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 19 };
	static constexpr DevPropKey DevPropKeyDeviceDependencyProviders = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 20 };
	static constexpr DevPropKey DevPropKeyDeviceDependencyDependents = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 21 };
	static constexpr DevPropKey DevPropKeyDeviceSoftRestartSupported = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 22 };
	static constexpr DevPropKey DevPropKeyDeviceExtendedAddress = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 23 };
	static constexpr DevPropKey DevPropKeyDeviceAssignedToGuest = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 24 };
	static constexpr DevPropKey DevPropKeyDeviceCreatorProcessId = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 25 };
	static constexpr DevPropKey DevPropKeyDeviceFirmwareVendor = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 26 };
	static constexpr DevPropKey DevPropKeyDeviceSessionId = { { 0x83da6326, 0x97a6, 0x4088, { 0x94, 0x53, 0xa1, 0x92, 0x3f, 0x57, 0x3b, 0x29 } }, 6 };
	static constexpr DevPropKey DevPropKeyDeviceInstallDate = { { 0x83da6326, 0x97a6, 0x4088, { 0x94, 0x53, 0xa1, 0x92, 0x3f, 0x57, 0x3b, 0x29 } }, 100 };
	static constexpr DevPropKey DevPropKeyDeviceFirstInstallDate = { { 0x83da6326, 0x97a6, 0x4088, { 0x94, 0x53, 0xa1, 0x92, 0x3f, 0x57, 0x3b, 0x29 } }, 101 };
	static constexpr DevPropKey DevPropKeyDeviceLastArrivalDate = { { 0x83da6326, 0x97a6, 0x4088, { 0x94, 0x53, 0xa1, 0x92, 0x3f, 0x57, 0x3b, 0x29 } }, 102 };
	static constexpr DevPropKey DevPropKeyDeviceLastRemovalDate = { { 0x83da6326, 0x97a6, 0x4088, { 0x94, 0x53, 0xa1, 0x92, 0x3f, 0x57, 0x3b, 0x29 } }, 103 };
	static constexpr DevPropKey DevPropKeyDeviceDriverDate = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 2 };
	static constexpr DevPropKey DevPropKeyDeviceDriverVersion = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 3 };
	static constexpr DevPropKey DevPropKeyDeviceDriverDesc = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 4 };
	static constexpr DevPropKey DevPropKeyDeviceDriverInfPath = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 5 };
	static constexpr DevPropKey DevPropKeyDeviceDriverInfSection = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 6 };
	static constexpr DevPropKey DevPropKeyDeviceDriverInfSectionExt = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 7 };
	static constexpr DevPropKey DevPropKeyDeviceMatchingDeviceId = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 8 };
	static constexpr DevPropKey DevPropKeyDeviceDriverProvider = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 9 };
	static constexpr DevPropKey DevPropKeyDeviceDriverPropPageProvider = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 10 };
	static constexpr DevPropKey DevPropKeyDeviceDriverCoInstallers = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 11 };
	static constexpr DevPropKey DevPropKeyDeviceResourcePickerTags = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 12 };
	static constexpr DevPropKey DevPropKeyDeviceResourcePickerExceptions = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 13 };
	static constexpr DevPropKey DevPropKeyDeviceDriverRank = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 14 };
	static constexpr DevPropKey DevPropKeyDeviceDriverLogoLevel = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 15 };
	static constexpr DevPropKey DevPropKeyDeviceNoConnectSound = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 17 };
	static constexpr DevPropKey DevPropKeyDeviceGenericDriverInstalled = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 18 };
	static constexpr DevPropKey DevPropKeyDeviceAdditionalSoftwareRequested = { { 0xa8b865dd, 0x2e3d, 0x4094, { 0xad, 0x97, 0xe5, 0x93, 0xa7, 0xc, 0x75, 0xd6 } }, 19 };
	static constexpr DevPropKey DevPropKeyDeviceSafeRemovalRequired = { { 0xafd97640, 0x86a3, 0x4210, { 0xb6, 0x7c, 0x28, 0x9c, 0x41, 0xaa, 0xbe, 0x55 } }, 2 };
	static constexpr DevPropKey DevPropKeyDeviceSafeRemovalRequiredOverride = { { 0xafd97640, 0x86a3, 0x4210, { 0xb6, 0x7c, 0x28, 0x9c, 0x41, 0xaa, 0xbe, 0x55 } }, 3 };

	// DEVPKEY_DeviceContainer_* keys
	static constexpr DevPropKey DevPropKeyDeviceContainerAddress = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 51 };
	static constexpr DevPropKey DevPropKeyDeviceContainerDiscoveryMethod = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 52 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIsEncrypted = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 53 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIsAuthenticated = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 54 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIsConnected = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 55 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIsPaired = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 56 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIcon = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 57 };
	static constexpr DevPropKey DevPropKeyDeviceContainerVersion = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 65 };
	static constexpr DevPropKey DevPropKeyDeviceContainerLastSeen = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 66 };
	static constexpr DevPropKey DevPropKeyDeviceContainerLastConnected = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 67 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIsShowInDisconnectedState = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 68 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIsLocalMachine = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 70 };
	static constexpr DevPropKey DevPropKeyDeviceContainerMetadataPath = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 71 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIsMetadataSearchInProgress = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 72 };
	static constexpr DevPropKey DevPropKeyDeviceContainerMetadataChecksum = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 73 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIsNotInterestingForDisplay = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 74 };
	static constexpr DevPropKey DevPropKeyDeviceContainerLaunchDeviceStageOnDeviceConnect = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 76 };
	static constexpr DevPropKey DevPropKeyDeviceContainerLaunchDeviceStageFromExplorer = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 77 };
	static constexpr DevPropKey DevPropKeyDeviceContainerBaselineExperienceId = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 78 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIsDeviceUniquelyIdentifiable = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 79 };
	static constexpr DevPropKey DevPropKeyDeviceContainerAssociationArray = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 80 };
	static constexpr DevPropKey DevPropKeyDeviceContainerDeviceDescription1 = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 81 };
	static constexpr DevPropKey DevPropKeyDeviceContainerDeviceDescription2 = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 82 };
	static constexpr DevPropKey DevPropKeyDeviceContainerHasProblem = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 83 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIsSharedDevice = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 84 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIsNetworkDevice = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 85 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIsDefaultDevice = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 86 };
	static constexpr DevPropKey DevPropKeyDeviceContainerMetadataCabinet = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 87 };
	static constexpr DevPropKey DevPropKeyDeviceContainerRequiresPairingElevation = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 88 };
	static constexpr DevPropKey DevPropKeyDeviceContainerExperienceId = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 89 };
	static constexpr DevPropKey DevPropKeyDeviceContainerCategory = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 90 };
	static constexpr DevPropKey DevPropKeyDeviceContainerCategoryDescSingular = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 91 };
	static constexpr DevPropKey DevPropKeyDeviceContainerCategoryDescPlural = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 92 };
	static constexpr DevPropKey DevPropKeyDeviceContainerCategoryIcon = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 93 };
	static constexpr DevPropKey DevPropKeyDeviceContainerCategoryGroupDesc = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 94 };
	static constexpr DevPropKey DevPropKeyDeviceContainerCategoryGroupIcon = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 95 };
	static constexpr DevPropKey DevPropKeyDeviceContainerPrimaryCategory = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 97 };
	static constexpr DevPropKey DevPropKeyDeviceContainerUnpairUninstall = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 98 };
	static constexpr DevPropKey DevPropKeyDeviceContainerRequiresUninstallElevation = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 99 };
	static constexpr DevPropKey DevPropKeyDeviceContainerDeviceFunctionSubRank = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 100 };
	static constexpr DevPropKey DevPropKeyDeviceContainerAlwaysShowDeviceAsConnected = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 101 };
	static constexpr DevPropKey DevPropKeyDeviceContainerConfigFlags = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 105 };
	static constexpr DevPropKey DevPropKeyDeviceContainerPrivilegedPackageFamilyNames = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 106 };
	static constexpr DevPropKey DevPropKeyDeviceContainerCustomPrivilegedPackageFamilyNames = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 107 };
	static constexpr DevPropKey DevPropKeyDeviceContainerIsRebootRequired = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 108 };
	static constexpr DevPropKey DevPropKeyDeviceContainerFriendlyName = { { 0x656A3BB3, 0xECC0, 0x43FD, { 0x84, 0x77, 0x4A, 0xE0, 0x40, 0x4A, 0x96, 0xCD } }, 12288 };
	static constexpr DevPropKey DevPropKeyDeviceContainerManufacturer = { { 0x656A3BB3, 0xECC0, 0x43FD, { 0x84, 0x77, 0x4A, 0xE0, 0x40, 0x4A, 0x96, 0xCD } }, 8192 };
	static constexpr DevPropKey DevPropKeyDeviceContainerModelName = { { 0x656A3BB3, 0xECC0, 0x43FD, { 0x84, 0x77, 0x4A, 0xE0, 0x40, 0x4A, 0x96, 0xCD } }, 8194 };
	static constexpr DevPropKey DevPropKeyDeviceContainerModelNumber = { { 0x656A3BB3, 0xECC0, 0x43FD, { 0x84, 0x77, 0x4A, 0xE0, 0x40, 0x4A, 0x96, 0xCD } }, 8195 };
	static constexpr DevPropKey DevPropKeyDeviceContainerInstallInProgress = { { 0x83da6326, 0x97a6, 0x4088, { 0x94, 0x53, 0xa1, 0x92, 0x3f, 0x57, 0x3b, 0x29 } }, 9 };

	// DEVPKEY_DeviceClass_* keys
	static constexpr DevPropKey DevPropKeyDeviceClassUpperFilters = { { 0x4321918b, 0xf69e, 0x470d, { 0xa5, 0xde, 0x4d, 0x88, 0xc7, 0x5a, 0xd2, 0x4b } }, 19 };
	static constexpr DevPropKey DevPropKeyDeviceClassLowerFilters = { { 0x4321918b, 0xf69e, 0x470d, { 0xa5, 0xde, 0x4d, 0x88, 0xc7, 0x5a, 0xd2, 0x4b } }, 20 };
	static constexpr DevPropKey DevPropKeyDeviceClassSecurity = { { 0x4321918b, 0xf69e, 0x470d, { 0xa5, 0xde, 0x4d, 0x88, 0xc7, 0x5a, 0xd2, 0x4b } }, 25 };
	static constexpr DevPropKey DevPropKeyDeviceClassSecuritySDS = { { 0x4321918b, 0xf69e, 0x470d, { 0xa5, 0xde, 0x4d, 0x88, 0xc7, 0x5a, 0xd2, 0x4b } }, 26 };
	static constexpr DevPropKey DevPropKeyDeviceClassDevType = { { 0x4321918b, 0xf69e, 0x470d, { 0xa5, 0xde, 0x4d, 0x88, 0xc7, 0x5a, 0xd2, 0x4b } }, 27 };
	static constexpr DevPropKey DevPropKeyDeviceClassExclusive = { { 0x4321918b, 0xf69e, 0x470d, { 0xa5, 0xde, 0x4d, 0x88, 0xc7, 0x5a, 0xd2, 0x4b } }, 28 };
	static constexpr DevPropKey DevPropKeyDeviceClassCharacteristics = { { 0x4321918b, 0xf69e, 0x470d, { 0xa5, 0xde, 0x4d, 0x88, 0xc7, 0x5a, 0xd2, 0x4b } }, 29 };
	static constexpr DevPropKey DevPropKeyDeviceClassName = { { 0x259abffc, 0x50a7, 0x47ce, { 0xaf, 0x8, 0x68, 0xc9, 0xa7, 0xd7, 0x33, 0x66 } }, 2 };
	static constexpr DevPropKey DevPropKeyDeviceClassClassName = { { 0x259abffc, 0x50a7, 0x47ce, { 0xaf, 0x8, 0x68, 0xc9, 0xa7, 0xd7, 0x33, 0x66 } }, 3 };
	static constexpr DevPropKey DevPropKeyDeviceClassIcon = { { 0x259abffc, 0x50a7, 0x47ce, { 0xaf, 0x8, 0x68, 0xc9, 0xa7, 0xd7, 0x33, 0x66 } }, 4 };
	static constexpr DevPropKey DevPropKeyDeviceClassClassInstaller = { { 0x259abffc, 0x50a7, 0x47ce, { 0xaf, 0x8, 0x68, 0xc9, 0xa7, 0xd7, 0x33, 0x66 } }, 5 };
	static constexpr DevPropKey DevPropKeyDeviceClassPropPageProvider = { { 0x259abffc, 0x50a7, 0x47ce, { 0xaf, 0x8, 0x68, 0xc9, 0xa7, 0xd7, 0x33, 0x66 } }, 6 };
	static constexpr DevPropKey DevPropKeyDeviceClassNoInstallClass = { { 0x259abffc, 0x50a7, 0x47ce, { 0xaf, 0x8, 0x68, 0xc9, 0xa7, 0xd7, 0x33, 0x66 } }, 7 };
	static constexpr DevPropKey DevPropKeyDeviceClassNoDisplayClass = { { 0x259abffc, 0x50a7, 0x47ce, { 0xaf, 0x8, 0x68, 0xc9, 0xa7, 0xd7, 0x33, 0x66 } }, 8 };
	static constexpr DevPropKey DevPropKeyDeviceClassSilentInstall = { { 0x259abffc, 0x50a7, 0x47ce, { 0xaf, 0x8, 0x68, 0xc9, 0xa7, 0xd7, 0x33, 0x66 } }, 9 };
	static constexpr DevPropKey DevPropKeyDeviceClassNoUseClass = { { 0x259abffc, 0x50a7, 0x47ce, { 0xaf, 0x8, 0x68, 0xc9, 0xa7, 0xd7, 0x33, 0x66 } }, 10 };
	static constexpr DevPropKey DevPropKeyDeviceClassDefaultService = { { 0x259abffc, 0x50a7, 0x47ce, { 0xaf, 0x8, 0x68, 0xc9, 0xa7, 0xd7, 0x33, 0x66 } }, 11 };
	static constexpr DevPropKey DevPropKeyDeviceClassIconPath = { { 0x259abffc, 0x50a7, 0x47ce, { 0xaf, 0x8, 0x68, 0xc9, 0xa7, 0xd7, 0x33, 0x66 } }, 12 };
	static constexpr DevPropKey DevPropKeyDeviceClassDHPRebalanceOptOut = { { 0xd14d3ef3, 0x66cf, 0x4ba2, { 0x9d, 0x38, 0x0d, 0xdb, 0x37, 0xab, 0x47, 0x01 } }, 2 };
	static constexpr DevPropKey DevPropKeyDeviceClassClassCoInstallers = { { 0x713d1703, 0xa2e2, 0x49f5, { 0x92, 0x14, 0x56, 0x47, 0x2e, 0xf3, 0xda, 0x5c } }, 2 };

	// DEVPKEY_DeviceInterface_* keys
	static constexpr DevPropKey DevPropKeyDeviceInterfaceFriendlyName = { { 0x026e516e, 0xb814, 0x414b, { 0x83, 0xcd, 0x85, 0x6d, 0x6f, 0xef, 0x48, 0x22 } }, 2 };
	static constexpr DevPropKey DevPropKeyDeviceInterfaceEnabled = { { 0x026e516e, 0xb814, 0x414b, { 0x83, 0xcd, 0x85, 0x6d, 0x6f, 0xef, 0x48, 0x22 } }, 3 };
	static constexpr DevPropKey DevPropKeyDeviceInterfaceClassGuid = { { 0x026e516e, 0xb814, 0x414b, { 0x83, 0xcd, 0x85, 0x6d, 0x6f, 0xef, 0x48, 0x22 } }, 4 };
	static constexpr DevPropKey DevPropKeyDeviceInterfaceReferenceString = { { 0x026e516e, 0xb814, 0x414b, { 0x83, 0xcd, 0x85, 0x6d, 0x6f, 0xef, 0x48, 0x22 } }, 5 };
	static constexpr DevPropKey DevPropKeyDeviceInterfaceRestricted = { { 0x026e516e, 0xb814, 0x414b, { 0x83, 0xcd, 0x85, 0x6d, 0x6f, 0xef, 0x48, 0x22 } }, 6 };
	static constexpr DevPropKey DevPropKeyDeviceInterfaceUnrestrictedAppCapabilities = { { 0x026e516e, 0xb814, 0x414b, { 0x83, 0xcd, 0x85, 0x6d, 0x6f, 0xef, 0x48, 0x22 } }, 8 };
	static constexpr DevPropKey DevPropKeyDeviceInterfaceSchematicName = { { 0x026e516e, 0xb814, 0x414b, { 0x83, 0xcd, 0x85, 0x6d, 0x6f, 0xef, 0x48, 0x22 } }, 9 };
	static constexpr DevPropKey DevPropKeyDeviceInterfaceClassDefaultInterface = { { 0x14c83a99, 0x0b3f, 0x44b7, { 0xbe, 0x4c, 0xa1, 0x78, 0xd3, 0x99, 0x05, 0x64 } }, 2 };
	static constexpr DevPropKey DevPropKeyDeviceInterfaceClassName = { { 0x14c83a99, 0x0b3f, 0x44b7, { 0xbe, 0x4c, 0xa1, 0x78, 0xd3, 0x99, 0x05, 0x64 } }, 3 };

	// Other well-known keys
	static constexpr DevPropKey DevPropKeyName = { { 0xb725f130, 0x47ef, 0x101a, { 0xa5, 0xf1, 0x02, 0x60, 0x8c, 0x9e, 0xeb, 0xac } }, 10 };
	static constexpr DevPropKey DevPropKeyDrvPkgModel = { { 0xcf73bb51, 0x3abf, 0x44a2, { 0x85, 0xe0, 0x9a, 0x3d, 0xc7, 0xa1, 0x21, 0x32 } }, 2 };
	static constexpr DevPropKey DevPropKeyDrvPkgVendorWebSite = { { 0xcf73bb51, 0x3abf, 0x44a2, { 0x85, 0xe0, 0x9a, 0x3d, 0xc7, 0xa1, 0x21, 0x32 } }, 3 };
	static constexpr DevPropKey DevPropKeyDrvPkgDetailedDescription = { { 0xcf73bb51, 0x3abf, 0x44a2, { 0x85, 0xe0, 0x9a, 0x3d, 0xc7, 0xa1, 0x21, 0x32 } }, 4 };
	static constexpr DevPropKey DevPropKeyDrvPkgDocumentationLink = { { 0xcf73bb51, 0x3abf, 0x44a2, { 0x85, 0xe0, 0x9a, 0x3d, 0xc7, 0xa1, 0x21, 0x32 } }, 5 };
	static constexpr DevPropKey DevPropKeyDrvPkgIcon = { { 0xcf73bb51, 0x3abf, 0x44a2, { 0x85, 0xe0, 0x9a, 0x3d, 0xc7, 0xa1, 0x21, 0x32 } }, 6 };
	static constexpr DevPropKey DevPropKeyDrvPkgBrandingIcon = { { 0xcf73bb51, 0x3abf, 0x44a2, { 0x85, 0xe0, 0x9a, 0x3d, 0xc7, 0xa1, 0x21, 0x32 } }, 7 };
	static constexpr DevPropKey DevPropKeyDevQueryObjectType = { { 0x13673f42, 0xa3d6, 0x49f6, { 0xb4, 0xda, 0xae, 0x46, 0xe0, 0xc5, 0x23, 0x7c } }, 2 };

	// Icon sizing (SetupDiLoadDeviceIcon)
	constexpr int IconSizeSmall = 16;
	constexpr int IconSizeLarge = 32;
	constexpr int IconSizeJumbo = 256;

	// Bluetooth radio device interface (GUID_DEVINTERFACE_BLUETOOTH_RADIO, design doc shared definitions).
	static constexpr GUID DevInterfaceBluetoothRadio = { 0xe38e3ee1, 0x4fe2, 0x4207, { 0x9f, 0x6b, 0x2b, 0x65, 0x21, 0x5f, 0x7a, 0x15 } };
}}}//qor::platform::win

#endif//QOR_PP_H_OS_WINDOWS_COMMON_CONSTANTS