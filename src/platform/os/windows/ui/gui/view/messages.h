// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/messages.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_MESSAGES
#define QOR_PP_H_WINDOWS_GUI_VIEW_MESSAGES

//Message parameter cracking macros
#define LoWord(l) ((unsigned short)(((unsigned long long)(l)) & 0xffff))
#define HiWord(l) ((unsigned short)((((unsigned long long)(l)) >> 16) & 0xffff))
#define LoByte(w) ((unsigned char)(((unsigned long long)(w)) & 0xff))
#define HiByte(w) ((unsigned char)((((unsigned long long)(w)) >> 8) & 0xff))

#define MakeWord(a, b) ((unsigned short)(((unsigned char)(((unsigned long long)(a)) & 0xff)) | ((unsigned short)((unsigned char)(((unsigned long long)(b)) & 0xff))) << 8))
#define MakeLong(a, b) ((long)(((unsigned short)(((unsigned long long)(a)) & 0xffff)) | ((unsigned long)((unsigned short)(((unsigned long long)(b)) & 0xffff))) << 16))

#define GetXLParam(lp) ((int)(short)LoWord(lp))
#define GetYLParam(lp) ((int)(short)HiWord(lp))

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

	static const unsigned short wmNull = 0x0000;
	static const unsigned short wmCreate = 0x0001;
	static const unsigned short wmDestroy = 0x0002;
	static const unsigned short wmMove = 0x0003;
	static const unsigned short wmSize = 0x0005;
	static const unsigned short wmActivate = 0x0006;
	static const unsigned short wmSetFocus = 0x0007;
	static const unsigned short wmKillFocus = 0x0008;
	static const unsigned short wmEnable = 0x000A;
	static const unsigned short wmSetRedraw = 0x000B;
	static const unsigned short wmSetText = 0x000C;
	static const unsigned short wmGetText = 0x000D;
	static const unsigned short wmGetTextLength = 0x000E;
	static const unsigned short wmPaint = 0x000F;
	static const unsigned short wmClose = 0x0010;

#ifndef _WIN32_WCE
	static const unsigned short wmQueryEndSession = 0x0011;
	static const unsigned short wmQueryOpen = 0x0013;
	static const unsigned short wmEndSession = 0x0016;
#endif
	static const unsigned short wmQuit = 0x0012;
	static const unsigned short wmEraseBackground = 0x0014;
	static const unsigned short wmSysColorChange = 0x0015;
	static const unsigned short wmShowWindow = 0x0018;
	static const unsigned short wmWinINIChange = 0x001A;
	static const unsigned short wmDevModeChange = 0x001B;
	static const unsigned short wmActivateApp = 0x001C;
	static const unsigned short wmFontChange = 0x001D;
	static const unsigned short wmTimeChange = 0x001E;
	static const unsigned short wmCancelMode = 0x001F;
	static const unsigned short wmSetCursor = 0x0020;
	static const unsigned short wmMouseActivate = 0x0021;
	static const unsigned short wmChildActivate = 0x0022;
	static const unsigned short wmQueueSync = 0x0023;
	static const unsigned short wmGetMinMaxInfo = 0x0024;

	static const unsigned short wmPaintIcon = 0x0026;
	static const unsigned short wmIconEraseBkgnd = 0x0027;
	static const unsigned short wmNextDlgCtl = 0x0028;
	static const unsigned short wmSpoolerStatus = 0x002A;
	static const unsigned short wmDrawItem = 0x002B;
	static const unsigned short wmMeasureItem = 0x002C;
	static const unsigned short wmDeleteItem = 0x002D;
	static const unsigned short wmVKeyToItem = 0x002E;
	static const unsigned short wmCharToItem = 0x002F;
	static const unsigned short wmSetFont = 0x0030;
	static const unsigned short wmGetFont = 0x0031;
	static const unsigned short wmSetHotKey = 0x0032;
	static const unsigned short wmGetHotKey = 0x0033;
	static const unsigned short wmQueryDragIcon = 0x0037;
	static const unsigned short wmCompareItem = 0x0039;
	static const unsigned short wmGetObject = 0x003D;
	static const unsigned short wmCompacting = 0x0041;
	static const unsigned short wmCommNotify = 0x0044; // no longer suported
	static const unsigned short wmWindowPosChanging = 0x0046;
	static const unsigned short wmWindowPosChanged = 0x0047;
	static const unsigned short wmPower = 0x0048;

	static const unsigned short wmNotify = 0x004E;
	static const unsigned short wmInputLangChangeRequest = 0x0050;
	static const unsigned short wmInputLangChange = 0x0051;
	static const unsigned short wmTCard = 0x0052;
	static const unsigned short wmHelp = 0x0053;
	static const unsigned short wmUserChanged = 0x0054;
	static const unsigned short wmNotifyFormat = 0x0055;
	static const unsigned short wmContextMenu = 0x007B;
	static const unsigned short wmStyleChanging = 0x007C;
	static const unsigned short wmStyleChanged = 0x007D;
	static const unsigned short wmDisplayChange = 0x007E;
	static const unsigned short wmGetIcon = 0x007F;
	static const unsigned short wmSetIcon = 0x0080;
	static const unsigned short wmNCCreate = 0x0081;
	static const unsigned short wmNCDestroy = 0x0082;
	static const unsigned short wmNCCalcSize = 0x0083;
	static const unsigned short wmNCHitTest = 0x0084;
	static const unsigned short wmNCPaint = 0x0085;
	static const unsigned short wmNCActivate = 0x0086;
	static const unsigned short wmGetDlgCode = 0x0087;
