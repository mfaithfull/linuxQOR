// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/kernel/kernel32.md

#ifndef QOR_PP_H_OS_WINDOWS_API_KERNEL
#define QOR_PP_H_OS_WINDOWS_API_KERNEL

#if qor_pp_unicode
#	define UNICODE 1
#	define _UNICODE 1
#endif

//U16 - pin the SDK version macros before <Windows.h> is included. The api_layer declarations (kernel32.h,
//gdi.h, shell32.h, user32.h ...) are unconditional, so an unpinned build took its SDK prototype surface
//from sdkddkver.h's defaults and could compile differently per consumer. Pinned to the values the unpinned
//build measured on Windows Kits 10.0.26100: sdkddkver.h:228 _WIN32_WINNT 0x0A00, :249/:251 WINVER =
//_WIN32_WINNT, :238 NTDDI_VERSION = WDK_NTDDI_VERSION = NTDDI_WIN11_GE 0x0A000010. NTDDI must not go below
//that: kernel32.h:169 AllocConsoleWithOptions needs consoleapi.h:38 (NTDDI_VERSION >= NTDDI_WIN11_GE) and
//the pointer-input family needs winuser.h:6672 (NTDDI_VERSION >= NTDDI_WIN10_RS5); pinning NTDDI to the
//0x0A000000 base broke 45/45 user TUs (C2061 PALLOC_CONSOLE_OPTIONS, C3646 POINTER_INPUT_TYPE).
//Each guard keeps an already-pinned consumer (e.g. the winsock2 TUs that include <winsock2.h> before this
//header) from re-defining the same macro and emitting C4005 at /W4.
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#ifndef WINVER
#define WINVER 0x0A00
#endif
#ifndef NTDDI_VERSION
#define NTDDI_VERSION 0x0A000010
#endif
//A consumer that pins a lower floor before this header would silently lose the types the unconditional
//declarations below name, so the floor is asserted rather than assumed.
#if (_WIN32_WINNT < 0x0A00) || (WINVER < 0x0A00) || (NTDDI_VERSION < 0x0A000010)
#error "QOR Windows api_layer requires _WIN32_WINNT/WINVER 0x0A00 and NTDDI_VERSION >= 0x0A000010 (NTDDI_WIN11_GE); pin these before including kernel32.h"
#endif

#include <Windows.h>
#include <synchapi.h>
#undef min
#undef max

//Conditionally bring in extra headers on versions where they are supported
#ifndef __MINGW32__
#if( _WIN32_WINNT >= 0x0600 )
#include <WerAPI.h>
#endif
#endif//__MINGW32__


//Definitions to patch up old versions of Windows headers with the types needed so our interface can remain consistent even if not all of it is operational.
#if( _WIN32_WINNT < 0x0600 )
typedef enum _WER_REGISTER_FILE_TYPE
{
	WerRegFileTypeUserDocument = 1,
	WerRegFileTypeOther = 2,
	WerRegFileTypeMax
} WER_REGISTER_FILE_TYPE;
#endif


#undef CreateEventEx

#define qor_pp_useswinapi( _MODULE, _NAME ) static const Library::DefProc pFunc = reinterpret_cast< Library::DefProc>( Kernel32::GetProcAddress( reinterpret_cast< ::HMODULE >( Kernel32::GetModuleHandle(_TXT(_MODULE)) ), _ATXT(_NAME) ) )
#if ( qor_pp_unicode )
#	define qor_pp_useswinapiAW( _MODULE, _NAME ) qor_pp_useswinapi( _MODULE, _NAME##W )
#else
#	define qor_pp_useswinapiAW( _MODULE, _NAME ) qor_pp_useswinapi( _MODULE, _NAME##A )
#endif

// Variant (I) binding marker for header-inline API entry points - see DECISIONS.md D11. The SDK header supplies the
// definition at compile time, so unlike qor_pp_useswinapi there is no GetProcAddress call and no Library::DefProc to
// hold. The marker expands to nothing; it exists so the audit tool and grep based tooling see one recognisable binding
// marker per wrapper. Pass the bare SDK name, for example qor_pp_usesinlineapi( InitializeThreadpoolEnvironment ).
#define qor_pp_usesinlineapi( _NAME )

namespace qor { namespace win { namespace api {

	// Note: the threadpool callback-environment API - InitializeThreadpoolEnvironment, DestroyThreadpoolEnvironment
	// and the SetThreadpoolCallback family - is exported by NEITHER kernel32.dll NOR ntdll.dll, and that is not an
	// omission waiting to be fixed. The Windows SDK defines the whole family in headers: WinBase.h, under Windows
	// Kits 10 Include 10.0.26100.0 um at lines 7913 to 7983, defines each one as FORCEINLINE VOID over the Tp helpers
	// that winnt.h defines FORCEINLINE from line 25607, and those helpers only assign the TP_CALLBACK_ENVIRON fields
	// declared at winnt.h 25583 to 25601. No DLL contains any of them, so the run-time GetProcAddress binding used
	// by every other kernel32 wrapper can never resolve these names - it returns null and Library::Call throws at
	// run time rather than failing to link. These need the compile-time inline wrapper variant instead: see DECISIONS
	// D10-CORRECTION and D11, plus the matching note in kthreadpool.cpp. The six with a wrapper here use Library::voidInlineCall
	// and the qor_pp_usesinlineapi marker. SetThreadpoolCallbackPriority, gated on _WIN32_WINNT >= _WIN32_WINNT_WIN7, and
	// SetThreadpoolCallbackPersistent, which the SDK defines only inside the DESKTOP WINAPI_FAMILY partition, are declared
	// below but deliberately left unwrapped - wiring a DESKTOP-only entry point into a library that also builds for store
	// configurations is a portability call, and DECISIONS.md D11 records that decision.

	class qor_pp_module_interface(QOR_WINAPI) Kernel32
	{

	public:

		//Error handling functions

		static BOOL Beep(DWORD dwFreq, DWORD dwDuration);
		static USHORT RtlCaptureStackBackTrace(ULONG FramesToSkip, ULONG FramesToCapture, void** BackTrace, PULONG BackTraceHash);
		static void FatalAppExit(UINT uAction, LPCTSTR lpMessageText);
		static DWORD FormatMessage(DWORD dwFlags, LPCVOID lpSource, DWORD dwMessageId, DWORD dwLanguageId, LPTSTR lpBuffer, DWORD nSize, va_list * Arguments);
		static UINT GetErrorMode(void);
		static DWORD GetLastError(void);
		static void* RtlLookupFunctionEntry(ULONGLONG ControlPC, PULONGLONG ImageBase, PUNWIND_HISTORY_TABLE TargetGp);
		static void* RtlPcToFileHeader(void* PcValue, void** BaseOfImage);
		static void RtlUnwind(void* TargetFrame, void* TargetIp, ::PEXCEPTION_RECORD ExceptionRecord, void* ReturnValue);
		static UINT SetErrorMode(UINT uMode);
		static void SetLastError(DWORD dwErrCode);
		static HRESULT WerGetFlags(HANDLE hProcess, PDWORD pdwFlags);
		static HRESULT WerRegisterFile(PCWSTR pwzFile, ::WER_REGISTER_FILE_TYPE regFileType, DWORD dwFlags);
		static HRESULT WerRegisterMemoryBlock(void* pvAddress, DWORD dwSize);
		static HRESULT WerSetFlags(DWORD dwFlags);
		static HRESULT WerUnregisterFile(PCWSTR pwzFilePath);
		static HRESULT WerUnregisterMemoryBlock(void* pvAddress);

