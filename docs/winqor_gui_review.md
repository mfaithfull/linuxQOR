# winqor_gui review

Reviewed 10 Dec 2026 (session ses_d9e2a7725ffeS0c9pTjck9QuBa).
Scope: `src/platform/os/windows/ui/gui` — 216 files (109 headers, 103 sources, 3 purpose docs, 1 CMakeLists).

Method: static reading of every high-risk file plus scripted checks (guards, license headers, `configuration.h` includes, `#endif`/namespace comments, raw `new`, `reserve`/`data()` write patterns), and a clean Debug build of the `winqor_gui` target. Citations are `file:line` relative to the library root.

## 1. Build and integration

- The library builds cleanly: `cmake --build cmakebuild --target winqor_gui --config Debug` produces `winqor_gui.dll` with no errors or warnings.
- **Orphaned sources**: four `.cpp` files exist on disk but are not listed in `CMakeLists.txt` and are therefore never compiled:
  - `windowstation.cpp`
  - `controllers/i_m/mdiclientcontroller.cpp`
  - `view/handlers/mdiclient.cpp`
  - `windows/a_h/header.cpp`
  Either add them to the target or remove them. No CMake entries reference missing files, so the list is at least internally consistent.
- **No tests.** `test/platform/os/windows/ui/**` is empty. De-facto verification is the `examples/experimental/osspecific/windows/*` programs (minimal, button, editbox, dialog, menu, mainwindow, retropad), which link `winqor_gui` but only exercise what the application code wires up.

## 2. Correctness defects

### 2.1 Pointer-parameter reinterpret casts (high)

These pass the *address of a pointer parameter* where the SDK wants the pointee:

- `controllers/windowcontroller.cpp:119` — `CascadeWindows(..., (const ::RECT*)(&rect), ...)` where `rect` is a `const Rect*` parameter; this passes `Rect**`. `TileChildren` at `:443` does the same call correctly with a local `Rect`.
- `controllers/windowcontroller.cpp:454` — `UpdateLayeredIndirect(const UpdateLayeredWindowInfo* pULWInfo)` passes `reinterpret_cast<const UPDATELAYEREDWINDOWINFO*>(&pULWInfo)` — again the address of the parameter, not the struct.
Checked and sound (re-verified 10 Dec 2026 against the SDK header): `GetAltTabInfo` (`controllers/windowcontroller.cpp:173-176`) reinterprets the library's `AltTabInfo` as `PALTTABINFO`. The mirror matches the SDK field-for-field including the leading `cbSize` (`windowcontroller.h:121-132` vs `WinUser.h:14855-14866`, 10.0.26100.0: `DWORD cbSize; int cItems; int cColumns; int cRows; int iColFocus; int iRowFocus; int cxItem; int cyItem; POINT ptStart;`), and the repo's own session-33 mirror probe measured both structs at 40 bytes with every field offset equal on x64 and x86 (`src/platform/os/windows/api_layer/user/registers/u26.md:163-175`). The cast is layout-sound; the mirror even initialises `cbSize{sizeof(AltTabInfo)}`.

### 2.2 Writing through `data()` of an empty/unsized string (high)

`std::string::data()` on a string of size 0 is a valid pointer to a null terminator only — writing `maxCount` chars there is undefined behaviour, and the string never receives the data:

- `controllers/windowcontroller.cpp:742-747` — `GetClassName`: `className.reserve(maxCount)` (reserve does not change size), write via `data()`, then `shrink_to_fit()`. The out-param always stays empty.
- `controllers/i_m/menu.cpp:151-154` — `Menu::GetString`: `item.reserve(1024)`, `GetMenuStringT(..., item.data(), item.capacity(), ...)`. Same failure; `item` stays empty.
- `controllers/a_h/editcontroller.cpp:82-85` — `EditController::GetLine`: writes the `EM_GETLINE` length WORD to `buffer.data()` without sizing the buffer. Works only if the caller has pre-resized; silently corrupts an empty `tstring`. The API should document or enforce the precondition.
- Edge case, `controllers/windowcontroller.cpp:343-348` — `RealGetClass`: if `RealGetWindowClassT` returns `len == bufferSize` the buffer holds no terminator, then `buffer.resize(len)` leaves it unterminated and `std::wstring windowClass = buffer.data()` reads out of bounds.