#ifndef _WIN32_WCE
	static const unsigned short wmSyncPaint = 0x0088;
#endif
	static const unsigned short wmUAHDestroyWindow = 0x0090;
	static const unsigned short wm93 = 0x0093;
	static const unsigned short wm94 = 0x0094;

	static const unsigned short wmNCMouseMove = 0x00A0;
	static const unsigned short wmNCLButtonDown = 0x00A1;
	static const unsigned short wmNCLButtonUp = 0x00A2;
	static const unsigned short wmNCLButtonDblClk = 0x00A3;
	static const unsigned short wmNCRButtonDown = 0x00A4;
	static const unsigned short wmNCRButtonUp = 0x00A5;
	static const unsigned short wmNCRButtonDblClk = 0x00A6;
	static const unsigned short wmNCMButtonDown = 0x00A7;
	static const unsigned short wmNCMButtonUp = 0x00A8;
	static const unsigned short wmNCMButtonDblClk = 0x00A9;
	static const unsigned short wmNCXButtonDown = 0x00AB;
	static const unsigned short wmNCXButtonUp = 0x00AC;
	static const unsigned short wmNCXButtonDblClk = 0x00AD;
	static const unsigned short wmKeyFirst = 0x0100;
	static const unsigned short wmKeyDown = 0x0100;
	static const unsigned short wmKeyUp = 0x0101;
	static const unsigned short wmChar = 0x0102;
	static const unsigned short wmDeadChar = 0x0103;
	static const unsigned short wmSysKeyDown = 0x0104;
	static const unsigned short wmSysKeyUp = 0x0105;
	static const unsigned short wmSysChar = 0x0106;
	static const unsigned short wmSysDeadChar = 0x0107;
	static const unsigned short wmUniChar = 0x0109;
	static const unsigned short wmIMEStartComposition = 0x010D;
	static const unsigned short wmIMEEndComposition = 0x010E;
	static const unsigned short wmIMEComposition = 0x010F;
	static const unsigned short wmIMEKeyLast = 0x010F;
	static const unsigned short wmInitDialog = 0x0110;
	static const unsigned short wmCommand = 0x0111;
	static const unsigned short wmSysCommand = 0x0112;
	static const unsigned short wmTimer = 0x0113;
	static const unsigned short wmHScroll = 0x0114;
	static const unsigned short wmVScroll = 0x0115;
	static const unsigned short wmInitMenu = 0x0116;
	static const unsigned short wmInitMenuPopup = 0x0117;
	static const unsigned short wmGesture = 0x0119;
	static const unsigned short wmGestureNotify = 0x011A;
	static const unsigned short wmMenuSelect = 0x011F;
	static const unsigned short wmMenuChar = 0x0120;
	static const unsigned short wmEnterIdle = 0x0121;
	static const unsigned short wmMenuRButtonUp = 0x0122;
	static const unsigned short wmMenuDrag = 0x0123;
	static const unsigned short wmMenuGetObject = 0x0124;
	static const unsigned short wmUninitMenuPopup = 0x0125;
	static const unsigned short wmMenuCommand = 0x0126;
	static const unsigned short wmChangeUIState = 0x0127;
	static const unsigned short wmUpdateUIState = 0x0128;
	static const unsigned short wmQueryUIState = 0x0129;
	static const unsigned short wmCtlColorMsgBox = 0x0132;
	static const unsigned short wmCtlColorEdit = 0x0133;
	static const unsigned short wmCtlColorListBox = 0x0134;
	static const unsigned short wmCtlColorBtn = 0x0135;
	static const unsigned short wmCtlColorDlg = 0x0136;
	static const unsigned short wmCtlColorScrollbar = 0x0137;
	static const unsigned short wmCtlColorStatic = 0x0138;
	static const unsigned short wmMouseFirst = 0x0200;
	static const unsigned short wmMouseMove = 0x0200;
	static const unsigned short wmLButtonDown = 0x0201;
	static const unsigned short wmLButtonUp = 0x0202;
	static const unsigned short wmLButtonDblClk = 0x0203;
	static const unsigned short wmRButtonDown = 0x0204;
	static const unsigned short wmRButtonUp = 0x0205;
	static const unsigned short wmRButtonDblClk = 0x0206;
	static const unsigned short wmMButtonDown = 0x0207;
	static const unsigned short wmMButtonUp = 0x0208;
	static const unsigned short wmMButtonDblClk = 0x0209;
	static const unsigned short wmMouseWheel = 0x020A;
	static const unsigned short wmXButtonDown = 0x020B;
	static const unsigned short wmXButtonUp = 0x020C;
	static const unsigned short wmXButtonDblClk = 0x020D;
	static const unsigned short wmMouseHWheel = 0x020E;