		//Heap functions
		static HANDLE GetProcessHeap();
		static DWORD GetProcessHeaps(DWORD NumberOfHeaps, PHANDLE ProcessHeaps);
		DECLSPEC_ALLOCATOR static LPVOID HeapAlloc(HANDLE hHeap, DWORD dwFlags, SIZE_T dwBytes);
		static SIZE_T HeapCompact(HANDLE hHeap, DWORD dwFlags);
		static HANDLE HeapCreate(DWORD flOptions, SIZE_T dwInitialSize, SIZE_T dwMaximumSize);
		static BOOL HeapDestroy(HANDLE hHeap);
		static BOOL HeapFree(HANDLE hHeap, DWORD dwFlags, _Frees_ptr_opt_ LPVOID lpMem);
		static BOOL HeapLock(HANDLE hHeap);
		static BOOL HeapQueryInformation(HANDLE HeapHandle, HEAP_INFORMATION_CLASS HeapInformationClass, PVOID HeapInformation, SIZE_T HeapInformationLength, PSIZE_T ReturnLength);
		DECLSPEC_ALLOCATOR static LPVOID HeapReAlloc(HANDLE hHeap, DWORD dwFlags, _Frees_ptr_opt_ LPVOID lpMem, SIZE_T dwBytes);
		static BOOL HeapSetInformation(HANDLE HeapHandle, HEAP_INFORMATION_CLASS HeapInformationClass, PVOID HeapInformation, SIZE_T HeapInformationLength);
		static SIZE_T HeapSize(HANDLE hHeap, DWORD dwFlags, LPCVOID lpMem);
		static BOOL HeapUnlock(HANDLE hHeap);
		static BOOL HeapValidate(HANDLE hHeap, DWORD dwFlags, LPCVOID lpMem);
		static BOOL HeapWalk(HANDLE hHeap, LPPROCESS_HEAP_ENTRY lpEntry);

		//Dynamic Link Library functions
		static BOOL DisableThreadLibraryCalls(HMODULE hModule);
		static BOOL FreeLibrary(HMODULE hModule);
		static VOID FreeLibraryAndExitThread(HMODULE hModule, DWORD dwExitCode);
		static DWORD GetModuleFileName(HMODULE hModule, LPTSTR lpFilename, DWORD nSize);
		static HMODULE GetModuleHandle(LPCTSTR lpModuleName);
		static FARPROC GetProcAddress(HMODULE hModule, LPCSTR lpProcName);
		static HMODULE LoadLibrary(LPCTSTR lpFileName);
		static HMODULE LoadLibraryEx(LPCTSTR lpFileName, HANDLE hFile, DWORD dwFlags);
		static BOOL GetModuleHandleEx(DWORD dwFlags, LPCTSTR lpModuleName, HMODULE * phModule);
		static DWORD GetDllDirectory(DWORD nBufferLength, LPTSTR lpBuffer);
		static BOOL SetDllDirectory(LPCTSTR lpPathName);

		//Handle Functions
		static BOOL CloseHandle(HANDLE hObject);
		static BOOL DuplicateHandle(HANDLE hSourceProcessHandle, HANDLE hSourceHandle, HANDLE hTargetProcessHandle, LPHANDLE lpTargetHandle, DWORD dwDesiredAccess, BOOL bInheritHandle, DWORD dwOptions);
		static BOOL GetHandleInformation(HANDLE hObject, LPDWORD lpdwFlags);
		static BOOL SetHandleInformation(HANDLE hObject, DWORD dwMask, DWORD dwFlags);

		//Console functions