Fix pattern for the first three: `resize()` instead of `reserve()`, write, then `resize(result)` / `shrink_to_fit()`.

### 2.3 Wrong handle passed to the SDK (high)

- `controllers/s_s/staticcontroller.cpp:75,81,87,93` — `SetBitmap`, `SetCursor`, `SetEnhMetaFile`, `SetIcon` pass `bitmap.operator->()` — the address of the C++ wrapper object — as `lParam` to `STM_SETIMAGE`, instead of the handle (`GetHandle().Use()`). The static control receives a garbage "handle". `ButtonController::SetBitmap` (`controllers/a_h/buttoncontroller.cpp:51`) does it correctly; the sibling inconsistency is what marks this as a defect.

### 2.4 Message-dispatch bugs (medium)

- `view/handlers/rendered/nc.cpp:49` — `case wmNCActivate:` evaluates `OnNCActivate(...) ? 1 : 0;` as a dead expression; the result is discarded and the case falls through to `DefWindowProcT`. The handler's return value never reaches the window.
- `view/handlers/interactive/winctrlparent.cpp:80` — the `wmCtlColorScrollbar` case forwards `wmCtlColorStatic` as the control-type argument to `OnCtlColour` (copy-paste from the case below at :83-88). Scrollbar colour requests are answered as static colour requests.
Checked and sound (re-verified 11 Dec 2026 against the docs): `GetSel(int&, int&)` (`controllers/a_h/editcontroller.cpp:121-124`) passes the out-param addresses as wParam/lParam. The EM_GETSEL documentation (learn.microsoft.com/en-us/windows/win32/controls/em-getsel) defines wParam/lParam as "a pointer to a DWORD value that receives the starting position / the position of the first unselected character", and states "It is better to use the values returned in wParam and lParam because they are full 32-bit values" — the pointer channel is the documented, preferred way to read the selection, avoiding the 65,535 limit of the `MAKELONG` return value used by the second overload at :126-129. An earlier draft of this review wrongly claimed the out-params are never written.

### 2.5 MenuBuilder buffer layout (high)

`factories/menubuilder.cpp` / `.h`:

- `menubuilder.cpp:74` — `byte* buffer = new byte[bufferByteCount];` raw `new`, never freed: a leak on every `Build()` (convention violation as well — use `new_ref`/vector).
- `menubuilder.cpp:85-90` — item strings are copied without a null terminator. The MENUEX_TEMPLATE_ITEM structure's `szText` member is defined as "a null-terminated Unicode string" (Microsoft docs, menurc/menuex-template-item), so `LoadMenuIndirectT` can run past the intended text; when a string's byte length is already DWORD-aligned the padding loop writes nothing and the string runs into the next item's bytes.
- Checked and sound (re-verified 10 Dec 2026): `MenuExTemplateHeader` (`menubuilder.h:38-42`) is the 8-byte `wVersion`/`wOffset`/`dwHelpId` layout, which is the only definition that exists — the Microsoft docs page (menurc/menuex-template-header) states the structure "is not present in any standard header file", and a full scan of the 10.0.26100.0 SDK include tree finds no `MENUEXTEMPLATEHEADER`. The documented `wOffset` semantics ("offset to the first item, relative to the end of this member; should be 4 if the first item immediately follows `dwHelpId`") match the code's `offset{4}` default and its layout, which writes items immediately after the 8-byte header. `MenuExTemplateItem` likewise matches the documented item struct (`dwType`, `dwState`, `uId`, `wFlags`, then the string). An earlier draft of this review wrongly claimed a 12-byte SDK header with a reserved field; no such structure exists.
- `menubuilder.cpp:97` — the `LoadMenuIndirectT` result is not checked; a failed load yields a null handle wrapped as a `Menu`.

### 2.6 Menu ownership (medium)