#if (_WIN32_WINNT >= 0x0600)
	static const unsigned short wmMouseLast = 0x020E;
#elif (_WIN32_WINNT >= 0x0500)
	static const unsigned short wmMouseLast = 0x020D;
#elif (_WIN32_WINNT >= 0x0400) || (_WIN32_WINDOWS > 0x0400)
	static const unsigned short wmMouseLast = 0x020A;
#else
	static const unsigned short wmMouseLast = 0x0209;
#endif /* (_WIN32_WINNT >= 0x0600) */

	static const unsigned short wmParentNotify = 0x0210;
	static const unsigned short wmEnterMenuLoop = 0x0211;
	static const unsigned short wmExitMenuLoop = 0x0212;
	static const unsigned short wmNextMenu = 0x0213;
	static const unsigned short wmSizing = 0x0214;
	static const unsigned short wmCaptureChanged = 0x0215;
	static const unsigned short wmMoving = 0x0216;

	static const unsigned short wmDeviceChange = 0x0219;
	static const unsigned short wmMDICreate = 0x0220;
	static const unsigned short wmMDIDestroy = 0x0221;
	static const unsigned short wmMDIActivate = 0x0222;
	static const unsigned short wmMDIRestore = 0x0223;
	static const unsigned short wmMDINext = 0x0224;
	static const unsigned short wmMDIMaximize = 0x0225;
	static const unsigned short wmMDITile = 0x0226;
	static const unsigned short wmMDICascade = 0x0227;
	static const unsigned short wmMDIIconArrange = 0x0228;
	static const unsigned short wmMDIGetActive = 0x0229;
	static const unsigned short wmMDISetMenu = 0x0230;
	static const unsigned short wmEnterSizeMove = 0x0231;
	static const unsigned short wmExitSizeMove = 0x0232;
	static const unsigned short wmDropFiles = 0x0233;
	static const unsigned short wmMDIRefreshMenu = 0x0234;
	static const unsigned short wmTouch = 0x0240;
	static const unsigned short wmIMESetContext = 0x0281;
	static const unsigned short wmIMENotify = 0x0282;
	static const unsigned short wmIMEControl = 0x0283;
	static const unsigned short wmIMECompositionFull = 0x0284;
	static const unsigned short wmIMESelect = 0x0285;
	static const unsigned short wmIMEChar = 0x0286;
	static const unsigned short wmIMERequest = 0x0288;
	static const unsigned short wmIMEKeyDown = 0x0290;
	static const unsigned short wmIMEKeyUp = 0x0291;
	static const unsigned short wmMouseHover = 0x02A1;
	static const unsigned short wmMouseLeave = 0x02A3;
	static const unsigned short wmNCMouseHover = 0x02A0;
	static const unsigned short wmNCMouseLeave = 0x02A2;
	static const unsigned short wmWTSessionChange = 0x02B1;
	static const unsigned short wmTabletFirst = 0x02c0;
	static const unsigned short wmTabletLast = 0x02df;
	static const unsigned short wmCut = 0x0300;
	static const unsigned short wmCopy = 0x0301;
	static const unsigned short wmPaste = 0x0302;
	static const unsigned short wmClear = 0x0303;
	static const unsigned short wmUndo = 0x0304;
	static const unsigned short wmRenderFormat = 0x0305;
	static const unsigned short wmRenderAllFormats = 0x0306;
	static const unsigned short wmDestroyClipboard = 0x0307;
	static const unsigned short wmDrawClipboard = 0x0308;
	static const unsigned short wmPaintClipboard = 0x0309;
	static const unsigned short wmVScrollClipboard = 0x030A;
	static const unsigned short wmSizeClipboard = 0x030B;
	static const unsigned short wmAskCBFormatName = 0x030C;
	static const unsigned short wmChangeCBChain = 0x030D;
	static const unsigned short wmHScrollClipboard = 0x030E;
	static const unsigned short wmQueryNewPalette = 0x030F;
	static const unsigned short wmPaletteIsChanging = 0x0310;
	static const unsigned short wmPaletteChanged = 0x0311;
	static const unsigned short wmHotKey = 0x0312;
	static const unsigned short wmPrint = 0x0317;
	static const unsigned short wmPrintClient = 0x0318;
	static const unsigned short wmThemeChanged = 0x031A;
	static const unsigned short wmDWMCompositionChanged = 0x031E;
	static const unsigned short wmDWMNonClientRenderingChanged = 0x031F;
	static const unsigned short wmDWMColorizationColourChanged = 0x0320;
	static const unsigned short wmDWMWindowMaximizedChange = 0x0321;
	static const unsigned short wmDWMSendIconicThumbnail = 0x0323;
	static const unsigned short wmDWMSendIconicLivePreviewBitmap = 0x0326;
	static const unsigned short wmGetTitleBarInfoEx = 0x033F;

	static const unsigned short wmUser = 0x0400;
	static const unsigned short wmApp = 0x8000;

	static const unsigned short wmSetConsoleInfo = wmUser + 201;

    //Window field offsets for GetWindowLong
    static const int gwlWndProc = (-4);
    static const int gwlHInstance = (-6);
    static const int gwlHwndParent = (-8);
    static const int gwlStyle = (-16);
    static const int gwlExStyle = (-20);
    static const int gwlUserData = (-21);
    static const int gwlIDwm = (-12);

    static const unsigned long EndSessionLogOff = 0x80000000;
    static const unsigned long EndSessionCritical = 0x40000000;
    static const unsigned long EndSessionCloseApp = 0x00000001;

    static const int nfrANSI = 1;
    static const int nfrUnicode = 2;

	constexpr unsigned short	scSize         = 0xF000;
	constexpr unsigned short	scMove         = 0xF010;
	constexpr unsigned short	scMinimize     = 0xF020;
	constexpr unsigned short	scMaximize     = 0xF030;
	constexpr unsigned short	scNextWindow   = 0xF040;
	constexpr unsigned short	scPrevWindow   = 0xF050;
	constexpr unsigned short	scClose        = 0xF060;
	constexpr unsigned short	scVScroll      = 0xF070;
	constexpr unsigned short	scHScroll      = 0xF080;
	constexpr unsigned short	scMouseMenu    = 0xF090;
	constexpr unsigned short	scKeyMenu      = 0xF100;
	constexpr unsigned short	scArrange      = 0xF110;
	constexpr unsigned short	scRestore      = 0xF120;
	constexpr unsigned short	scTaskList     = 0xF130;
	constexpr unsigned short	scScreenSave   = 0xF140;
	constexpr unsigned short	scHotKey       = 0xF150;
	constexpr unsigned short	scDefault      = 0xF160;
	constexpr unsigned short	scMonitorPower = 0xF170;
	constexpr unsigned short	scContextHelp  = 0xF180;

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_MESSAGES