		static BOOL AddConsoleAlias(LPTSTR Source, LPTSTR Target, LPTSTR ExeName);
		static BOOL AllocConsole(void);
		static HRESULT AllocConsoleWithOptions( PALLOC_CONSOLE_OPTIONS allocOptions, PALLOC_CONSOLE_RESULT result);
		static BOOL AttachConsole(DWORD dwProcessId);
		static void ClosePseudoConsole(HPCON hPC);
		static HANDLE CreateConsoleScreenBuffer(DWORD dwDesiredAccess, DWORD dwShareMode, const ::SECURITY_ATTRIBUTES * lpSecurityAttributes, DWORD dwFlags, void* lpScreenBufferData);
		static HRESULT CreatePseudoConsole(COORD size, HANDLE hInput, HANDLE hOutput, DWORD dwFlags, HPCON* phPC);
		static BOOL FillConsoleOutputAttribute(HANDLE hConsoleOutput, WORD wAttribute, DWORD nLength, ::COORD dwWriteCoord, LPDWORD lpNumberOfAttrsWritten);
		static BOOL FillConsoleOutputCharacter(HANDLE hConsoleOutput, TCHAR cCharacter, DWORD nLength, ::COORD dwWriteCoord, LPDWORD lpNumberOfCharsWritten);
		static BOOL FlushConsoleInputBuffer(HANDLE hConsoleInput);
		static BOOL FreeConsole(void);
		static BOOL GenerateConsoleCtrlEvent(DWORD dwCtrlEvent, DWORD dwProcessGroupId);
		static DWORD GetConsoleAlias(LPTSTR lpSource, LPTSTR lpTargetBuffer, DWORD TargetBufferLength, LPTSTR lpExeName);
		static DWORD GetConsoleAliases(LPTSTR lpAliasBuffer, DWORD AliasBufferLength, LPTSTR lpExeName);
		static DWORD GetConsoleAliasesLength(LPTSTR lpExeName);
		static DWORD GetConsoleAliasExes(LPTSTR lpExeNameBuffer, DWORD ExeNameBufferLength);
		static DWORD GetConsoleAliasExesLength(VOID);
		static UINT GetConsoleCP(void);
		static BOOL GetConsoleCursorInfo(HANDLE hConsoleOutput, ::PCONSOLE_CURSOR_INFO lpConsoleCursorInfo);
		static BOOL GetConsoleDisplayMode(LPDWORD lpModeFlags);
		static ::COORD GetConsoleFontSize(HANDLE hConsoleOutput, DWORD nFont);
		static BOOL GetConsoleHistoryInfo(::PCONSOLE_HISTORY_INFO lpConsoleHistoryInfo);
		static BOOL GetConsoleMode(HANDLE hConsoleHandle, LPDWORD lpMode);
		static DWORD GetConsoleOriginalTitle(LPTSTR lpConsoleTitle, DWORD nSize);
		static UINT GetConsoleOutputCP(void);
		static DWORD GetConsoleProcessList(LPDWORD lpdwProcessList, DWORD dwProcessCount);
		static BOOL GetConsoleScreenBufferInfo(HANDLE hConsoleOutput, ::PCONSOLE_SCREEN_BUFFER_INFO lpConsoleScreenBufferInfo);
		static BOOL GetConsoleScreenBufferInfoEx(HANDLE hConsoleOutput, ::PCONSOLE_SCREEN_BUFFER_INFOEX lpConsoleScreenBufferInfoEx);
		static BOOL GetConsoleSelectionInfo(::PCONSOLE_SELECTION_INFO lpConsoleSelectionInfo);
		static DWORD GetConsoleTitle(LPTSTR lpConsoleTitle, DWORD nSize);
		static HWND GetConsoleWindow(void);
		static BOOL GetCurrentConsoleFont(HANDLE hConsoleOutput, BOOL bMaximumWindow, ::PCONSOLE_FONT_INFO lpConsoleCurrentFont);
		static BOOL GetCurrentConsoleFontEx(HANDLE hConsoleOutput, BOOL bMaximumWindow, ::PCONSOLE_FONT_INFOEX lpConsoleCurrentFontEx);
		static ::COORD GetLargestConsoleWindowSize(HANDLE hConsoleOutput);
		static BOOL GetNumberOfConsoleInputEvents(HANDLE hConsoleInput, LPDWORD lpcNumberOfEvents);
		static BOOL GetNumberOfConsoleMouseButtons(LPDWORD lpNumberOfMouseButtons);
		static HANDLE GetStdHandle(DWORD nStdHandle);
		static BOOL PeekConsoleInput(HANDLE hConsoleInput, ::PINPUT_RECORD lpBuffer, DWORD nLength, LPDWORD lpNumberOfEventsRead);
		static BOOL ReadConsole(HANDLE hConsoleInput, void* lpBuffer, DWORD nNumberOfCharsToRead, LPDWORD lpNumberOfCharsRead, ::PCONSOLE_READCONSOLE_CONTROL pReadcontrol);
		static BOOL ReadConsoleInput(HANDLE hConsoleInput, ::PINPUT_RECORD lpBuffer, DWORD nLength, LPDWORD lpNumberOfEventsRead);
		static BOOL ReadConsoleInputEx(HANDLE hConsoleInput, ::PINPUT_RECORD lpBuffer, DWORD nLength, LPDWORD lpNumberOfEventsRead, USHORT wFlags);
		static BOOL ReadConsoleOutput(HANDLE hConsoleOutput, ::PCHAR_INFO lpBuffer, ::COORD dwBufferSize, ::COORD dwBufferCoord, ::PSMALL_RECT lpReadRegion);
		static BOOL ReadConsoleOutputAttribute(HANDLE hConsoleOutput, LPWORD lpAttribute, DWORD nLength, ::COORD dwReadCoord, LPDWORD lpNumberOfAttrsRead);
		static BOOL ReadConsoleOutputCharacter(HANDLE hConsoleOutput, LPTSTR lpCharacter, DWORD nLength, ::COORD dwReadCoord, LPDWORD lpNumberOfCharsRead);
		static HRESULT ReleasePseudoConsole(HPCON hPC);
		static HRESULT ResizePseudoConsole(HPCON hPC, COORD size);
		static BOOL ScrollConsoleScreenBuffer(HANDLE hConsoleOutput, const ::SMALL_RECT * lpScrollRectangle, const ::SMALL_RECT * lpClipRectangle, ::COORD dwDestinationOrigin, const ::CHAR_INFO * lpFill);
		static BOOL SetConsoleActiveScreenBuffer(HANDLE hConsoleOutput);
		static BOOL SetConsoleCP(UINT wCodePageID);
		static BOOL SetConsoleCtrlHandler(PHANDLER_ROUTINE HandlerRoutine, BOOL Add);
		static BOOL SetConsoleCursorInfo(HANDLE hConsoleOutput, const ::CONSOLE_CURSOR_INFO * lpConsoleCursorInfo);
		static BOOL SetConsoleCursorPosition(HANDLE hConsoleOutput, ::COORD dwCursorPosition);
		static BOOL SetConsoleMode(HANDLE hConsoleHandle, DWORD dwMode);
		static BOOL SetConsoleDisplayMode(HANDLE hConsoleOutput, DWORD dwFlags, ::PCOORD lpNewScreenBufferDimensions);
		static BOOL SetConsoleHistoryInfo(::PCONSOLE_HISTORY_INFO lpConsoleHistoryInfo);
		static BOOL SetConsoleOutputCP(UINT wCodePageID);
		static BOOL SetConsoleScreenBufferInfoEx(HANDLE hConsoleOutput, ::PCONSOLE_SCREEN_BUFFER_INFOEX lpConsoleScreenBufferInfoEx);
		static BOOL SetConsoleScreenBufferSize(HANDLE hConsoleOutput, ::COORD dwSize);
		static BOOL SetConsoleTextAttribute(HANDLE hConsoleOutput, WORD wAttributes);
		static BOOL SetConsoleTitle(LPCTSTR lpConsoleTitle);
		static BOOL SetConsoleWindowInfo(HANDLE hConsoleOutput, BOOL bAbsolute, const ::SMALL_RECT * lpConsoleWindow);
		static BOOL SetCurrentConsoleFontEx(HANDLE hConsoleOutput, BOOL bMaximumWindow, ::PCONSOLE_FONT_INFOEX lpConsoleCurrentFontEx);
		static BOOL SetStdHandle(DWORD nStdHandle, HANDLE hHandle);
		static BOOL WriteConsoleA(HANDLE hConsoleOutput, const VOID * lpBuffer, DWORD nNumberOfCharsToWrite, LPDWORD lpNumberOfCharsWritten, void* lpReserved);
		static BOOL WriteConsoleW(HANDLE hConsoleOutput, const VOID * lpBuffer, DWORD nNumberOfCharsToWrite, LPDWORD lpNumberOfCharsWritten, void* lpReserved);
		static BOOL WriteConsoleInput(HANDLE hConsoleInput, const ::INPUT_RECORD * lpBuffer, DWORD nLength, LPDWORD lpNumberOfEventsWritten);
		static BOOL WriteConsoleOutput(HANDLE hConsoleOutput, const ::CHAR_INFO * lpBuffer, ::COORD dwBufferSize, ::COORD dwBufferCoord, ::PSMALL_RECT lpWriteRegion);
		static BOOL WriteConsoleOutputAttribute(HANDLE hConsoleOutput, const WORD * lpAttribute, DWORD nLength, ::COORD dwWriteCoord, LPDWORD lpNumberOfAttrsWritten);
		static BOOL WriteConsoleOutputCharacter(HANDLE hConsoleOutput, LPCTSTR lpCharacter, DWORD nLength, ::COORD dwWriteCoord, LPDWORD lpNumberOfCharsWritten);
		static DWORD CtrlRoutine(LPVOID lpParameter);

