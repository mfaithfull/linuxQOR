---
Type: Index
Decisions:
  - D1: Unit of work = one CMake library
    File: ./decisions/D1.md
  - D2: ctags per lib, not global
    File: ./decisions/D2.md
  - D3: Verification = compiler as judge
    File: ./decisions/D3.md
  - D4: now.md re-read every turn
    File: ./decisions/D4.md
  - D5: Duplicate qor_http (http_old) — RESOLVED (user)
    File: ./decisions/D5.md
  - D6: header-only core modules — RESOLVED
    File: ./decisions/D6.md
  - D7: ctags availability — RESOLVED (supersedes earlier hand-index assumption)
    File: ./decisions/D7.md
  - D8: no ctest — RESOLVED (user, 20 Oct 2026)
    File: ./decisions/D8.md
  - D9: performance verification needs a per-parse timer + a noise floor — RESOLVED (22 Oct 2026)
    File: ./decisions/D9.md
  - D10: Threadpool callback-environment API is inlined
    File: ./decisions/D10.md
  - D11: Variant API wrapper for header-inline Windows API entry points - RULE (26 Oct 2026)-IMPLEMENTED: the variant wired in for the six; the two gap declarations added unwrapped (26 Oct 2026)
    File: ./decisions/D11.md
  - D12: the shell32.dll wrapper layer (winqor_api_shell) - 60 stateless wrappers (26 Oct 2026)
    File: ./decisions/D12.md
  - D13: A/W binding spelling for export-bound api_layer wrappers - RULE (29 Oct 2026)
    File: ./decisions/D13.md
  - D14: an exported wrapper with no reachable in-tree caller is not a review finding - POLICY (2 Nov 2026)
    File: ./decisions/D14.md
  - D15: Vthe `Library::Call<>` template-argument spacing split (U14) is closed as a review item - POLICY (3 Nov 2026)
    File: ./decisions/D25.md
  - D16: the T7 dead-include sweep is executed - ACTION (5 Nov 2026)
    File: ./decisions/D16.md
  - D17: Windows support is 64-bit (amd64) only - no 32-bit x86 target - POLICY (5 Nov 2026)
    File: ./decisions/D17.md
  - D18: winqor_api_user's purpose is a full wrapper set over user32.dll's exports - a wrapper's signature mirrors the export - POLICY (5 Nov 2026)addendum (5 Nov 2026) the scope of the "full set" is the documented set, superseded families excluded
    File: ./decisions/D18.md
  - D19: the 6 held-open legacy names are in scope - wrap all of them - POLICY (7 Nov 2026)
    File: ./decisions/D19.md
  - D20: the variadic wrapper shape - `Library::varCall` and one header-inline `wsprintfT` member - POLICY (7 Nov 2026)
    File: ./decisions/D20.md
  - D21: U16 is closed by pinning the SDK version macros in kernel32.h - RULE (7 Nov 2026)
    File: ./decisions/D21.md
  - D22: T1 - add the two Authorization definitions in a new `security.cpp` TU and make them `static` - ACTION (8 Nov 2026)
    File: ./decisions/D22.md
  - D23: T5 - wrap the IME/WINNLS block in `ime.cpp`, make the pair `static`, keep the obsolete member on the interface - ACTION (8 Nov 2026)
    File: ./decisions/D23.md
  - D24: T6 - wrap the "//List Box functions" trio in a new `listbox.cpp` TU and make all three `static` - ACTION (8 Nov 2026)
    File: ./decisions/D24.md
  - D25: T2 - type the Desktop / Window Station callback parameters as the SDK's W spellings - ACTION (8 Nov 2026)
    File: ./decisions/D25.md
  - D26: U4's remaining 86 declared-but-undefined members land as a tranche queue (T9) — POLICY (8 Nov 2026)
    File: ./decisions/D26.md
  - D27: T9 step 9a - wrap the 34 //String functions members in a new strings.cpp TU and make all 34 static - ACTION (9 Nov 2026)
    File: ./decisions/D27.md
  - D28: T9 step 9b - wrap the 7 //Raw Input functions members in a new rawinput.cpp TU and make all 7 static - ACTION (9 Nov 2026)
    File: ./decisions/D28.md
  - D29: T9 step 9c - wrap the 4 //System Information functions members in a new systeminfo.cpp TU and put static on all 4 declarations - ACTION (9 Nov 2026)
    File: ./decisions/D29.md
  - D30: T9 step 9d - wrap the 3 //Button Control functions members in a new buttoncontrol.cpp TU and put static on all 3 declarations - ACTION (9 Nov 2026)
    File: ./decisions/D30.md
  - D31: T9 step 9e - wrap the 2 //Synchronization functions members in a new synchronization.cpp TU, put static on both declarations and move bWaitAll to the SDK's fWaitAll - ACTION (9 Nov 2026)
    File: ./decisions/D31.md
  - D32: T9 step 9f - wrap the 1 //Bitmap functions member in a new bitmap.cpp TU, put static on it and bind qor_pp_useswinapiAW (the bare stem is not exported and the SDK puts a stem switch on it) - ACTION (9 Nov 2026)
    File: ./decisions/D32.md
  - D33: T9 step 9g - wrap the 1 //Printing functions member in a new printing.cpp TU, put static on it and bind qor_pp_useswinapi bare (the bare stem IS the export and the SDK puts no switch on it) - ACTION (9 Nov 2026)
    File: ./decisions/D33.md
  - D34: T9 step 9h - delete the 34-member //Dynamic Data Exchange functions block from user32.h (the family is outside D18's documented set - 0 of the 34 in um\WinUser.h, 27 in um\ddeml.h, 7 in neither, and the 34 `) const;` spellings copy no SDK prototype) - ACTION (9 Nov 2026)
    File: ./decisions/D34.md
  - D35: U7 - swallowing a caught SEH fault to a default return is accepted as-is (serious(...) already resolves it through the caller's handler or terminates before the default value is observed) - POLICY (10 Nov 2026)
    File: ./decisions/D35.md
  - D36: U5 - the run-time binding cached in a function-local `static const` (a failed resolution included) is accepted as by design (the cache is the design; a null binding re-throws on every later call, so the verdict is deterministic and observable) - POLICY (10 Nov 2026)
    File: ./decisions/D36.md
  - D37: U8 - report a null binding through the QOR issue facility instead of `throw(const char*)` - ACTION (10 Nov 2026) - MEASURED: C2712, the tree does not build (62 in the 54-source folder gate, 126 in the 122-source all-libraries gate, 2 new C1003 fatals); U8 NOT closed, the constraint is U29
    File: ./decisions/D37.md
  - D38: U8 - move the null-binding report out of line (`ReportMissingLibraryFunction`) and return the default explicitly: C2712 gone, gates at zero diff, a null pointer never called through - ACTION (10 Nov 2026), CLOSES U8 AND U29
    File: ./decisions/D38.md
  - D39: U10 - the console-internal types are Microsoft-documented (learn.microsoft.com/console consolecontrol; verbatim-identical block, no-import-library note authorises the GetProcAddress binding) - POLICY (10 Nov 2026), CLOSES U10, NO CODE CHANGE
    File: ./decisions/D39.md
  - D40: U17 - rename the 9 A/W-family members declared without the folder's T suffix to SDK stem + T (Option A) - 21 sites in 11 files, binding literals and the #undef block untouched, gates at zero diff, census 600 / 119 / 479 / 0 / 2 - ACTION (10 Nov 2026), CLOSES U17
    File: ./decisions/D40.md
  - D41: U19 - the bypass call-site census lands as doc/winqor_api_user_bypasses.txt (114 sites in 13 files, from a folder-wide census over 3,230 files reading LAYER 466 / INDIRECT 165 / MEMBER 207 / BYPASS 124 raw with 10 shadowed by same-named member declarations) and U19 is closed as cannot be fixed within this library (a bypass call site is another library's source to change; 112 of the 114 rows sit in trees that are not in the build at all) - POLICY (11 Nov 2026), CLOSES U19, NO CODE CHANGE
    File: ./decisions/D41.md
  - D42: U21 - the folder's sections and TUs group members by consumer subsystem, not by the SDK's feature-macro family regions: TU's do not match SDK families exactly by design (a section that over-promises its label, a family split across sections/TUs and an audit-from-one-TU under-count are expected shape; 0 correctness defects; the "not even declared" collateral is discharged by T8 6f/6g and ScrollChildren is prototype-less under D18's scope line) - POLICY (11 Nov 2026), CLOSES U21, NO CODE CHANGE
    File: ./decisions/D42.md
  - D43: U22 - the DeviceContext release route feeds ReleaseDC a NULL HWND (m_hWnd is set only by the two FromWindow factories, so a context built by PerThread::DeviceContextFromHandle releases as ReleaseDC(NULL, hdc) and the DC leaks): U22's deliverable is a note at the Release() member of ui/gui/gdiobjects/devicecontext.cpp, the source where the error actually is, and U22 closes as cannot be fixed within winqor_api_user (the wrapper is a faithful ReleaseDC pass-through; the HWND/DC pairing is wrong at the winqor_gui callers, another library's behaviour change - the U20 rule) - POLICY (11 Nov 2026), CLOSES U22, NO CODE CHANGE (comment-only note, no fact re-verified, no gate run)
    File: ./decisions/D43.md
  - D44: U24 - the one in-tree FlashWindow caller reads its BOOL as a success flag (FlashWindow returns the window's prior active state, not a success flag): fixed by hand in the winqor_gui layer, WindowController::Flash switched to User32::FlashWindowEx with FLASHW_ALL | FLASHW_TIMERNOFG (FLASHW_STOP when invert is false, way-out #3, returns a genuine success BOOL) - a single-point exception to the U20 rule (the rule stays in force elsewhere; U24 is the one gui-side defect the user fixed directly) - POLICY (11 Nov 2026), CLOSES U24 (gui-layer manual fix, no api_user code change, no gate run)
    File: ./decisions/D44.md
  - D45: U26 - the TCHAR width is an include-order property, not a build setting: the deliverable is comment-only notes at the five published winqor_gui mirrors this layer feeds (icon.h IconInfoEx, scrollbarcontroller.h ScrollInfo, windowcontroller.h WindowPlacement, message.h Message, monitor.h MonitorEnumProc + MonitorInfoEx) and U26 closes as cannot be fixed within winqor_api_user (the wrappers are faithful to the exports they bind per D18, the divergence is in another library's published mirror - the U20 rule; the api_layer's own include order stays settled by G1/D13/D21 and no project-wide /DUNICODE was added, so a third-party TU that sees <windows.h> first keeps the narrow spelling - the same residual D21 left unfixed) - POLICY (11 Nov 2026), CLOSES U26, NO CODE CHANGE (6 comment blocks in 5 gui headers, 0 sources touched, no gate run)
    File: ./decisions/D45.md
  - D46: U27 - the STRICT/NO_STRICT arm decides the published (mangled) name of every member whose signature names a STRICT-sensitive SDK type (HOOKPROC and every DECLARE_HANDLE type - 382 of user32.h's 600 member-declaration lines name a handle type other than bare HANDLE, 3 name a STRICT-sensitive callback typedef): the layer publishes the STRICT arm and does not override a consumer's NO_STRICT, so U27 closes as a published-signature policy decision and not a defect in this library (the #undef NO_STRICT at kernel32.h:36 was measured inert for this tree - NO_STRICT defined nowhere and cmake carries no /D or /U, so both gates come out byte-identical and the gate's diff signal is empty - order-dependent for a TU that reads <windows.h> first, and harmful: it converts the unresolved external into C2440 compile errors in a NO_STRICT consumer's own code, since handle inter-conversion is what NO_STRICT buys; the arm-stable retyping is ruled out by D18 and D25) - POLICY (11 Nov 2026), CLOSES U27, NO CODE CHANGE (kernel32.h unchanged, 0 sources touched, no gate run, P6 stays open)
    File: ./decisions/D46.md

  - D47: U20 - the caller-side Cursor/Icon ownership model this layer feeds is wrong at the call sites (own = true on the published Cursor/Icon ctors is a guess about a handle that carries no ownership; four ButtonController sites omit the flag against the sibling StaticController that passes false; WindowFactory hands three temporaries to WindowClass which stores raw handle copies; PrimitiveHandle raises its "may indicate a resource leak" warning on every AddWindowClass call and has no release/reset API): U20's deliverable is a note on each calling layer the item names, which is where the errors actually are, and U20 closes as cannot be fixed within winqor_api_user (each wrapper here is a faithful pass-through of the export it binds; the ownership decision is made in winqor_gui/winqor_wincommon) - the notes also carry the ownership taxonomy the item turns on (a handle is a value not an owner; must release / must never release / ours-but-still-live; the release verb is per family not Close - DestroyCursor, DestroyIcon, DestroyWindow, ReleaseDC, DestroyMenu, DeleteEnhMetaFile, ImageList_Destroy, HeapDestroy, while CloseEnhMetaFile and CloseMetaFile create and ShutdownBlockReasonDestroy destroys nothing, and a violated contract can be absorbed silently by the OS) - POLICY (11 Nov 2026), CLOSES U20, NO CODE CHANGE (9 comment blocks over 8 other-library files, 0 winqor_api_user sources touched, no fact re-verified, no gate run; the rule U20 states keeps its name)
    File: ./decisions/D47.md
  - D48: P6 - the bare-stem ANSI-alias binding trap class (bare export at the same RVA as <stem>A, distinct <stem>W, so a bare binding resolves and runs the ANSI entry point on wide arguments instead of throwing "Missing library function."): its whole population over a fresh dumpbin /exports user32.dll (1014 address rows + 4 forwarded rows = 1018 names) is 7 stems - BroadcastSystemMessage (bare=A 00092270, W 00007240), CallMsgFilter (00088CF0, W 00019740), GetAltTabInfo (000892F0, W 00037C00), GetWindowModuleFileName (00092760, W 0008F4B0), IsDialogMessage (00056890, W 000194D0), RealGetWindowClass (000897B0, W 00029210), TranslateAccelerator (00037650, W 00026DF0) - not the 2 the register knew, and the folder scan finds 7 bindings over the population, all qor_pp_useswinapiAW, 0 bare (accelerator.cpp:55, dialog.cpp:130, hook.cpp:82, message.cpp:108, window.cpp:283/:388/:560), while winuser.h (10.0.26100.0 um) carries the stem->stemW macro for all 7 and user32.h's nine #undefs (:13-21) miss the population, so even a bare spelling emits the W literal in this folder's arm and the trap needs the !UNICODE arm no source here builds - P6 closes as 0 live instances over its measured population, the class staying a third-party !UNICODE hazard (the D21/D45/D46 residual class) - POLICY (11 Nov 2026), CLOSES P6, NO CODE CHANGE (0 sources touched, no gate run, registers/p6-u27.md gained only a head closure line, instruments tmp/_tmp_user32_exports_fresh.txt + tmp/_tmp_p6_shape_census.ps1 -> .txt)
    File: ./decisions/D48.md
  - D49: P4 - the four user32.dll exports that are NTDLL forwarders (DefDlgProcA/W ordinals 1668/1669 -> NTDLL.NtdllDialogWndProc_A/_W, DefWindowProcA/W 1675/1676 -> NTDLL.NtdllDefWindowProc_A/_W): a property of the export table, not a defect this library performs - the four print ordinal + hint and no RVA in the dumpbin text (the standing 1014 + 4 = 1018 census caveat in gotchas/instrument-flags.md) but are named exports and GetProcAddress resolves forwarding transparently; exactly 2 bindings in the folder touch them (dialog.cpp:53 over DefDlgProcT, windowprocedure.cpp:85 over DefWindowProcT), both W spellings, both resolve, 0 touch the A spellings; the U6 default-__cdecl fPtr hazard the entry pointed at is discharged by the U6 fix (library.h Call/voidCall build __stdcall fPtr) and mooted by D17 x64-only - P4 closes as 0 live instances - POLICY (11 Nov 2026), CLOSES P4, NO CODE CHANGE (0 sources touched, no gate run, registers/prescan.md gained only a head closure line)
    File: ./decisions/D49.md
  - D50: U1 - no call-site error handler anywhere in this library: the 29 Oct leave-as-is is reversed for the handler half only - every wrapper call site now constructs `Win32ErrorHandler _;` (597 sites over the 53 wrapper TUs, +53 `../kernel/errorhandler.h` includes, 650 insertions / 0 deletions), so a raised issue is reported with its decoded Windows text (`FormatMessageA` via `GetLastErrorAsString`) before it escalates, while control flow, the exception path and the `IssueHandler<T>` flyer chain stay as they were (the handler `Push`/`Pop`s for the wrapper's extent and returns false for the three error severities, i.e. reports but does not resolve) - CODE CHANGE (53 of 54 sources, 0 headers, `user32.h` unchanged, census invariant 597/597/597/597 with 53/53 TUs carrying the include, per-TU `n/n/n/n`, folder gate 54/54 exit 0 / 0 errors / 0 warnings, all-libraries gate deferred), CLOSES U1 (11 Nov 2026), U2 stays open
    File: ./decisions/D50.md
  - D51: U2 - the return-check half of the settled 29 Oct leave-as-is is opened as an experiment rather than a policy: exactly **1 of the 597** wrapper call sites takes a `CheckReturn` this pass - `ShutdownBlockReasonDestroy` (`user32.h:669`, `systemshutdown.cpp:129-136` after the edit, export ordinal 39D) now builds `CheckReturn< BOOL, BoolCheck >::TType` over its `Library::Call< BOOL, HWND >` - because the decision process settles that site without changing what the wrapper means: return type is `BOOL` not `VOID`, `winuser.h` 10.0.26100.0 `um` `:15939` declares it with 0 SAL return qualifiers but the Microsoft page reserves its false value ("If the call succeeds, the return value is nonzero. If the call fails, the return value is zero", documented failure `ERROR_ACCESS_DENIED` for a wrong-thread call), so the session-27 soundness test ("only sound where the SDK's failure value is not also a legal success value") passes at **every** value, and `BoolCheck` (`returncheck.h:94`, `Test` = `value ? true : false`) already exists so **0 new check classes** were needed; G6 keeps the check live on every call, so a `FALSE` now raises a `continuable` issue that D50's handler at the same site reports with its decoded Windows text instead of being indistinguishable from success, and **0 callers in-tree** reach the stem (D14 published surface) so no in-tree consumer changes - the other **596** sites (0-is-legal counts/positions/handles, answer-shaped `BOOL`, previous-state returns, `WAIT_OBJECT_0`) stay unchecked because a check there would report a legal answer as a failure, so **U2 stays OPEN** - CODE CHANGE (1 of 54 sources, 16 insertions / 1 deletion, 0 binding literal and 0 member declaration moved, `user32.h` unchanged, census `CheckReturn< ` sites 4 -> **5** over 2 -> **3** TUs, standalone `/W4` leg exit 0, folder gate 54/54 exit 0 / 0 errors / 0 warnings, 54/54 objs newer than sources, `cl /EP` keeps the 6 binding literals), 12 Nov 2026
    File: ./decisions/D51.md
  - D52: U2 verdict side - D51's decision process run to exhaustion over all 597 wrapper call sites, each resolved into exactly one of three end states (**checked 352 / unchecked 236 / void 9**, sum 597) and recorded in the table artifact `tmp/_tmp_u2_endpoint_table.csv` with the page's **verbatim** Return value text (`docQuote` filled on 596 of 597 rows, the 1 row with no Learn page decided from the probe line) and the class named from `src/platform/os/windows/api_layer/returncheck.h`: NO CODE CHANGE (0 sources, 0 headers - the table plus `tmp/_tmp_u2_decisions.txt` one-reason-line-per-row is the record), the verdicts being the authority for the code side so a batch edits from a recorded verdict rather than a page re-read at edit time - fetch batches of at most 10 URLs behind one probe item that validates the URLs first, every fetched page re-read `match-cache` at HTTP 200 with `VERDICT fail=0`, the suffixed-twin leg (`nf-winuser-<stem>a`/`...ex`) load-bearing and printed `CORRECTED`; the 236 unchecked are examined, not skipped (answer-shaped BOOL, zero-is-legal counts/positions, NULL-is-legal handles, previous-state returns, sentinels that name an invalid *parameter*), and the arbitrations where the same page shape takes opposite verdicts are recorded (`SendMessage` unchecked vs `SendMessageTimeout` checked, `IsImmersiveProcess` vs `SetProcessRestrictionExemption`, `GetMessage` at `TCheckFailureValue< BOOL, -1 >` because zero is the legal `WM_QUIT` terminator, `RegisterWindowMessage` at `TRangeCheck< UINT, 0xC000, 0xFFFF >`) - POLICY + ARTIFACT (12 Nov 2026), U2 stays OPEN until the gate, audit `tmp/_tmp_u2_folder_audit.ps1` fail=0
    File: ./decisions/D52.md
  - D53: U2 small-TU code region - the **124** sites over the **33 smallest** TUs (U1's `BatchSmallTUs` boundaries, S1-S5 smallest-first, one TU per `Atomic` leaf at most 8 sites) edited from the table's verdict columns: **79 checked / 42 unchecked / 3 void**, of which **5 checked rows were already decided** (`errorhandling.cpp:85`, `processthread.cpp:87`/`:97`/`:115`, `systemshutdown.cpp:134`) and were **not re-edited**, so **74 new `CheckReturn< >` tokens** landed - the class base being the row's `sdkRetType` and never the published spelling (the `LRESULT`/`LPARAM`/`HWND`/`AW` rows are where the two differ), each site comment carrying the row's verbatim `docQuote` and the class name, the 42 unchecked carrying their written reason at the site and the 3 `void` taking no token (`Library::voidCall` shape) - CODE CHANGE (33 of 54 sources, 1 `../returncheck.h` include per TU that needed one, 0 binding literal / member declaration / banner moved, `user32.h` and `returncheck.h` unchanged, per-batch standalone `/W4` legs exit 0 / 0 diags / objs newer, per-TU re-census `tmp/_tmp_u2_code_census.ps1` **fail=0 at every leaf**, folder gate deferred to the close as D50 and D51 did; layer-wide after S5 **79 live sites over 28 of the 33 TUs**, the 5 TUs with 0 checked rows taking none) - CODE CHANGE (12 Nov 2026), U2 stays OPEN
    File: ./decisions/D53.md
  - D54: U2 large-TU code region - the **473** sites over the **20 largest** TUs landed from the table (densest-last within each batch, one slice of at most 10 sites per `Atomic` leaf, caller audit at the call sites before any nonzero-caller row lands because G6 makes a landed check live on every call): **273 checked / 194 unchecked / 6 void** and **0 seeds** here, so all **273 `CheckReturn< >` tokens are new** - L1 90 rows/59 tokens (`mouse` 10/4, `rectangle` 11/5, `scrollbar` 12/7, `icon` 14/13, `touch` 14/12, `windowclass` 14/6, `cursor` 15/12), L2 153/82 (`desktop` 18/15, `clipboard` 20/10, `dpi` 21/6, `dialog` 22/13, `misc` 23/13, `message` 24/10, `painting` 25/15), L3 139/79 (`pointer` 32/28, `keyboard` 34/10, `strings` 34/10, `menu` 39/31), `window.cpp` 86/50 (BOOL 37 + HWND 5 + other 8, the TU reading **50 `CheckReturn<` = its 50 `checked` rows** with one include), `accelerator.cpp` 5/3 (the TU U1's `BatchLargeTUs` boundaries omit - its 5 ownerless rows are given an owner here rather than patched into a sibling batch) - CODE CHANGE (20 of 54 sources, per-batch census `tmp/_tmp_u2_code_census.ps1` fail=0 at every leaf, ledger `tmp/_tmp_u2_ledger_check.ps1` `large owned: tus=20 rows=473 checked=273 / orphan TUs=0`, folder-wide `tmp/_tmp_u2_live_checks.ps1` `tus_with_checks=48 code_sites=352 tus_with_returncheck_include=48` = small 79 + large 273 = the table's 352, 0 headers, 0 binding literals or banners moved, folder gate deferred); instruments corrected inside this region - the per-slice report tag must be `[Math]::Floor($skip/$take)+1` not `[int]` rounding (which wrote `_s8` for slice 3), the site classifier must allow ANSI/Unicode twin headers (`GetWindowModuleFileNameT`) or 4 real definitions read `NO-DEFINITION`, and `MatchLongest` silently rewrote a `## ` heading inside a front matter title when a decision title wrapped - CODE CHANGE (12-13 Nov 2026), U2 stays OPEN until the gate
    File: ./decisions/D54.md
  - D55: U2 **CLOSES** on the gate and the census, not on judgement - the stop condition the root plan's `## Handoff` foot sets ("the gate and the census read 597 sites resolved into the three end states") is met: the dated folder gate (`tmp/_tmp_u2_gate_final.ps1` -> `.txt`, 13 Nov 2026, **VERDICT fail=0**) runs the standing line at `status.md:158-165` (13 flags matched) over the folder's own **54** `.cpp` from a response file built from the disk listing - `w4_standalone` legs for the densest and newest TUs (`window.cpp`, `accelerator.cpp`) exit 0 / 0 diags / obj newer, `ep_binding_literal` proves the expansion keeps the literals (`EP LibraryCall=86 of_which_CheckReturn=50` = source `bindings=86 source CheckReturn=50`, so `window.cpp`'s 50 tokens are live in the preprocessed TU), `dating_54_of_54` reads `srcs=54 rsp=54 objs_missing=0 objs_stale=0 FOLDER_EXIT=0 log_diags=0`, and the census invariants re-read equal (`heads=597 fcontext=597 useswinapi=597 LibraryCall=597 Win32ErrorHandler=597 per-TU fail-lines=0`; `code CheckReturn< sites=352 = table checked rows=352 over tus_with_checks=48`) with `tmp/_tmp_u2_code_census.ps1` `tus=54 fail=0`, `tmp/_tmp_u2_folder_audit.ps1` `rows=597 filled=597 checked=352 unchecked=236 void=9 class-shape violations=0 filled rows with no docQuote=0`, `tmp/_tmp_u2_tree_verify.ps1` `planFiles=65 FAILCOUNT=0` - closing U2 means the **policy is present at every site**, not that every site is checked: 352 carry a named `CheckReturn< >`, 236 carry a written reason tied to their SDK failure value (the 29 Oct "accepted as-is" verdict protects exactly those - a check there reports a legal answer as a failure), 9 are `void`, so the behaviour change is confined to the 352 reserved-value sites and D51's "U2 stays OPEN" is discharged by the pass it opened - GATE + RECORDS (this entry touches **0 sources**; code-only diff for the whole pass: 53 of 54 sources moved, 4,955 insertions / 415 deletions, 0 headers - `user32.h` and `returncheck.h` unchanged, the vocabulary leaf wrote no class because every verdict named an existing one), CLOSES U2, 13 Nov 2026
    File: ./decisions/D55.md
  - D56: Wiki schema - pages whose claim is not falsifiable against a build carry a single-line sentinel judge (`Judges: none - <reason>`), not an invented command - settles the **20** command-less `DecisionPages` entries (D1-D8, D10, D11, D17, D33, D35, D36, D41-D45, D47, measured by `tmp/_tmp_dp_probe.ps1`: 55 of 55 commit anchors green) and the `Concept pages` judges-block in one act; command-bearing pages keep real commands; concept pages use `PageType: concept` (the prose `Type: wiki-concept` would print a stray); no instrument edits, no freshness special case - sentinel pages stay `undated` by design; falsification of a sentinel decision page is its commit anchor - GOVERNANCE, 0 wiki files and 0 instruments touched, 18 Nov 2026
    File: ./decisions/D56.md
  - D57: TlsConfig is a copyable plain-data value object (cert/key PEM path-or-inline, ALPN default http/1.1, min TLS 1.2, VerifyMode None/Peer), constructor-injected by the socket's creator; no OpenSSL type crosses a published header - POLICY (28 Nov 2026), C1/S4
    File: ./decisions/D57.md
  - D58: SecureSocket is a portable decorator over ref_of<Socket> (one OpenSSL implementation for both platforms), never enrolled with an io context - only the inner socket is; publishes Handshake/HandshakeAsync/IsHandshaked/GetNegotiatedProtocol; base Socket::Accept(ioContext, addr) made virtual; accepted sockets built through the type registry (default ctor exists only for the registry's no-arg Construct); per-socket SSL_CTX from the config copy - POLICY (28 Nov 2026), C2/C3/S1/S3
    File: ./decisions/D58.md
  - D59: SecureSocket BIO strategy - socket BIO (BIO_NOCLOSE) for the sync path, memory-BIO pair driven by inner AsyncReceive/AsyncSend for the async path, mode fixed at first use (no mixing sync and async on one socket); TLS failures report as 0x54000000 | SSL_get_error so TLS and socket errors stay distinguishable; close_notify on Shutdown and destruction - POLICY (28 Nov 2026), T1/T2
    File: ./decisions/D59.md
  - D60: OpenSSL 3.x wired ANGLE-style - Windows resolves the DLL package under 3rdparty/openssl/openssl-x64 (vcpkg x64-windows layout, per-config DEBUG/RELEASE hints pre-seeded so Debug links the /MDd-matching debug OpenSSL and imported targets carry the DLLs) through one QorOpenSSL INTERFACE target; Linux uses system libssl-dev under the same target name - POLICY (28 Nov 2026), S2
    File: ./decisions/D60.md
  - D61: Connector integration design - TLS lives at the SocketConnector/NetworkServer socket-ownership boundary (SocketConnector owns/wraps SecureSocket and handshakes; NetworkServer supplies TlsConfig and accepts SecureSocket; SessionPipeline/SocketSource/SocketSink stay unchanged) - POLICY (28 Nov 2026), S5
    File: ./decisions/D61.md
  - D62: HTTPClient facade module home - qor_httpclient at src/components/io/network/clients/http/, linking qor_http + qor_netclient - POLICY (28 Nov 2026)
    File: ./decisions/D62.md
  - D63: HTTPClient API is .NET-style and synchronous only - base-URL ctor, methods return Result; async is a later axis - POLICY (28 Nov 2026)
    File: ./decisions/D63.md
  - D64: HTTPClient connection policy - one connection per instance, keep-alive default for 1.1, reconnect-once on a server-closed socket - POLICY (28 Nov 2026)
    File: ./decisions/D64.md
  - D65: HTTPSink gains a public Reset() that re-arms the parser so one sink reads successive responses - POLICY (28 Nov 2026)
    File: ./decisions/D65.md
  - D66: The dead cpp-httplib port at clients/http is deleted when qor_httpclient lands; its client.h signature set is the verb/overload checklist - POLICY (28 Nov 2026)
    File: ./decisions/D66.md
  - D67: First-pass overload surface is minimal: generic Send + per-verb path/headers/body+contentType/params; form-data/content-providers/progress deferred - POLICY (28 Nov 2026)
    File: ./decisions/D67.md
  - D68: HTTPClient reserves an https seam now (scheme parsed, https rejected with UnsupportedScheme, SecureSocketConnector named as the injection point) but TLS stays deferred - POLICY (28 Nov 2026)
    File: ./decisions/D68.md
  - D69: New code keeps one substantial class per file (header + its .cpp) so future reads stay small - RULE (28 Nov 2026)
    File: ./decisions/D69.md
  - D70: HTTP handler plugins - the IHTTPHandler interface and HTTPHandlerRegistry are published from qor_http at server/handler/; plugin components link qor_http, never the reverse - POLICY (30 Nov 2026), httpplugins P1
    File: ./decisions/D70.md
  - D71: HTTPProtocol owns a ref_of<HTTPHandlerRegistry> and exposes AddHandler/SetFallbackHandler; GetNewRequestFilter() keeps its signature and injects the shared registry into each per-connection HTTPFilter; registration completes before the first accept, registry read-only on the hot path, no locking - POLICY (30 Nov 2026), httpplugins P2
    File: ./decisions/D71.md
  - D72: Handler dispatch - exact path match wins, else longest registered prefix mount at a / boundary; each registration carries a verb set; path matched but verb unregistered -> 405 with Allow built from the mount's verbs; no match -> fallback handler if set else 404; a protocol with no registrations keeps the hardcoded behaviour so existing tests stay green - POLICY (30 Nov 2026), httpplugins P3
    File: ./decisions/D72.md
  - D73: Handler contract - Handle(ref_of<HTTPRequest>, ref_of<HTTPResponse>) fills status/headers/body on the filter's response; handlers never touch the pipeline or the socket; keep-alive, version echo, logging and response generation stay in the filter - POLICY (30 Nov 2026), httpplugins P4
    File: ./decisions/D73.md
  - D74: StaticContentHandler shape - mounted at a URL prefix over a configured root dir; %xx-decoded path; rejects .., backslash and absolute traversal; directory -> index.html; MIME by extension table with application/octet-stream default; 404 on miss; GET only first pass; body served via the response body-source (D76), not a whole-file string read - POLICY (30 Nov 2026), httpplugins P5
    File: ./decisions/D74.md
  - D75: The httpserver example proves the seam twice - registers the component's StaticContentHandler at / over a new webroot/ plus an example-local redirect handler implementing IHTTPHandler (HttpScheme passed in its ctor) that replaces the hardcoded /redirect branch - POLICY (30 Nov 2026), httpplugins P6
    File: ./decisions/D75.md
  - D76: Chunked response bodies - HTTPResponse gains a body-source concept (path + declared size); the response generator emits headers with Content-Length from the declared size then streams the body in budget-sized chunks across re-runs of the already-resumable generator; the filter persists the generator and its context across pumps - POLICY (30 Nov 2026), httpplugins P7
    File: ./decisions/D76.md
  - D77: Multi-pump output - the filter reports pending output and the session pumps until the response is fully written; SocketSource::ReadBytes zero stays EndOfStream (client-read EOS detection unchanged); the chunk budget is the filter's buffer size, configurable on HTTPProtocol before the pipeline is set - POLICY (30 Nov 2026), httpplugins P8
    File: ./decisions/D77.md
  - D78: Build tree rule - build/ holds only generated IDE project files for other environments and is never a CMake build tree; every CMake configure, build and test command uses cmakebuild, reconfigured after any CMakeLists.txt change - POLICY (30 Nov 2026)
    File: ./decisions/D78.md
  - D79: qor_sgml is one configurable markup kernel; XML/HTML are profiles, not separate parsers - POLICY (1 Dec 2026), qor_sgml P1
    File: ./decisions/D79.md
  - D80: The qor_sgml scanner is a mode-driven automaton built from the config, emitting structured tokens - POLICY (1 Dec 2026), qor_sgml P2
    File: ./decisions/D80.md
  - D81: Entity expansion in qor_sgml is lexical: content-level splices into the scanner, parameter entities feed the DTD parser - POLICY (1 Dec 2026), qor_sgml P4
    File: ./decisions/D81.md
  - D82: qor_sgml shares one feature-gated DTD parser with XML; the prolog is a separate phase - POLICY (1 Dec 2026), qor_sgml P5
    File: ./decisions/D82.md
  - D83: Tag inference in qor_sgml is a pluggable module reused for HTML; well-formedness is separated from validation - POLICY (1 Dec 2026), qor_sgml P6
    File: ./decisions/D83.md
  - D84: qor_sgml emits through the same concrete-syntax config it parses with: parse -> model -> emit - POLICY (1 Dec 2026), qor_sgml P7
    File: ./decisions/D84.md
  - D85: Clause 12 link processing (simple link sets / IDLINK) is out of scope for the first qor_sgml effort - DEFERRED (1 Dec 2026), qor_sgml
    File: ./decisions/D85.md
  - D86: qor_sgml lives under src/components/data/formats as a CMake component following the qor_jsondata pattern - POLICY (1 Dec 2026), qor_sgml
    File: ./decisions/D86.md
  - D87: JSON-RPC over TCP messages are self-delimiting JSON values: the qor_jsondata parser completing one value IS the message boundary; no length-prefix or delimiter framing - POLICY (2 Dec 2026), jip-jsonrpc
    File: ./decisions/D87.md
  - D88: The JSON-RPC library stays qor_jip at src/components/protocols/jip: finish the declared-but-never-built target rather than renaming - POLICY (2 Dec 2026), jip-jsonrpc
    File: ./decisions/D88.md
  - D89: First-pass scope: complete the server-side filter (parse/generate/dispatch) and repair the client-side response filter; a JSON-RPC client facade over qor_netclient is a separate future plan - POLICY (2 Dec 2026), jip-jsonrpc
    File: ./decisions/D89.md
  - D90: qor_jip implements full JSON-RPC 2.0: requests, notifications, batch arrays, and the standard error codes -32700/-32600/-32601/-32602/-32603 - POLICY (2 Dec 2026), jip-jsonrpc
    File: ./decisions/D90.md
  - D91: On a JSON parse error qor_jip sends -32700 with id null then closes the connection: self-delimiting framing gives no boundary for a malformed value - POLICY (2 Dec 2026), jip-jsonrpc
    File: ./decisions/D91.md
  - D92: qor_jip handlers signal RPC errors by throwing JipRpcError(code, message); the filter catches it into the error object, any other exception becomes -32603 - POLICY (2 Dec 2026), jip-jsonrpc
    File: ./decisions/D92.md
  - D93: qor_jip validates the request id member: array/object/bool id makes the request invalid, answered -32600 with id null - POLICY (2 Dec 2026), jip-jsonrpc
    File: ./decisions/D93.md
  - D94: qor_html lives at src/components/data/formats/html as a CMake component following the D86 pattern - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D94.md
  - D95: The qor_html DOM owns its tree structure but all contained data lives in the existing sgml model structs so the SGML emitter can serialize the DOM - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D95.md
  - D96: DOMString in qor_html is std::u32string throughout - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D96.md
  - D97: WebIDL attributes in qor_html are member functions, not data members - RULE (4 Dec 2026), html5dom
    File: ./decisions/D97.md
  - D98: qor_html core structural DOM APIs are real over the sgml model storage; behavior/presentation methods are empty first-pass bodies - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D98.md
  - D99: DOM events surface as named qor_signals members on EventTarget; the Event class hierarchy, addEventListener and capture/bubble dispatch are deferred - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D99.md
  - D100: qor_html first-pass scope is the core node model, the full HTML5 element family and the parse entry point; collections, CSS, traversal/selectors and Range/Selection are deferred - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D100.md
  - D101: qor_sgml's document model gains a Doctype node kind: the builder captures <!DOCTYPE> declarations and the emitter re-emits them, so doctypes round-trip - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D101.md
  - D102: qor_html DOM misuse - invalid tree-surgery arguments (non-child reference, cross-document node, null child) throws qor::Serious - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D102.md
  - D103: qor_html parse failure - sgml parse_sgml returning nullopt - throws qor::Serious carrying the sgml Diagnostic message and offset - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D103.md
  - D104: qor_sgml special-cases HTML raw-text elements (script, style, title, textarea) under HTML_PROFILE via a built-in element-declaration table, so their bodies parse and emit raw without a DTD - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D104.md
  - D105: the qor_html element family is enumerated from MDN's current HTML element interface list (~66 interfaces incl. HTMLElement and HTMLUnknownElement); obsolete interfaces (basefont, font, frame, frameset) are excluded - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D105.md
  - D106: trivial HTML*Element reflector classes share one header per element category under html/elements/; only substantial classes get their own file pair - refines D69 for the element family - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D106.md
  - D107: qor_html element classes reflect only non-deprecated IDL attributes; deprecated presentational attributes are not reflected (they still round-trip via sgml storage) - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D107.md
  - D108: qor_html first pass adds no public innerHTML/textContent; element classes needing text access use an internal helper over child Text nodes - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D108.md
  - D109: qor_html DOM event signals are zero-argument member functions; a slot identifies the firing target via SlotBase::sender() - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D109.md
  - D110: qor_html first-pass event signal set is minimal and placed per receiving class: HTMLElement click/focus/blur, form controls input/change, loadable elements load; Document none - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D110.md
  - D111: HTMLElement click()/focus()/blur() become the signal fire points, replacing their empty D98 bodies; other events fire by calling the named signal member - POLICY (4 Dec 2026), html5dom
    File: ./decisions/D111.md
  - D112: qor_css lives at src/components/data/formats/css as a CMake component following the D86 pattern; target qor_css; namespaces qor::data::{model,parser,generator}::css mirror qor_jsondata - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D112.md
  - D113: CSS Syntax Module Level 3 is the normative source for qor_css tokenization, parsing, and serialization; CSSOM shapes the object model only - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D113.md
  - D114: qor_css first-pass scope is stylesheet -> rules (qualified/style rules + generic at-rules) -> declarations (name, value, important); selectors and declaration values are stored as decoded raw text, not component-value lists - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D114.md
  - D115: qor_css model text is std::u32string (D96 precedent); the generator emits ASCII-only output using CSS Syntax escape serialization for non-ASCII code points, so qor_generator's ASCIIChar states suffice - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D115.md
  - D116: qor_css parser mirrors the qor_json parser: qor_parser grammar states over the UnicodeTextFilter code-point stream, tokens.h enum extending eToken, nodes/ adapters building the model; comments are discarded - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D116.md
  - D117: qor_css generator mirrors the qor_json generator states over qor_generator and emits canonical CSS Syntax §9 serialization: minimal whitespace, no pretty-printing, /**/ inserted where the §9 token-adjacency table requires - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D117.md
  - D118: qor_css model classes carry structural operator==; the round-trip gate is model == reparsed_model, the CSS Syntax §9 round-trip property - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D118.md
  - D119: qor_css test app QORTestCSS lives at test/components/formats/css (the repo test/ tree) mirroring QORTestHTML; gate is build and run to exit 0; parse-validation fixtures first, round-trip equality fixtures last - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D119.md
  - D120: qor_css model classes use value-semantics ownership: text and Declarations held by value, owned child rules via std::vector<std::unique_ptr<Rule>>; the json ref_of/polymorphic idiom is not used in the qor_css model; containers are move-only, copy/clone deferred until a fixture needs it - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D120.md
  - D121: qor_css AtRule block content is two vectors (nested rules and declarations); Declaration is a standalone class, not a Rule subtype - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D121.md
  - D122: qor_css parser is two-stage: a CssTokenizerFilter over the code-point stream and the rule grammar over the token stream; the shared ParserSink is untouched, qor_css adds ParserTokenSink over BufferContext<cssTokenValue> - refines D116 - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D122.md
  - D123: cssTokenValue is a POD item (kind, flags, text offset+length) into a tokenizer-owned std::u32string arena; grammar states decode token text through CssTokenContext : BufferContext<cssTokenValue> - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D123.md
  - D124: the qor_css tokenizer is a hand-written state machine inside CssTokenizerFilter (UnicodeTextFilter handler-table precedent), not embedded qor_parser grammar states; §4 reconsume is RejectItem() on the code-point context - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D124.md
  - D125: qor_css parser error recovery is the CSS Syntax drop-rule: on a parse error inside a rule, consume tokens to the top-level ; } or EOF, discard the rule, continue; malformed input yields a model without that rule, not a fatal failure - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D125.md
  - D126: qor_css tokenizer preserves whitespace-token characters in the arena span, so model text keeps inter-token whitespace (model text ≈ source minus comments, escapes decoded); the generator emits model text verbatim and the §9 adjacency rule applies only to hex escapes - refines D123 - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D126.md
  - D127: qor_css generator text states use context-aware passthrough escaping: name code points, safe structural ASCII, and preserved whitespace are emitted verbatim; only characters that would break re-parsing at run level (; { } " ' \, control, non-ASCII, plus ! in value context) are escaped per §5.4; ident slots escape every non-name code point and hex-escape a leading digit - refines D117 - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D127.md
  - D128: the qor_css test pipeline chains UnicodeTextFilter and CssTokenizerFilter with the existing qor_pipeline CopyFilter pass-through element in the element chain (StringSource -> UnicodeTextFilter -> CopyFilter -> CssTokenizerFilter -> ParserTokenSink); no new framework component - refines D122 - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D128.md
  - D129: the qor_css test writer drives the generator through a Push pipeline GeneratorSource<generator::css::_stylesheet> -> StringSink over one shared PODBuffer<byte>, elements wired by hand (no Pipeline(Source&, Sink&) ctor); the ASCII result is widened to std::u32string for re-parsing - refines D119 - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D129.md
  - D130: qor_pipeline CopyFilter memcpy is fixed to use the sink buffer's unit size (pass-through unit counts are equal but widths may differ); prerequisite for the D128 chain - amends D128 - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D130.md
  - D131: the !important flag is detected by the declaration grammar's custom value-run state (trailing ! delim + case-insensitive important ident, stripped from the value text); the tokenizer stays context-free and the importantBang flag bit is dropped from D123 - refines D123, D124 - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D131.md
  - D132: url, function and hash token arena spans include their delimiters (url span = whole url(...) text, function span = name + (, hash span includes #) so concatenated prelude/value text stays structurally faithful and the generator run-mode passthrough emits valid CSS - refines D123, D126 - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D132.md
  - D133: qualified-rule block content is declarations only; a nested rule inside a qualified-rule block is a parse error that triggers D125 drop-rule recovery; at-rule blocks keep the D121 two vectors; CSS Nesting stays deferred - refines D114, D121 - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D133.md
  - D134: the HTML5DomInterfaces effort completes all five D100 deferred interface categories and lifts the D108 exclusion to add public textContent and innerHTML/outerHTML - POLICY (4 Dec 2026), html5dom-interfaces
    File: ./decisions/D134.md
  - D135: collection classes (NodeList, HTMLCollection, NamedNodeMap, DOMTokenList, DOMStringMap) are live views over the sgml storage and identity cache, replacing the D100 snapshot-vector seam - POLICY (4 Dec 2026), html5dom-interfaces
    File: ./decisions/D135.md
  - D136: selector parsing lives in qor_css as a Selectors Level 4 subset AST (model + parser over the existing CssTokenizerFilter token stream); qor_html querySelector/matches match the DOM against that AST - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D136.md
  - D137: qor_css gains exported declaration-list convenience entries (parseDeclarationList / serializeDeclarationList) over the existing _2/declarationlist grammar and _declaration generator states; qor_html CSSStyleDeclaration is a live view over the style attribute through them - POLICY (4 Dec 2026), qor-css
    File: ./decisions/D137.md
  - D138: hybrid event model: per-event-type signal registry on EventTarget; addEventListener/removeEventListener connect/disconnect SlotBase EventListener objects; dispatchEvent fires the type's signal along capture/target/bubble and the handler filters by phase; named D110/D111 members stay as fire points and also run dispatchEvent - amends D99 - POLICY (4 Dec 2026), html5dom-interfaces
    File: ./decisions/D138.md
  - D139: the QorCssDeferredItems effort completes the seven BuildQorCssLibrary deferred categories adjusted for the HTML5DomInterfaces landings - selector work is the L4 completion beyond the D136 subset, CSSOM work is cssRules mutation (CSSStyleDeclaration landed via D137) - POLICY (5 Dec 2026), qor-css
    File: ./decisions/D139.md
  - D140: the qor_css component-value model keeps text canonical (D114/D126 unchanged) and adds typed ComponentValue types, exported parseComponentValues/serializeComponentValues, and lazily-derived typed views over Declaration values and rule preludes - POLICY (5 Dec 2026), qor-css
    File: ./decisions/D140.md
  - D141: per-at-rule semantics land as typed AtRule subclasses for @media, @import, @font-face, @keyframes, @supports; every other at-rule keeps the generic AtRule - POLICY (5 Dec 2026), qor-css
    File: ./decisions/D141.md
  - D142: CSS nesting - QualifiedRule gains a nested-rules vector and the qualified-rule block parses nested rules - amends D133 - POLICY (5 Dec 2026), qor-css
    File: ./decisions/D142.md
  - D143: comment preservation - the tokenizer emits comment tokens, the model stores comments, the generator re-emits them; the round-trip gate now preserves comments - amends D116 - POLICY (5 Dec 2026), qor-css
    File: ./decisions/D143.md
  - D144: Selectors L4 completion is bounded to the AST/parser additions (:where, :matches, :has, :nth-* with of S, the remaining named pseudo-classes) plus the qor_html matcher support for them - POLICY (5 Dec 2026), qor-css
    File: ./decisions/D144.md
  - D145: cssRules mutation - qor_css gains a model mutation API and exported parseStylesheet/serializeStylesheet; qor_html gains CSSStyleSheet and a live Document.styleSheets over <style> elements - POLICY (5 Dec 2026), qor-css
    File: ./decisions/D145.md
  - D146: qor_css error-recovery fidelity is bounded to spec consume-a-rule behavior at top level and in nested blocks, not every CSS Syntax §5.4.4 edge - refines D125 - POLICY (5 Dec 2026), qor-css
    File: ./decisions/D146.md
  - D147: winqor_devices mop-up splits into DriverStore (14), OemMedia (13) and DeviceManager (31); the plan tree's family partition (314 total) supersedes the design's non-additive counts - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D147.md
  - D148: winqor_api_registry wraps RegCloseKey only (close-only minimum); the portable RegKey RAII type in winqor_devices closes HKEY through it - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D148.md
  - D149: winqor_devices links winqor_gui; owner-window parameters take nullable ref_of<Window>::type; the io -> gui direction is accepted - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D149.md
  - D150: the SetupDiLoadDeviceIcon icon-sizing constants land in common/constants.h with the phase-2 vocabulary additions, not deferred - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D150.md
  - D151: winqor_devices unit tests exercise read-path members only; every mutating SetupApi member is compile-verified and never executed - RULE, hard constraint (7 Dec 2026), winqor-devices
    File: ./decisions/D151.md
  - D152: winqor_devices vocabulary pinned - enums carry their explicit SDK values in structures.h (constants.h narrowed to DEVPKEY_* keys + icon sizes); DevPropKey mirrors the SDK ({GUID; ULONG}, not the design's unsigned short Pid); DiskSpaceOperation is a Reserved=0 placeholder with DiskSpaceListFlags separate; design §2 prefixes corrected to the SDK (DIT_->SPDIT_*, IF_->SPINT_/DIODI_/SPRDI_, DS_->none); qor::GUID qualified explicitly - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D152.md
  - D153: constants.h mirrors all 201 devpkey.h keys as constexpr DevPropKey rows (full set, not the device-family subset) and lands the icon sizes IconSizeSmall 16 / IconSizeLarge 32 / IconSizeJumbo 256 - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D153.md
  - D154: VocabAndDeviceInfoList item 4 cut - three family slices over the 28 list-core members (list core 10, element management + custom device property 9, device properties 9); hwndParent wrappers take nullable ref_of<Window>::type and slice 1 lands the winqor_gui link - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D154.md
  - D155: VocabAndDeviceInfoList item 5 cut - four family slices over the 22 interface and reg-key members (interface reads 5, interface mutations 6, interface reg keys 7, device reg keys 4; 17 portable methods); create-reg-key wrappers omit the INF parameters and pass NULL until root-phase 3 - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D155.md
  - D156: VocabAndDeviceInfoList item 6 cut - five family slices over the 36 driver, params, installer and OEM members (driver info list 6, selected device and driver 6, the three install-params families grouped 12, class installer + device install/state 10 whole, OEM 2; 26 portable methods); the two over-cap slices (12, 10) are a recorded deliberate deviation from the D154 cap - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D156.md
  - D157: the three install-params structs (DeviceInstallParams, ClassInstallParams, DriverInstallParams) are mirrored in structures.h as the PortableStructsAndEnums child's fifth Atomic item so the scaffold compiles; DI_FUNCTION passes through as unsigned long; the polymorphic class install-params derived-struct family is out of scope and the class install-params wrappers move raw bytes with a two-pass RequiredSize retry - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D157.md
  - D158: InfFileAndInfLine cut - InfLine is a value mirror of INFCONTEXT (InfContext in structures.h, landed by the phase scaffold, not the vocabulary child); install params take nullable refs (Window, RegKey*, FileQueueProgress) with the PSP_FILE_CALLBACK bridge wired in phase 3; read tests use a synthetic temp-INF fixture; the InfFile-taking create-reg-key overloads close the D155 §2 deferral; the 49 members cut into 4 items (scaffold, parse/readers 25 in four slices, install/source-resolution 24 in three, reg-key overloads) with one recorded over-cap slice (12) - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D158.md
  - D159: QueueAndDiskSpaceList cut - the FileQueueProgress bridge is duplicated as a file-local thunk in filequeue.cpp (the no-SDK-in-headers rule forbids a shared helper header); queue flags and the sub-queue op stay plain unsigned at the boundary (SDK 10.0.26100.0 publishes no constants for either, and the only SPFILEQ_ constants are QUEUESCAN Param2 flags); a portable FileCopyParams mirror of SP_FILE_COPY_PARAMS_W lands in structures.h under the phase scaffold (D157 precedent); the default-callback members fold into CommitWithDefaultProgress (+ the alternate-window overload) and SetupDefaultQueueCallbackA/W stay api_layer-only; the 56 members cut into 3 items (scaffold, FileQueue families 33 in four slices, DiskSpaceList families 23 in three) with the families kept whole and the over-cap slices (8/8/10/9/8) recorded per the D156 §2 mechanism; Duplicate is compile-verified (not on the D151 allow-list) - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D159.md
  - D160: FileLogAndClassImageList cut - the FileLog singleton is hybrid (an explicit static Initialize before the first TheFileLog() call overrides, otherwise the singleton self-initializes once with a default qor_setupapi.log under std::filesystem::temp_directory_path() and flags 0, Shutdown() terminating); the ClassImageList Ex/Destroy members are owned but not re-exposed (D159 §4 precedent); the FileLogInfo enum mirror and the deferred SPFILELOG_OEMFILE enumerator land in structures.h under the phase scaffold; the 15 members cut into 3 Atomic items (scaffold, FileLog families 9 over-cap recorded, ClassImageList families 6); ClassImageList init is the phase's only live test - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D160.md
  - D161: ClassInfoSrcListApiLog cut - the machine-qualified Ex variants fold into an optional machineName parameter on the base wide-only method (reserved parameters dropped); GetINFClass returns an InfClassInfo value ({qor::GUID, std::wstring}) in types.h; SourceList::Query folds SetupQuerySourceList + SetupFreeSourceList into one RAII-in-cpp call; the ApiLog writers are std::format templates whose formatted-writer hop lives in apilog.cpp so no winqor_api header crosses the boundary; the 50 members cut into 4 items (scaffold, ClassInfo families 30 in four Level-2 slices, SourceList 11 over-cap recorded, ApiLog 9 over-cap recorded); the slug abbreviates to ClassInfoSrcListApiLog at 22 chars (the full concatenation is 25, over the cap) - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D161.md
  - D162: DriverStoreOemMediaMgr cut - the icon loaders take out-parameters (LoadClassIcon yields the Icon ref + mini-icon index, LoadDeviceIcon the Icon ref + width/height, both Icon(h, own=false) per D150); the string-out and status-return members fold per the established marshalling precedent (PromptForDisk -> bool + wstring out, the compression-info PWSTR* -> wstring, CopyOEMInf -> wstring return + optional component out, UINT/INT status -> bool with the success predicate read from the SDK docs at edit time); PSP_INF_INFORMATION becomes an InfInformation value descriptor in types.h; OriginalFileInfo and BackupQueueParams mirrors land in structures.h and FileCompressionInfo in types.h under the scaffold; IterateCabinet takes the FileQueueProgress bridge via a duplicated file-local thunk (D159 §1 precedent); the 58 members cut into 4 items (scaffold, DriverStore 14 over-cap recorded, OemMedia 13 over-cap recorded, DeviceManager 31 in seven Level-2 family slices); every member compile-verified only - POLICY (7 Dec 2026), winqor-devices
    File: ./decisions/D162.md
  - D163: winqor_devices first attempt lost to a git wipe (uncommitted files erased by misused git commands); all cursors reset to 0, orphan debris and dangling wiring reverted, restart from the committed plan state with commit-at-every-closed-item and no destructive git against uncommitted work - RULE (8 Dec 2026), winqor-devices
    File: ./decisions/D163.md

---