- `controllers/i_m/menu.cpp:40-43` — `Menu()` calls `CreateMenu()` then `m_handle.DontClose()`, so the HMENU is never destroyed when the `Menu` dies; only the manual `Destroy()` (:106-109) frees it. Every `MenuBuilder::Build()` menu and every default-constructed `Menu` leaks unless the caller remembers `Destroy()`.
- `controllers/i_m/menu.cpp:45-48` — `Menu(int id)` stores the int directly as the handle and calls `DontClose()`. A menu *resource id* is not a handle; nothing loads it. Either load the menu or drop the constructor.
- `controllers/i_m/menu.cpp:157-164` — `GetSubMenu` returns a raw `Menu*` from the per-thread map with no ownership documentation.

### 2.7 Lifecycle and ownership (medium)

- `controllers/windowcontroller.cpp` `BeginPaint` returns a raw `DeviceContext*` converted from a temporary `ref_of` that `PerThread::DeviceContextFromHandle` does not register in the map — the returned pointer can dangle.
- `controllers/windowcontroller.cpp` `Destroy` disposes `m_window` but never removes the per-thread handle-map entry or the `"QOR"` window property holding a raw `Window*` — stale raw pointers survive destruction.
- `controllers/windowcontroller.h:94-96` — `WindowPlacement::length` has no initializer, but `GetWindowPlacement`/`SetWindowPlacement` require `length == sizeof(WINDOWPLACEMENT)` (`WinUser.h:4768`, `:4775`), so a default-constructed placement hands an indeterminate length to the SDK. Latent: `GetPlacement`/`SetPlacement` have 0 in-tree callers anywhere in src, examples or test. The fix is prescribed in the U26 note already at `windowcontroller.h:84-93`: `length{sizeof(WindowPlacement)}` plus a `static_assert` pinning the mirror.
- `view/lifetime.cpp` — WM_CREATE handling uses `lResult == -1` as "no result set", conflating it with "creation failed": a handler returning false still lets the window be created via `DefWindowProc`.
- `factories/windowfactory.cpp:138` — `new WindowClassRegistration(...)` raw `new`; re-registering a class leaks the previous registration. `Create` can null-deref when `handlerFactory` is null, and `CreateWindowExT` results are unchecked throughout the file.
- `gdiobjects/bitmap.cpp:41-45` — `DIBSection` ctor: `CreateDIBSection` result unchecked; on failure `m_handle` is null but `m_owner = true`, so the destructor destroys a null handle. `dc` is dereferenced without a null check.
- `WGLContext`, `Window`, `Menu` hold resource handles but declare no deleted copy/move constructors. `Window`/`Menu` escape double-free via `DontClose()`, but `WGLContext` has the same copyable-handle exposure.
- `factories/perthread` `SetCurrentWGLContext` stores the pointer before `MakeCurrent`, so a failed `MakeCurrent` leaves the "current" context set.
- `painting/bufferedpainting` ctor/dtor call `BufferedPaintInit`/`BufferedPaintUnInit` with no reference counting — nested use un-inits the API under an outer user.
- `gdiobjects/icon.cpp:18` copy ctor deep-copies via `CopyIcon` (correct), while `gdiobjects/cursor.cpp:19` copy ctor shallow-shares the handle (`CopyCursorT` was deleted at P3 close) — inconsistent between the two sibling classes, and the shallow share dangles if the source owns and destroys.

### 2.8 Layout engine (medium)

`view/layout/layout.cpp`:

- Flex distribution accumulates `flexSize += item->GetMinSize().m_x` (minimum sizes, not flex sizes) and then computes `remaining / (flexSize / item->TmpSize().m_x)` — division by zero whenever the accumulated value is zero.
- The reversed-direction branch subtracts `itemExt` before it has been set for the current item, misplacing the first item in both `HorizontalLayout` and `VertcialLayout`.
- The overflow and alignment branches are empty; the `Alignment` enum is declared but unused.
- The whole system is inert: nothing inside the library calls `Layout::Place`. Only example application code (`examples/.../editbox.cpp` `OnSize`) drives it.

### 2.9 Handler tree wiring (structural)