		//IO
		static BOOL AreFileApisANSI(void);
		static BOOL CheckNameLegalDOS8Dot3A( LPCTSTR lpName, LPSTR lpOemName, DWORD OemNameSize, PBOOL pbNameContainsSpaces, PBOOL pbNameLegal );
		static BOOL CheckNameLegalDOS8Dot3W( LPCTSTR lpName, LPSTR lpOemName, DWORD OemNameSize, PBOOL pbNameContainsSpaces, PBOOL pbNameLegal );
		static BOOL CopyFile( LPCTSTR lpExistingFileName, LPCTSTR lpNewFileName, BOOL bFailIfExists );
		static BOOL CopyFileEx( LPCTSTR lpExistingFileName, LPCTSTR lpNewFileName, ::LPPROGRESS_ROUTINE lpProgressRoutine, void* lpData, LPBOOL pbCancel, DWORD dwCopyFlags );
		static BOOL CopyFileTransacted( LPCTSTR lpExistingFileName, LPCTSTR lpNewFileName, ::LPPROGRESS_ROUTINE lpProgressRoutine, LPVOID lpData, LPBOOL pbCancel, DWORD dwCopyFlags, HANDLE hTransaction );
		static BOOL CreateHardLink( LPCTSTR lpFileName, LPCTSTR lpExistingFileName, ::LPSECURITY_ATTRIBUTES lpSecurityAttributes );
		static BOOL CreateHardLinkTransacted( LPCTSTR lpFileName, LPCTSTR lpExistingFileName, ::LPSECURITY_ATTRIBUTES lpSecurityAttributes, HANDLE hTransaction );
		static BOOL CreateSymbolicLink( LPCTSTR lpSymlinkFileName, LPCTSTR lpTargetFileName, DWORD dwFlags );
		static BOOL CreateSymbolicLinkTransacted( LPCTSTR lpSymlinkFileName, LPCTSTR lpTargetFileName, DWORD dwFlags, HANDLE hTransaction );
		static BOOL DeleteFile( LPCTSTR lpFileName );
		static BOOL DeleteFileTransacted( LPCTSTR lpFileName, HANDLE hTransaction );
		static BOOL GetBinaryType( LPCTSTR lpApplicationName, LPDWORD lpBinaryType );
		static DWORD GetCompressedFileSize( LPCTSTR lpFileName, LPDWORD lpFileSizeHigh );
		static DWORD GetCompressedFileSizeTransacted( LPCTSTR lpFileName, LPDWORD lpFileSizeHigh, HANDLE hTransaction );
		static DWORD GetFileAttributes( LPCTSTR lpFileName );
		static BOOL GetFileAttributesEx( LPCTSTR lpFileName, ::GET_FILEEX_INFO_LEVELS fInfoLevelId, void* lpFileInformation );
		static BOOL GetFileAttributesTransacted( LPCTSTR lpFileName, ::GET_FILEEX_INFO_LEVELS fInfoLevelId, LPVOID lpFileInformation, HANDLE hTransaction );
		static DWORD GetFullPathName( LPCTSTR lpFileName, DWORD nBufferLength, LPTSTR lpBuffer, LPTSTR* lpFilePart );
		static DWORD GetFullPathNameTransacted( LPCTSTR lpFileName, DWORD nBufferLength, LPTSTR lpBuffer, LPTSTR *lpFilePart, HANDLE hTransaction );
		static DWORD GetLongPathName( LPCTSTR lpszShortPath, LPTSTR lpszLongPath, DWORD cchBuffer );
		static DWORD GetLongPathNameTransacted( LPCTSTR lpszShortPath, LPTSTR lpszLongPath, DWORD cchBuffer, HANDLE hTransaction );
		static DWORD GetShortPathName( LPCTSTR lpszLongPath, LPTSTR lpszShortPath, DWORD cchBuffer );
		static UINT GetTempFileName( LPCTSTR lpPathName, LPCTSTR lpPrefixString, UINT uUnique, LPTSTR lpTempFileName );
		static DWORD GetTempPath( DWORD nBufferLength, LPTSTR lpBuffer );
		static BOOL MoveFile( LPCTSTR lpExistingFileName, LPCTSTR lpNewFileName );
		static BOOL MoveFileEx( LPCTSTR lpExistingFileName, LPCTSTR lpNewFileName, DWORD dwFlags );
		static BOOL MoveFileTransacted( LPCTSTR lpExistingFileName, LPCTSTR lpNewFileName, ::LPPROGRESS_ROUTINE lpProgressRoutine, LPVOID lpData, DWORD dwFlags, HANDLE hTransaction );
		static BOOL MoveFileWithProgress( LPCTSTR lpExistingFileName, LPCTSTR lpNewFileName, ::LPPROGRESS_ROUTINE lpProgressRoutine, void* lpData, DWORD dwFlags );
		static BOOL ReplaceFile( LPCTSTR lpReplacedFileName, LPCTSTR lpReplacementFileName, LPCTSTR lpBackupFileName, DWORD dwReplaceFlags, void* lpExclude, LPVOID lpReserved );
		static DWORD SearchPath( LPCTSTR lpPath, LPCTSTR lpFileName, LPCTSTR lpExtension, DWORD nBufferLength, LPTSTR lpBuffer, LPTSTR* lpFilePart );
		static void SetFileApisToANSI(void);
		static void SetFileApisToOEM(void);
		static BOOL SetFileAttributes( LPCTSTR lpFileName, DWORD dwFileAttributes );
		static BOOL SetFileAttributesTransacted( LPCTSTR lpFileName, DWORD dwFileAttributes, HANDLE hTransaction );
		static BOOL Wow64DisableWow64FsRedirection( void** OldValue );
		static BOOLEAN Wow64EnableWow64FsRedirection( BOOLEAN Wow64FsEnableRedirection );
		static BOOL Wow64RevertWow64FsRedirection( void* OldValue );
		static UINT SetHandleCount( UINT uNumber );

		//IO Completion Ports
		static HANDLE CreateIoCompletionPort( HANDLE FileHandle, HANDLE ExistingCompletionPort, ULONG_PTR CompletionKey, DWORD NumberOfConcurrentThreads );
		static BOOL GetQueuedCompletionStatus( HANDLE CompletionPort, LPDWORD lpNumberOfBytes, PULONG_PTR lpCompletionKey, ::LPOVERLAPPED* lpOverlapped, DWORD dwMilliseconds );
		static BOOL GetQueuedCompletionStatusEx( HANDLE CompletionPort, ::LPOVERLAPPED_ENTRY lpCompletionPortEntries, ULONG ulCount, PULONG ulNumEntriesRemoved, DWORD dwMilliseconds, BOOL fAlertable );
		static BOOL PostQueuedCompletionStatus( HANDLE CompletionPort, DWORD dwNumberOfBytesTransferred, ULONG_PTR dwCompletionKey, ::LPOVERLAPPED lpOverlapped );

		static BOOL FindClose( HANDLE hFindFile );
		static HANDLE FindFirstFile( LPCTSTR lpFileName, ::LPWIN32_FIND_DATA lpFindFileData );
		static HANDLE FindFirstFileEx( LPCTSTR lpFileName, ::FINDEX_INFO_LEVELS fInfoLevelId, LPVOID lpFindFileData, ::FINDEX_SEARCH_OPS fSearchOp, void* lpSearchFilter, DWORD dwAdditionalFlags );
		static HANDLE FindFirstFileNameTransactedW( LPCWSTR lpFileName, DWORD dwFlags, LPDWORD StringLength, PWCHAR LinkName, HANDLE hTransaction );
		static HANDLE FindFirstFileNameW( LPCWSTR lpFileName, DWORD dwFlags, LPDWORD StringLength, PWCHAR LinkName );
		static HANDLE FindFirstFileTransacted( LPCTSTR lpFileName, ::FINDEX_INFO_LEVELS fInfoLevelId, LPVOID lpFindFileData, ::FINDEX_SEARCH_OPS fSearchOp, LPVOID lpSearchFilter, DWORD dwAdditionalFlags, HANDLE hTransaction );
		static HANDLE FindFirstStreamTransactedW( LPCWSTR lpFileName, ::STREAM_INFO_LEVELS InfoLevel, LPVOID lpFindStreamData, DWORD dwFlags, HANDLE hTransaction );
		static HANDLE FindFirstStreamW( LPCWSTR lpFileName, ::STREAM_INFO_LEVELS InfoLevel, LPVOID lpFindStreamData, DWORD dwFlags );
		static BOOL FindNextFile( HANDLE hFindFile, ::LPWIN32_FIND_DATA lpFindFileData );
		static BOOL FindNextFileNameW( HANDLE hFindStream, LPDWORD StringLength, PWCHAR LinkName );
		static BOOL FindNextStreamW( HANDLE hFindStream, void* lpFindStreamData );

		//File
		static BOOL CancelIo( HANDLE hFile );
		static BOOL CancelIoEx( HANDLE hFile, ::LPOVERLAPPED lpOverlapped );
		static BOOL CancelSynchronousIo( HANDLE hThread );
		static HANDLE CreateFileA( LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, ::LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile );
		static HANDLE CreateFileW( LPCWSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, ::LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile );
		static HANDLE CreateFileTransacted( LPCTSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, ::LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile, HANDLE hTransaction, PUSHORT pusMiniVersion, void* pExtendedParameter );
		static BOOL FlushFileBuffers( HANDLE hFile );
		static BOOL GetFileBandwidthReservation( HANDLE hFile, LPDWORD lpPeriodMilliseconds, LPDWORD lpBytesPerPeriod, LPBOOL pDiscardable, LPDWORD lpTransferSize, LPDWORD lpNumOutstandingRequests );
		static BOOL GetFileInformationByHandle( HANDLE hFile, ::LPBY_HANDLE_FILE_INFORMATION lpFileInformation );
		static BOOL GetFileInformationByHandleEx( HANDLE hFile, ::FILE_INFO_BY_HANDLE_CLASS FileInformationClass, LPVOID lpFileInformation, DWORD dwBufferSize );
		static DWORD GetFileSize( HANDLE hFile, LPDWORD lpFileSizeHigh );
		static BOOL GetFileSizeEx( HANDLE hFile, PLARGE_INTEGER lpFileSize );
		static DWORD GetFileType( HANDLE hFile );
		static DWORD GetFinalPathNameByHandleT( HANDLE hFile, LPTSTR lpszFilePath, DWORD cchFilePath, DWORD dwFlags );
		static BOOL LockFile( HANDLE hFile, DWORD dwFileOffsetLow, DWORD dwFileOffsetHigh, DWORD nNumberOfBytesToLockLow, DWORD nNumberOfBytesToLockHigh );
		static BOOL LockFileEx( HANDLE hFile, DWORD dwFlags, DWORD dwReserved, DWORD nNumberOfBytesToLockLow, DWORD nNumberOfBytesToLockHigh, ::LPOVERLAPPED lpOverlapped );
		static HFILE OpenFile( LPCSTR lpFileName, ::LPOFSTRUCT lpReOpenBuff, UINT uStyle );
		static HANDLE OpenFileById( HANDLE hFile, ::LPFILE_ID_DESCRIPTOR lpFileID, DWORD dwDesiredAccess, DWORD dwShareMode, ::LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwFlags );
		static BOOL ReadFile( HANDLE hFile, void* lpBuffer, DWORD nNumberOfBytesToRead, LPDWORD lpNumberOfBytesRead, ::LPOVERLAPPED lpOverlapped );
		static BOOL ReadFileEx( HANDLE hFile, void* lpBuffer, DWORD nNumberOfBytesToRead, ::LPOVERLAPPED lpOverlapped, ::LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine );
		static BOOL ReadFileScatter( HANDLE hFile, ::FILE_SEGMENT_ELEMENT aSegmentArray[], DWORD nNumberOfBytesToRead, LPDWORD lpReserved, ::LPOVERLAPPED lpOverlapped );
		static HANDLE ReOpenFile( HANDLE hOriginalFile, DWORD dwDesiredAccess, DWORD dwShareMode, DWORD dwFlags );
		static BOOL SetEndOfFile( HANDLE hFile );
		static BOOL SetFileBandwidthReservation( HANDLE hFile, DWORD nPeriodMilliseconds, DWORD nBytesPerPeriod, BOOL bDiscardable, LPDWORD lpTransferSize, LPDWORD lpNumOutstandingRequests );
		static BOOL SetFileCompletionNotificationModes( HANDLE FileHandle, UCHAR Flags );
		static BOOL SetFileInformationByHandle( HANDLE hFile, ::FILE_INFO_BY_HANDLE_CLASS FileInformationClass, LPVOID lpFileInformation, DWORD dwBufferSize );
		static BOOL SetFileIoOverlappedRange( HANDLE FileHandle, PUCHAR OverlappedRangeStart, ULONG Length );
		static DWORD SetFilePointer( HANDLE hFile, long lDistanceToMove, PLONG lpDistanceToMoveHigh, DWORD dwMoveMethod );
		static BOOL SetFilePointerEx( HANDLE hFile, ::LARGE_INTEGER liDistanceToMove, ::PLARGE_INTEGER lpNewFilePointer, DWORD dwMoveMethod );
		static BOOL SetFileShortNameT( HANDLE hFile, LPCTSTR lpShortName );
		static BOOL SetFileValidData( HANDLE hFile, LONGLONG ValidDataLength );
		static BOOL UnlockFile( HANDLE hFile, DWORD dwFileOffsetLow, DWORD dwFileOffsetHigh, DWORD nNumberOfBytesToUnlockLow, DWORD nNumberOfBytesToUnlockHigh );
		static BOOL UnlockFileEx( HANDLE hFile, DWORD dwReserved, DWORD nNumberOfBytesToUnlockLow, DWORD nNumberOfBytesToUnlockHigh, ::LPOVERLAPPED lpOverlapped );
		static BOOL WriteFile( HANDLE hFile, LPCVOID lpBuffer, DWORD nNumberOfBytesToWrite, LPDWORD lpNumberOfBytesWritten, ::LPOVERLAPPED lpOverlapped );
		static BOOL WriteFileEx( HANDLE hFile, LPCVOID lpBuffer, DWORD nNumberOfBytesToWrite, ::LPOVERLAPPED lpOverlapped, ::LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine );
		static BOOL WriteFileGather( HANDLE hFile, ::FILE_SEGMENT_ELEMENT aSegmentArray[], DWORD nNumberOfBytesToWrite, LPDWORD lpReserved, ::LPOVERLAPPED lpOverlapped );

		//Pipe
		static BOOL CreatePipe(PHANDLE hReadPipe, PHANDLE hWritePipe, LPSECURITY_ATTRIBUTES lpPipeAttributes, DWORD nSize);
		static BOOL CallNamedPipe(LPCTSTR lpNamedPipeName, LPVOID lpInBuffer, DWORD nInBufferSize, LPVOID lpOutBuffer, DWORD nOutBufferSize, LPDWORD lpBytesRead, DWORD nTimeOut);
		static BOOL ConnectNamedPipe(HANDLE hNamedPipe, LPOVERLAPPED lpOverlapped);
		static HANDLE CreateNamedPipe(LPCTSTR lpName, DWORD dwOpenMode, DWORD dwPipeMode, DWORD nMaxInstances, DWORD nOutBufferSize, DWORD nInBufferSize, DWORD nDefaultTimeOut, LPSECURITY_ATTRIBUTES lpSecurityAttributes);
		static BOOL DisconnectNamedPipe(HANDLE hNamedPipe);
		static BOOL GetNamedPipeClientComputerName(HANDLE Pipe, LPTSTR ClientComputerName, ULONG ClientComputerNameLength);
		static BOOL GetNamedPipeClientProcessId(HANDLE Pipe, PULONG ClientProcessId);
		static BOOL GetNamedPipeClientSessionId(HANDLE Pipe, PULONG ClientSessionId);
		static BOOL GetNamedPipeHandleState(HANDLE hNamedPipe, LPDWORD lpState, LPDWORD lpCurInstances, LPDWORD lpMaxCollectionCount, LPDWORD lpCollectDataTimeout, LPTSTR lpUserName, DWORD nMaxUserNameSize);
		static BOOL GetNamedPipeInfo(HANDLE hNamedPipe, LPDWORD lpFlags, LPDWORD lpOutBufferSize, LPDWORD lpInBufferSize, LPDWORD lpMaxInstances);
		static BOOL GetNamedPipeServerProcessId(HANDLE Pipe, PULONG ServerProcessId);
		static BOOL GetNamedPipeServerSessionId(HANDLE Pipe, PULONG ServerSessionId);
		static BOOL ImpersonateNamedPipeClient(HANDLE hNamedPipe);
		static BOOL PeekNamedPipe(HANDLE hNamedPipe, LPVOID lpBuffer, DWORD nBufferSize, LPDWORD lpBytesRead, LPDWORD lpTotalBytesAvail, LPDWORD lpBytesLeftThisMessage);
		static BOOL SetNamedPipeHandleState(HANDLE hNamedPipe, LPDWORD lpMode, LPDWORD lpMaxCollectionCount, LPDWORD lpCollectDataTimeout);
		static BOOL TransactNamedPipe(HANDLE hNamedPipe, LPVOID lpInBuffer, DWORD nInBufferSize, LPVOID lpOutBuffer, DWORD nOutBufferSize, LPDWORD lpBytesRead, LPOVERLAPPED lpOverlapped);
		static BOOL WaitNamedPipe(LPCTSTR lpNamedPipeName, DWORD nTimeOut);