- Only `m_lifetime` (a `TopLevelLifetimeHandler`) is instantiated by the library. Every other part-handler ref (`m_style`, `m_baseText`, `m_owner`, `m_timer`, `m_user`, `m_deviceChange`, `m_menu`, `m_nonClient`, `m_ncRendering`, `m_rendering`, `m_iconized`, `m_font`, `m_cursor`, `m_dwm`, `m_focus`, `m_ncPointer`, `m_pointer`, `m_keyboardInput`, `m_dragAndDrop`, `m_IME`, `m_help`, `m_scroll`, `m_clipboardOwner`, `m_parent`) is left null; the examples assign them by hand (`topLevel->m_menu = ...` etc.). The message tree advertised by `purpose.md` exists only when application code builds it.
- `ProcessHook` is invoked at four levels of the chain (TopLevel, Interactive, Rendered, Base) against the single inherited `m_nextHookController`, so an unhandled message can reach the hook controller up to four times.
- `view/handlers/hook.cpp` and `painting/windowpainter.cpp` (`Painter`) are empty; `windowstation.h/.cpp` is an empty stub class.

### 2.10 Input coverage gaps (low/medium)

- `PointerHandler` does not dispatch `wmXButtonDown`/`wmXButtonUp`/`wmXButtonDblClk`/`wmMouseHWheel` or `wmUniChar`, although `view/messages.h` defines them.
- `KeyboardHandler` inverts polarity for `wmInputLangChangeRequest`.

## 3. Convention deviations

Checked against `docs/skills/QORconventions.md` / `memory-bank/codingConventions.md`, using `src/platform/os/windows/io/bluetooth/winqor_deviceservice.h` as the current-standard reference.

1. **`doc:` lines: 0 of 109 headers and 0 of 103 sources.** Every file under `src/` should carry `// doc: docs/src/<path>/<name>.md` after the license header. None do.
2. **License headers split**: 32 files use the current short form (`Copyright Querysoft Limited 2008 - Present` + `// SPDX-License-Identifier: BSL-1.0`); 184 still carry the old full-text MIT-style block dated "2008 - 2025". The new form is the standard; the old blocks should be migrated.
3. **Include guards are not path-derived.** Convention: `QOR_PP_H_` + source-root-relative path upper-cased. Actual: `QOR_PP_H_WINDOWS_GUI_WINDOW` instead of `QOR_PP_H_OS_WINDOWS_UI_GUI_WINDOW`; `factories/dialogbuilder.h` uses `..._DIALOGBUILDER` (drops `FACTORIES`); `painting/windowpainter.h` uses `..._PAINTER` (drops `WINDOW`); `factories/windowclassregistration.h` has the typo `..._WINDOWCLASSEGISTRATION`.
4. **Headers do not include `src/configuration/configuration.h`.** All 109 headers use `qor_pp_*` macros but none include configuration.h first; the `.cpp` files do (correctly). Convention requires configuration.h before other QOR headers in `.h` files that use `qor_pp_*`.
5. **`#endif` / namespace-closing comment mismatches** (10 files): nine files close with `}}}//qor::platform::nswindow` although the namespace is `qor::platform::win` (`controllers/windowcontroller.h:333`, `painting/windowpainter.h:50`, `painting/windowpainter.cpp:47`, `painting/bufferedpainting.h:38`, `painting/themedata.h:352`, `painting/bufferedpainting.cpp:45`, `painting/themedata.cpp:91`, `painting/paintsession.h:55`, `painting/paintsession.cpp:61`) plus `view/handlers/abstractwindowhandler.h:33`; `factories/handlerfactory.h` endif says `WINDOWFACTORY` under a `HANDLERFACTORY` guard; `view/handlers/interactive.h` endif says `TOPLEVEL`; `view/handlers/mdiclient.h` endif says `BASE`.
6. **17 folders lack `purpose.md`**: factories, painting, view, windows, controllers\a_h, controllers\i_m, controllers\n_r, controllers\s_s, view\drawing, view\handlers, view\layout, view\handlers\interactive, view\handlers\parts, view\handlers\rendered, windows\a_h, windows\i_m, windows\s_s.
7. **Source comments used as audit logs** (rule: >2-line comments belong in docs): `gdiobjects/icon.cpp:58-84` (27 lines), `gdiobjects/cursor.cpp:55-77` and `:164-175` (36 lines), `controllers/a_h/buttoncontroller.cpp:75-91` (17 lines), `factories/windowfactory.cpp` (~27-line block), and `painting/themedata.h:40-304` (~265 lines of commented-out SDK `TMT_*` constants). These are decision-record material and belong in `docs/`, not in published headers.
8. **Raw `new`** (rule: `new_ref`): `factories/menubuilder.cpp:74`, `factories/windowfactory.cpp:138`.
9. **Member naming**: `factories/dialogbuilder.h:101-106` — `xPos`, `yPos`, `width`, `height`, `m_menuId`, `m_pfontPointSize`; the first four lack the `m_` prefix, and all of them plus `m_style`/`m_dwExtendedStyle`/`m_countItems` are uninitialized (no in-class initialisers, unlike `MenuBuilder::m_helpId{0}`).
10. **`qor_pp_declare_windowclass_of`** macro is defined in a platform header (`factories/windowclass.h`) rather than `src/macros`.
11. **Missing `qor_pp_module_interface(QOR_WINGUI)`** on the layout classes (`Layout`, `LayoutItem`, `VertcialLayout`, `HorizontalLayout`, `WindowLayoutItem`, `VBox`) and on `AbstractHandlerFactory`/`HandlerFactory<T>` in `factories/handlerfactory.h`.
12. **Cryptic folder abbreviations** `a_h`, `i_m`, `s_s`, `n_r` with no documented meaning anywhere.
13. **Namespace does not mirror the folder path** (`qor::platform::win` under `.../ui/gui`); minor, but worth a decision note.
14. **Typo in public API**: `VertcialLayout` (`view/layout/layout.h:76`, used at `factories/windowfactory.cpp:178/:190` and in `vbox.h/.cpp`).
15. **Public data members** throughout the handler classes and the unused public lambda member `Window::m_messageProc`.