		//ProcessAndThread
		static BOOL AssignProcessToJobObject( HANDLE hJob, HANDLE hProcess );
		static BOOL BindIoCompletionCallback( HANDLE FileHandle, ::LPOVERLAPPED_COMPLETION_ROUTINE Function, ULONG Flags );
		static BOOL CallbackMayRunLong( ::PTP_CALLBACK_INSTANCE pci );
		static VOID CancelThreadpoolIo( ::PTP_IO pio );
		static VOID CloseThreadpool( ::PTP_POOL ptpp );
		static VOID CloseThreadpoolCleanupGroup( ::PTP_CLEANUP_GROUP ptpcg );
		static VOID CloseThreadpoolCleanupGroupMembers( ::PTP_CLEANUP_GROUP ptpcg, BOOL fCancelPendingCallbacks, void* pvCleanupContext );
		static VOID CloseThreadpoolIo( ::PTP_IO pio );
		static VOID CloseThreadpoolTimer( ::PTP_TIMER pti );
		static VOID CloseThreadpoolWait( ::PTP_WAIT pwa );
		static VOID CloseThreadpoolWork( ::PTP_WORK pwk );
		static BOOL ConvertFiberToThread(void);
		static void* ConvertThreadToFiber( void* lpParameter );
		static LPVOID ConvertThreadToFiberEx( void* lpParameter, DWORD dwFlags );
		static void* CreateFiber( SIZE_T dwStackSize, ::LPFIBER_START_ROUTINE lpStartAddress, void* lpParameter );
		static void* CreateFiberEx( SIZE_T dwStackCommitSize, SIZE_T dwStackReserveSize, DWORD dwFlags, ::LPFIBER_START_ROUTINE lpStartAddress, void* lpParameter );
		static HANDLE CreateJobObjectT( ::LPSECURITY_ATTRIBUTES lpJobAttributes, LPCTSTR lpName );
		static BOOL CreateProcessT( LPCTSTR lpApplicationName, LPTSTR lpCommandLine, ::LPSECURITY_ATTRIBUTES lpProcessAttributes, ::LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, void* lpEnvironment, LPCTSTR lpCurrentDirectory, ::LPSTARTUPINFO lpStartupInfo, ::LPPROCESS_INFORMATION lpProcessInformation );
		static HANDLE CreateRemoteThread( HANDLE hProcess, ::LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, void* lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId );
		static HANDLE CreateThread( ::LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, ::LPTHREAD_START_ROUTINE lpStartAddress, void* lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId );
		static ::PTP_POOL CreateThreadpool( void* reserved );
		static ::PTP_CLEANUP_GROUP CreateThreadpoolCleanupGroup(void);
		static ::PTP_IO CreateThreadpoolIo( HANDLE fl, ::PTP_WIN32_IO_CALLBACK pfnio, void* pv, ::PTP_CALLBACK_ENVIRON pcbe );
		static ::PTP_TIMER CreateThreadpoolTimer( ::PTP_TIMER_CALLBACK pfnti, void* pv, ::PTP_CALLBACK_ENVIRON pcbe );
		static ::PTP_WAIT CreateThreadpoolWait( ::PTP_WAIT_CALLBACK pfnwa, void* pv, ::PTP_CALLBACK_ENVIRON pcbe );
		static ::PTP_WORK CreateThreadpoolWork( ::PTP_WORK_CALLBACK pfnwk, void* pv, ::PTP_CALLBACK_ENVIRON pcbe );
		static VOID DeleteFiber( void* lpFiber );
		static VOID DeleteProcThreadAttributeList( ::LPPROC_THREAD_ATTRIBUTE_LIST lpAttributeList );
		static VOID DisassociateCurrentThreadFromCallback( ::PTP_CALLBACK_INSTANCE pci );
		static VOID ExitProcess( UINT uExitCode );
		static VOID ExitThread( DWORD dwExitCode );
		static DWORD FlsAlloc( ::PFLS_CALLBACK_FUNCTION lpCallback );
		static BOOL FlsFree( DWORD dwFlsIndex );
		static void* FlsGetValue( DWORD dwFlsIndex );
		static BOOL FlsSetValue( DWORD dwFlsIndex, void* lpFlsData );
		static VOID FlushProcessWriteBuffers(void);
		static BOOL FreeEnvironmentStringsA( LPSTR lpszEnvironmentBlock );
		static BOOL FreeEnvironmentStringsW( LPWSTR lpszEnvironmentBlock );
		static VOID FreeLibraryWhenCallbackReturns( ::PTP_CALLBACK_INSTANCE pci, HMODULE mod );
		static LPTSTR GetCommandLineT(void);
		static HANDLE GetCurrentProcess(void);
		static DWORD GetCurrentProcessId(void);
		static DWORD GetCurrentProcessorNumber(void);
		static HANDLE GetCurrentThread(void);
		static DWORD GetCurrentThreadId(void);
		static LPVOID GetEnvironmentStringsA(void);
		static LPVOID GetEnvironmentStringsW(void);
		static DWORD GetEnvironmentVariableT(LPCTSTR lpName, LPTSTR lpBuffer, DWORD nSize );
		static BOOL GetExitCodeProcess( HANDLE hProcess, LPDWORD lpExitCode );
		static BOOL GetExitCodeThread( HANDLE hThread, LPDWORD lpExitCode );
		static BOOL GetLogicalProcessorInformation( ::PSYSTEM_LOGICAL_PROCESSOR_INFORMATION Buffer, PDWORD ReturnLength );
		static BOOL GetNumaAvailableMemoryNode( UCHAR Node, PULONGLONG AvailableBytes );
		static BOOL GetNumaHighestNodeNumber( PULONG HighestNodeNumber );
		static BOOL GetNumaNodeProcessorMask( UCHAR Node, PULONGLONG ProcessorMask );
		static BOOL GetNumaProcessorNode( UCHAR Processor, PUCHAR NodeNumber );
		static BOOL GetNumaProximityNode( ULONG ProximityId, PUCHAR NodeNumber );
		static DWORD GetPriorityClass( HANDLE hProcess );
		static BOOL GetProcessAffinityMask( HANDLE hProcess, PDWORD_PTR lpProcessAffinityMask, PDWORD_PTR lpSystemAffinityMask );
		static BOOL GetProcessHandleCount( HANDLE hProcess, PDWORD pdwHandleCount );
		static DWORD GetProcessId( HANDLE Process );
		static DWORD GetProcessIdOfThread( HANDLE Thread );
		static BOOL GetProcessIoCounters( HANDLE hProcess, ::PIO_COUNTERS lpIoCounters );
		static BOOL GetProcessPriorityBoost( HANDLE hProcess, PBOOL pDisablePriorityBoost );
		static BOOL GetProcessShutdownParameters( LPDWORD lpdwLevel, LPDWORD lpdwFlags );
		static BOOL GetProcessTimes( HANDLE hProcess, ::LPFILETIME lpCreationTime, ::LPFILETIME lpExitTime, ::LPFILETIME lpKernelTime, ::LPFILETIME lpUserTime );
		static DWORD GetProcessVersion( DWORD ProcessId );
		static BOOL GetProcessWorkingSetSize( HANDLE hProcess, PSIZE_T lpMinimumWorkingSetSize, PSIZE_T lpMaximumWorkingSetSize );
		static BOOL GetProcessWorkingSetSizeEx( HANDLE hProcess, PSIZE_T lpMinimumWorkingSetSize, PSIZE_T lpMaximumWorkingSetSize, PDWORD Flags );
		static VOID GetStartupInfoT( LPSTARTUPINFO pStartupInfo );
		static DWORD GetThreadId( HANDLE Thread );
		static BOOL GetThreadIOPendingFlag( HANDLE hThread, PBOOL lpIOIsPending );
		static int GetThreadPriority( HANDLE hThread );
		static BOOL GetThreadPriorityBoost( HANDLE hThread, PBOOL pDisablePriorityBoost );
		static BOOL GetThreadTimes( HANDLE hThread, ::LPFILETIME lpCreationTime, ::LPFILETIME lpExitTime, ::LPFILETIME lpKernelTime, ::LPFILETIME lpUserTime );
		static BOOL InitializeProcThreadAttributeList( ::LPPROC_THREAD_ATTRIBUTE_LIST lpAttributeList, DWORD dwAttributeCount, DWORD dwFlags, PSIZE_T lpSize );
		// header-inline API - defined FORCEINLINE in WinBase.h with no DLL export - wrapper must use the compile-time inline variant, see DECISIONS.md D11
		static VOID InitializeThreadpoolEnvironment( ::PTP_CALLBACK_ENVIRON pcbe );
		// header-inline API - defined FORCEINLINE in WinBase.h with no DLL export - wrapper must use the compile-time inline variant, see DECISIONS.md D11
		static VOID DestroyThreadpoolEnvironment( ::PTP_CALLBACK_ENVIRON pcbe );
		static BOOL IsProcessInJob( HANDLE ProcessHandle, HANDLE JobHandle, PBOOL Result );
		static BOOL IsThreadAFiber(void);
		static BOOL IsThreadpoolTimerSet( ::PTP_TIMER pti );
		static BOOL IsWow64Process( HANDLE hProcess, PBOOL Wow64Process );
		static VOID LeaveCriticalSectionWhenCallbackReturns( ::PTP_CALLBACK_INSTANCE pci, ::PCRITICAL_SECTION pcs );
		static BOOL NeedCurrentDirectoryForExePathT( LPCTSTR ExeName );
		static HANDLE OpenJobObjectT( DWORD dwDesiredAccess, BOOL bInheritHandles, LPCTSTR lpName );
		static HANDLE OpenProcess( DWORD dwDesiredAccess, BOOL bInheritHandle, DWORD dwProcessId );
		static HANDLE OpenThread( DWORD dwDesiredAccess, BOOL bInheritHandle, DWORD dwThreadId );
		static BOOL QueryFullProcessImageNameT( HANDLE hProcess, DWORD dwFlags, LPTSTR lpExeName, PDWORD lpdwSize );
		static BOOL QueryIdleProcessorCycleTime( PULONG BufferLength, PULONG64 ProcessorIdleCycleTime );
		static BOOL QueryInformationJobObject( HANDLE hJob, ::JOBOBJECTINFOCLASS JobObjectInfoClass, void* lpJobObjectInfo, DWORD cbJobObjectInfoLength, LPDWORD lpReturnLength );
		static BOOL QueryProcessAffinityUpdateMode( HANDLE ProcessHandle, LPDWORD lpdwFlags );
		static BOOL QueryProcessCycleTime( HANDLE ProcessHandle, PULONG64 CycleTime );
		static BOOL QueryThreadCycleTime( HANDLE ThreadHandle, PULONG64 CycleTime );
		static BOOL QueueUserWorkItem( LPTHREAD_START_ROUTINE Function, void* Context, ULONG Flags );
		static VOID ReleaseMutexWhenCallbackReturns( ::PTP_CALLBACK_INSTANCE pci, HANDLE mut );
		static VOID ReleaseSemaphoreWhenCallbackReturns( ::PTP_CALLBACK_INSTANCE pci, HANDLE sem, DWORD crel );
		static DWORD ResumeThread( HANDLE hThread );
		static BOOL SetEnvironmentVariableT( LPCTSTR lpName, LPCTSTR lpValue );
		static VOID SetEventWhenCallbackReturns( ::PTP_CALLBACK_INSTANCE pci, HANDLE evt );
		static BOOL SetInformationJobObject( HANDLE hJob, ::JOBOBJECTINFOCLASS JobObjectInfoClass, void* lpJobObjectInfo, DWORD cbJobObjectInfoLength );
		static BOOL SetPriorityClass( HANDLE hProcess, DWORD dwPriorityClass );
		static BOOL SetProcessAffinityMask( HANDLE hProcess, DWORD_PTR dwProcessAffinityMask );
		static BOOL SetProcessAffinityUpdateMode( HANDLE ProcessHandle, DWORD dwFlags );
		static BOOL SetProcessPriorityBoost( HANDLE hProcess, BOOL DisablePriorityBoost );
		static BOOL SetProcessShutdownParameters( DWORD dwLevel, DWORD dwFlags );
		static BOOL SetProcessWorkingSetSize( HANDLE hProcess, SIZE_T dwMinimumWorkingSetSize, SIZE_T dwMaximumWorkingSetSize );
		static BOOL SetProcessWorkingSetSizeEx( HANDLE hProcess, SIZE_T dwMinimumWorkingSetSize, SIZE_T dwMaximumWorkingSetSize, DWORD Flags );
		static DWORD_PTR SetThreadAffinityMask( HANDLE hThread, DWORD_PTR dwThreadAffinityMask );
		static DWORD SetThreadIdealProcessor( HANDLE hThread, DWORD dwIdealProcessor );
		// header-inline API - defined FORCEINLINE in WinBase.h with no DLL export - wrapper must use the compile-time inline variant, see DECISIONS.md D11
		static VOID SetThreadpoolCallbackCleanupGroup( ::PTP_CALLBACK_ENVIRON pcbe, ::PTP_CLEANUP_GROUP ptpcg, ::PTP_CLEANUP_GROUP_CANCEL_CALLBACK pfng );
		// header-inline API - defined FORCEINLINE in WinBase.h with no DLL export - wrapper must use the compile-time inline variant, see DECISIONS.md D11
		static VOID SetThreadpoolCallbackLibrary( ::PTP_CALLBACK_ENVIRON pcbe, void* mod );
		// header-inline API - defined FORCEINLINE in WinBase.h inside the DESKTOP WINAPI_FAMILY partition only, with no DLL export - declared here but not wrapped, see DECISIONS.md D11
		static VOID SetThreadpoolCallbackPersistent( ::PTP_CALLBACK_ENVIRON pcbe );

		// header-inline API - defined FORCEINLINE in WinBase.h with no DLL export - wrapper must use the compile-time inline variant, see DECISIONS.md D11
		static VOID SetThreadpoolCallbackPool( ::PTP_CALLBACK_ENVIRON pcbe, ::PTP_POOL ptpp );
		// header-inline API - defined FORCEINLINE in WinBase.h gated on _WIN32_WINNT >= _WIN32_WINNT_WIN7, with no DLL export - declared here but not wrapped, see DECISIONS.md D11
		static VOID SetThreadpoolCallbackPriority( ::PTP_CALLBACK_ENVIRON pcbe, ::TP_CALLBACK_PRIORITY Priority );

		// header-inline API - defined FORCEINLINE in WinBase.h with no DLL export - wrapper must use the compile-time inline variant, see DECISIONS.md D11
		static VOID SetThreadpoolCallbackRunsLong( ::PTP_CALLBACK_ENVIRON pcbe );
		static VOID SetThreadpoolThreadMaximum( ::PTP_POOL ptpp, DWORD cthrdMost );
		static BOOL SetThreadpoolThreadMinimum( ::PTP_POOL ptpp, DWORD cthrdMic );
		static VOID SetThreadpoolTimer( ::PTP_TIMER pti, ::PFILETIME pftDueTime, DWORD msPeriod, DWORD msWindowLength );
		static VOID SetThreadpoolWait( ::PTP_WAIT pwa, HANDLE h, ::PFILETIME pftTimeout );
		static BOOL SetThreadPriority( HANDLE hThread, int nPriority );
		static BOOL SetThreadPriorityBoost( HANDLE hThread, BOOL bDisablePriorityBoost );
		static BOOL SetThreadStackGuarantee( PULONG StackSizeInBytes );
		static VOID Sleep( DWORD dwMilliseconds );
		static DWORD SleepEx( DWORD dwMilliseconds, BOOL bAlertable );
		static VOID StartThreadpoolIo( ::PTP_IO pio );
		static VOID SubmitThreadpoolWork( ::PTP_WORK pwk );
		static DWORD SuspendThread( HANDLE hThread );
		static VOID SwitchToFiber( void* lpFiber );
		static BOOL SwitchToThread(void);
		static BOOL TerminateJobObject( HANDLE hJob, UINT uExitCode );
		static BOOL TerminateProcess( HANDLE hProcess, UINT uExitCode );
		static BOOL TerminateThread( HANDLE hThread,  DWORD dwExitCode );
		static DWORD TlsAlloc(void);
		static BOOL TlsFree( DWORD dwTlsIndex );
		static void* TlsGetValue( DWORD dwTlsIndex );
		static BOOL TlsSetValue( DWORD dwTlsIndex, void* lpTlsValue );
		static BOOL TrySubmitThreadpoolCallback( ::PTP_SIMPLE_CALLBACK pfns, void* pv, ::PTP_CALLBACK_ENVIRON pcbe );
		static BOOL UpdateProcThreadAttribute( ::LPPROC_THREAD_ATTRIBUTE_LIST lpAttributeList, DWORD dwFlags, DWORD_PTR Attribute, void* lpValue, SIZE_T cbSize, void* lpPreviousValue, PSIZE_T lpReturnSize );
		static void WaitForThreadpoolIoCallbacks( ::PTP_IO pio, BOOL fCancelPendingCallbacks );
		static void WaitForThreadpoolTimerCallbacks( ::PTP_TIMER pti, BOOL fCancelPendingCallbacks );
		static void WaitForThreadpoolWaitCallbacks( ::PTP_WAIT pwa, BOOL fCancelPendingCallbacks );
		static void WaitForThreadpoolWorkCallbacks( ::PTP_WORK pwk, BOOL fCancelPendingCallbacks );
		static UINT WinExec( LPCSTR lpCmdLine, UINT uCmdShow );
		static DWORD Wow64SuspendThread( HANDLE hThread );
		static DWORD LoadModule( LPCSTR lpModuleName, void* lpParameterBlock );