## 4. Incomplete features

Against `gui/purpose.md` (all window types, accessibility, IME, dark/light theme, hooks, owner/custom draw, off-screen GL rendering) and `controllers/purpose.md`:

- **Empty or stub classes**: `windowstation` (empty), `Painter` (`painting/windowpainter.h:42-48`, empty), `DIB` (`gdiobjects/bitmap.cpp:28-39`, `CreateDIBitmap` commented out), the small GDI stubs `metafile`, `enhmetafile`, `metadc`, `enhmetadc`, `memdevicecontext` (15-26 lines each).
- **Controllers listed as TODO in `controllers/purpose.md`**: Animation (exists but `controllers/a_h/animationcontroller.cpp` implements only `GetId`), ComboBoxEx, DateTime, Header (orphaned `windows/a_h/header.cpp`), HotKey, IPAddress, ListView, MonthCalendar, Pager, ProgressBar, ReBar, Ribbon, RichEdit, Slider, SpinButton, StatusBar, Tab, ToolBar, Tooltip, TreeView, WebBrowser.
- **Menu gaps**: `Menu::SetItemBitmaps` ignores both bitmap parameters (passes null handles); `view/handlers/parts/menu.cpp:153` `OnMenuSelect` TODO; `WM_MENUCOMMAND` item ID never extracted.
- **Focus**: `view/handlers/interactive/focus.cpp` `SetFocus` empty, TODO at :44.
- **WinCtrlParent**: `view/handlers/interactive/winctrlparent.cpp` is largely commented-out legacy `CWinCtrlWindow`/`COSWindow` code; `OnMeasureItem`, `OnVKeyToItem`, `OnCharToItem` commented out; TODOs at :218/:221; `interactive/parent.cpp:39` delegation commented out.
- **Rendering**: `view/handlers/rendered/ncrender.cpp` `OnNCPaint` commented out; `rendered/rendering.cpp:249` `OnSysColourChange` TODO.
- **Dialog**: `windows/a_h/dialog.h:31` TODO ("include controls that can be in dialogs"); `Dialog` exposes only `OnInit`/`OnEnd` — no Show/DoModal; `DialogBuilder::AddEdit/AddList/AddCombo/AddScroll` are declared with no visible implementation path in the builder header; `AddLayout` commented out.
- **MDI**: `view/handlers/mdiclient.cpp` `ProcessMessage` returns false for every case, and the file is orphaned from the build anyway; `mdiclientcontroller.cpp` likewise orphaned.
- **DialogHandler** (`view/handlers/dialoghandler.cpp`) skips `ProcessHook` and returns false.
- **OpenGL**: `OpenGLSession` loads `DynamicLibrary m_opengldll("opengl32")` but every call goes through the api_layer `GL::` namespace — dead member, and it pulls `qor::framework::win::DynamicLibrary` into a platform module.
- **Accessibility, IME, dark/light theming, owner-draw**: advertised in `purpose.md`; `ThemeData` (`painting/themedata.h`) exposes only `CaptionFont`, `GetSysSize`, `GetSysFont`, `DrawBackground`, `DrawEdge`, `DrawTextEx` — the remaining ~250 SDK theme properties are commented out.