		//Sync API
		static DWORD WaitForMultipleObjectsEx(DWORD nCount, const void** lpHandles, BOOL bWaitAll, DWORD dwMilliseconds, BOOL bAlertable);
		static HANDLE CreateEventEx(LPSECURITY_ATTRIBUTES lpEventAttributes, LPCWSTR lpName, DWORD dwFlags, DWORD dwDesiredAccess);

/*TODO: remaining syncapi.h functions from Kernel32.dll
AcquireSRWLockExclusive

Acquires a slim reader/writer (SRW) lock in exclusive mode.
AcquireSRWLockShared

Acquires a slim reader/writer (SRW) lock in shared mode.
CancelWaitableTimer

Sets the specified waitable timer to the inactive state.
CreateEventA

Creates or opens a named or unnamed event object and returns a handle to the object. (Unicode)
CreateEventW

Creates or opens a named or unnamed event object. (Unicode)
CreateMutexA

Creates or opens a named or unnamed mutex object. (ANSI)
CreateMutexExA

Creates or opens a named or unnamed mutex object and returns a handle to the object. (ANSI)
CreateMutexExW

Creates or opens a named or unnamed mutex object and returns a handle to the object. (Unicode)
CreateMutexW

Creates or opens a named or unnamed mutex object. (Unicode)
CreateSemaphoreExW

Creates or opens a named or unnamed semaphore object and returns a handle to the object. (CreateSemaphoreExW)
CreateSemaphoreW

Creates or opens a named or unnamed semaphore object. (CreateSemaphoreW)
CreateWaitableTimerExW

Creates or opens a waitable timer object and returns a handle to the object.
CreateWaitableTimerW

Creates or opens a waitable timer object.
DeleteCriticalSection

Releases all resources used by an unowned critical section object.
DeleteSynchronizationBarrier

Deletes a synchronization barrier.
EnterCriticalSection

Waits for ownership of the specified critical section object. The function returns when the calling thread is granted ownership.
EnterSynchronizationBarrier

Causes the calling thread to wait at a synchronization barrier until the maximum number of threads have entered the barrier.
InitializeConditionVariable

Initializes a condition variable.
InitializeCriticalSection

Initializes a critical section object.
InitializeCriticalSectionAndSpinCount

Initializes a critical section object and sets the spin count for the critical section.
InitializeCriticalSectionEx

Initializes a critical section object with a spin count and optional flags.
InitializeSRWLock

Initialize a slim reader/writer (SRW) lock.
InitializeSynchronizationBarrier

Initializes a new synchronization barrier.
InitOnceBeginInitialize

Begins one-time initialization.
InitOnceComplete

Completes one-time initialization started with the InitOnceBeginInitialize function.
InitOnceExecuteOnce

Executes the specified function successfully one time. No other threads that specify the same one-time initialization structure can execute the specified function while it is being executed by the current thread.
InitOnceInitialize

Initializes a one-time initialization structure.
LeaveCriticalSection

Releases ownership of the specified critical section object.
OpenEventA

Opens an existing named event object. (ANSI)
OpenEventW

Opens an existing named event object. (Unicode)
OpenMutexW

Opens an existing named mutex object.
OpenSemaphoreW

Opens an existing named semaphore object.
OpenWaitableTimerW

Opens an existing named waitable timer object.
ReleaseMutex

Releases ownership of the specified mutex object.
ReleaseSemaphore

Increases the count of the specified semaphore object by a specified amount.
ReleaseSRWLockExclusive

Releases a slim reader/writer (SRW) lock that was acquired in exclusive mode.
ReleaseSRWLockShared

Releases a slim reader/writer (SRW) lock that was acquired in shared mode.
ResetEvent

Sets the specified event object to the nonsignaled state.
SetCriticalSectionSpinCount

Sets the spin count for the specified critical section.
SetEvent

Sets the specified event object to the signaled state.
SetWaitableTimer

Activates the specified waitable timer. When the due time arrives, the timer is signaled and the thread that set the timer calls the optional completion routine.
SetWaitableTimerEx

Activates the specified waitable timer and provides context information for the timer. When the due time arrives, the timer is signaled and the thread that set the timer calls the optional completion routine.
SignalObjectAndWait

Signals one object and waits on another object as a single operation.
Sleep

Suspends the execution of the current thread until the time-out interval elapses.
SleepConditionVariableCS

Sleeps on the specified condition variable and releases the specified critical section as an atomic operation.
SleepConditionVariableSRW

Sleeps on the specified condition variable and releases the specified lock as an atomic operation.
SleepEx

Suspends the current thread until the specified condition is met.
TryAcquireSRWLockExclusive

Attempts to acquire a slim reader/writer (SRW) lock in exclusive mode. If the call is successful, the calling thread takes ownership of the lock.
TryAcquireSRWLockShared

Attempts to acquire a slim reader/writer (SRW) lock in shared mode. If the call is successful, the calling thread takes ownership of the lock.
TryEnterCriticalSection

Attempts to enter a critical section without blocking. If the call is successful, the calling thread takes ownership of the critical section.
WaitForMultipleObjects

Waits until one or all of the specified objects are in the signaled state, an I/O completion routine or asynchronous procedure call (APC) is queued to the thread, or the time-out interval elapses.
WaitForSingleObject

Waits until the specified object is in the signaled state or the time-out interval elapses.
WaitForSingleObjectEx

Waits until the specified object is in the signaled state, an I/O completion routine or asynchronous procedure call (APC) is queued to the thread, or the time-out interval elapses.
WaitOnAddress

Waits for the value at the specified address to change.
WakeAllConditionVariable

Wake all threads waiting on the specified condition variable.
WakeByAddressAll

Wakes all threads that are waiting for the value of an address to change.
WakeByAddressSingle

Wakes one thread that is waiting for the value of an address to change.
WakeConditionVariable

Wake a single thread waiting on the specified condition variable.*/
		//String
		static int MultiByteToWideChar(unsigned int codePage, unsigned long flags, const char* multiByteString, int countBytesMultiByte, wchar_t* wideString, int countCharsWide);
	};

}}}//qor::win::api

#endif//QOR_PP_H_OS_WINDOWS_API_KERNEL