## 5. Recorded but unfixed (api_layer U20 / decision D47)

These are documented in source comments as measured defects that the api_layer review recorded rather than fixed (closed at D47). Listed here so the review accounts for them:

- `gdiobjects/icon.cpp:52-56` — `LoadIconT` ctors set `m_owning = true` for shared system handles, while the identical `Cursor` ctors (`cursor.cpp:49-53`) set `false`. Destroying a shared icon handle is absorbed by the OS but violates the contract; `windowfactory.cpp:92`'s `Icon(nullptr)` reaches this path and fails (`ERROR_RESOURCE_NAME_NOT_FOUND`), so "no icon wanted" is indistinguishable from "load failed".
- `gdiobjects/cursor.cpp:178-181` — `Show()` reads `ShowCursor`'s signed display count as a success flag; the first `Show(false)` reports failure for a hide that worked.
- `controllers/a_h/buttoncontroller.cpp:94-112` — `GetCursor`/`SetCursor`/`GetIcon`/`SetIcon` omit the ownership flag and take the ctor default `own = true`, so the returned ref would destroy a handle the window still uses. Dormant: no call sites anywhere in src, examples or test.
- `windowfactory.cpp:89/90/92` — temporary non-owning `Cursor`/`Icon` raise the `PrimitiveHandle` non-null-destructor warning once per `AddWindowClass`.

The review notes that the practice itself — 20-30 line audit narratives inside published source files — violates the comment convention (§3.7); the findings should live in `docs/` with one-line pointers in code.

## 6. What is in good shape

- Clean build; `.cpp` files include `configuration.h` first consistently.
- Consistent use of the `api_layer` (`User32::`, `GDI32::`) rather than direct Win32 calls.
- `Icon` copy ctor deep-copies via `CopyIcon` — correct handle semantics.
- `StaticController` passes `false` ownership on all image getters/setters — the correct pattern the rest of the library should follow.
- `windows/a_h/edit.h` style and notification constants match the SDK values exactly.
- `MessageBox` (`windows/i_m/messagebox.cpp`) is small and correct, including the timeout variant.
- Per-thread handle-map concept (`PerThread`) is a reasonable approach for handle→wrapper identity, even though its cleanup gaps (§2.7) need fixing.

## 7. Suggested priorities

1. Fix the pointer-parameter casts (`windowcontroller.cpp:119`, `:454`).
2. Fix the `reserve`/`data()` string family (`GetClassName`, `Menu::GetString`, `EditController::GetLine`) — use `resize`.
3. Fix `StaticController` Set* handle passing (`operator->()` → `GetHandle().Use()`).
4. Fix `MenuBuilder`: free the buffer, null-terminate item strings, check the load result.
5. Resolve the four orphaned `.cpp` files (add to CMake or delete). *(Done 11 Dec 2026: header.cpp, mdiclientcontroller.cpp, view/handlers/mdiclient.cpp added to CMake; windowstation deleted; build verified.)*
7. Decide the handler-wiring model: either the library wires the full part-handler tree or `purpose.md` stops advertising it; de-duplicate the four-level `ProcessHook` invocation.
8. Fix the layout flex distribution (divide-by-zero, min-size accumulation, reversed-direction placement) or mark it experimental.
9. Convention cleanup pass: migrate license headers, path-derived guards, `doc:` lines, configuration.h in headers, `#endif`/namespace comments, 17 missing `purpose.md` files, move audit narratives to `docs/`, replace raw `new`.
10. Add a test target — even smoke tests over the examples would catch the handle-ownership class of bugs.