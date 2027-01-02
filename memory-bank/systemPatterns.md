# System Patterns

## Layered source tree

Dependency direction is strict: higher layers use lower layers; lower layers never depend on higher ones. `src/qor` never depends on `src/framework` or `src/components`.

| Layer | Contents | Rule |
|---|---|---|
| `src/configuration` | root header | `configuration.h` must be first include in QOR TUs |
| `src/macros` | preprocessor library | every macro is `qor_pp_*` |
| `src/platform` | OS, compiler, architecture | OS APIs, calling conventions, and arch features live here; targets are `winqor_*`, `linqor_*` |
| `src/qor` | universal facilities | no OS/arch/compiler specifics; depends only on qor modules and standard library |
| `src/framework` | structural application elements | general and usually singular elements needed for a kind of application |
| `src/components` | optional modules built on framework | main QOR classes never depend on components; experimental code is `qor::exp::` |

Rule of 7: about 7 subfolders/files/classes/namespaces per container. Every new folder needs `purpose.md`; volatile development state needs `status.md`.

## Module system

Static-construction singleton registration chain:
- `Library` registers itself with its containing `Module`.
- `Module` registers libraries and registers itself with the executable `Host`.
- `Host` registers loaded modules and acts as the DI type registry.
- Every executable links `qor_module` and provides a `ThisModule` implementation.
- `src/framework/host` makes a top-level executable a QOR executable.
- File-static registration objects are usually anonymous-namespace statics; global accessors are `The*` / `This*`.

See `src/qor/dependency.md` for the explicit primary qor dependency chain.

## Critical implementation paths

1. `configuration.h` as first include - build breaks otherwise.
2. `qor_module` plus `ThisModule()` in every executable and module.
3. Library -> Module -> Host static-init ordering matters; `qor_host` provides the DI type registry.
4. `cmake/flags.cmake` is included by every `CMakeLists.txt`; it is the single compiler-flag place.
5. Windows post-build copies runtime DLL dependencies next to executables; required for tests/examples.
6. Adding a module: copy an existing module CMakeLists, add its `QOR_<MODULE>` compile definition, export API with `qor_pp_module_interface`, add `Library` singleton, add `purpose.md`. The compile definition is what flips `qor_pp_module_interface( _X )` from import to export - empty/undefined token -> `qor_pp_import`, defined token -> `qor_pp_export` (`src/configuration/configuration.h:33`); see `memory-bank/codingConventions.md` "How `qor_pp_module_interface( _X )` resolves" for the full rule and its verified caveats.
7. OS-specific modules split interface and implementation (`qor_filesystem` interface plus `winqor_filesystem` / `linqor_filesystem` implementation, forced by `qor_pp_module_requires`).
8. `qor_unicode` cannot link `qor_pipeline`, and cannot use the qor_text buffer toolkit either. The cycle is `qor_unicode -> qor_pipeline -> qor_error -> qor_text -> qor_unicode`: `src/qor/flyers/error` links `qor_text` and genuinely needs it (`error.h` includes the qor_text string headers), and `src/qor/essentials/text` links `qor_unicode`. CMake refuses the generate step for a cycle among shared libraries, so `PODBuffer` and `MutableBuffer`/`ConstBuffer`/`EncodedBuffer` are all unreachable from this module - its drivers take `std::vector` out-params (`FullCaseMapping`, `CollationSortKey`). Check the transitive closure, not a target's direct link list, before assuming a link is cycle-free.
9. qor_bidi (raised 22 Dec 2026, qor_text_plan_4 D-2/Q-6) sits above qor_unicode and beside qor_textsegment, not below it: it links qor_module qor_host qor_reporting qor_unicode only, and nothing links back into it except the test executable. It reads qor_unicode's BIDI_CLASS property and Bidi_Mirroring_Glyph and never links qor_textsegment/qor_textshaping/qor_text, so UAX #9 resolution was added net-new with no code relocated out of segment or shaping. Contract docs: docs/src/qor/essentials/text/bidi/.
10. qor_text exposes case folding, collation and normalization on the string surface (qor_text_plan_5, A1/A3/A4), driven by qor_unicode which it already links: `AbstractString::CaseFolded`/`CaselessEquals` over `CaseFoldMapping`, `CollationKey`/`CollationCompare` over `CollationSortKey`/`CollationCompare`, and `Normalize` over the exported `NormalizeCodePoints` driver (`normalize.h`/`normalize.cpp`, a separate qor_text TU). The driver is exported so the link requirement stays at `qor_text.lib`: `qor_error` links `qor_text` but not `qor_unicode`, and qor_text's link to qor_unicode is not propagated to consumers, so an inline driver in `abstractstring.h` would be an LNK2019 trap for consumers. The driver is sequence-level (composes across codepoint boundaries, per D-5/C3) and mirrors `UCDFunctions::normalize`'s per-codepoint steps without replacing it. Contract: docs/src/qor/essentials/text/normalize.md.
11. **`src/qor/essentials/text/unicode/ucd/UnicodeData.txt` is range-trimmed, so `general_category` is not a safe blanket classifier.** The file holds ~41,341 lines with huge contiguous blocks collapsed to First/Last sentinels (CJK 4E00..9FFF + extensions, Hangul AC00..D7A3, Tangut, Jurchen, seal), and `UCDFunctions::general_category` returns Cn(2) for most codepoints inside those blocks. Classify by the **range-based** properties instead: `unicode_property_t::ALPHABETIC` (complete for CJK/Hangul) and `Ideographic`, falling back to `general_category == DECIMAL_NUMBER` for digits. This is why `qor::IsWordToken` (`src/qor/essentials/text/segmentation.cpp`, qor_text_plan_8a A6) tests ALPHABETIC-or-DECIMAL rather than a general-category set - a `GENERAL_CATEGORY`-based word filter would drop every CJK ideograph. The plan's own wording ("IsWordToken uses `unicode_property_t::GENERAL_CATEGORY`") names a property that does not exist; the real lookup is `UCDFunctions::general_category()` -> `general_category_t`. Same caveat applies to any future codepoint classifier over the trimmed blocks.

## Interception: declared-index parameters and deferred checks

Landed 2 Jan 2027 (`docs/implement_paramchecks.md`, decision D178 in `docs/agent/DECISIONS.md`; defect scoped in `docs/interparamchecks.md`):

- `CallContext` (`src/qor/flyers/interception/callcontext.h`) stores parameters in `std::map<int, ParameterBase> m_parameters` keyed by **declared index**, not registration order. No capacity limit: `s_maxParams`, `m_aParameters` and `m_paramCount` are gone. `OutOfLineRegistration(int, ParameterBase&)` is the single validating choke point and throws `std::logic_error` on a negative index or one already present — a collision is reported at registration, never silently dropped. `Parameters()` returns `const std::map<int, ParameterBase>&`; readers use `find`.
- `CheckedParam<Index, T, Check>` is index-first (`CheckedParam<T>` no longer compiles). Construction registers under `Index` and **queues** the check rather than running it: a `QueuedCheck` holds the checkable pointer plus a per-instantiation private static thunk `void (*)(void*)`, so `CallContext` carries no template knowledge. `NoCheck` parameters are not queued at all (`if constexpr` on `std::is_same_v`).
- `CallContext::CallMade` flushes the queue at its top, before the interceptor lookup, so no interceptor sees a call whose checks have not run. That is the deferral point `FunctionContext::Init` already provides: every argument temporary exists and is still alive. `functioncontext.cpp` is unedited. The queue is emptied before the thunks run, so a throwing check is never retried against a later call on the same context.
- A check that reads *other* parameters reaches the owning context via `FunctionContextLock::ParentCallContextPtr()` — the caller's context, where the parameters were registered. **One level of nesting only**; a check two frames deep reads the wrong context. This limit is documented in `checkedparam.md`, not tacit.
- Consequence for callees: no `qor_pp_fcontext`/`qor_pp_ofcontext`, or a parent context locked at entry, means no `CallMade` — the queued checks never run. Instrumented callees are a requirement of using `CheckedParam`.
- Contracts: `docs/src/qor/flyers/interception/` (`callcontext.md`, `parameters/checkedparam.md`, `parameters/paramregister.md`, `parameters/checks/nocheck.md`).

## Pipeline filter pattern

A pipeline element is usually its own shared library. A filter derives from `qor::pipeline::Filter`, which is both `Sink` and `Source`; constructor initialization order matters: `Sink(source), Source(sink)`.

- Filter hooks: `ReadFilter(size_t& unitsProcessed, size_t unitsToProcess)` for pull, `WriteFilter(size_t& unitsProcessed, size_t unitsToProcess)` for push. Returning false stops the pump.
- Working pipeline mode is Push. Set `pipeline.SetFlowMode(Push)` and ensure every element has a parent pipeline via `SetParent`.
- Pull mode is not a reliable base-framework path for filters; the base zero-unit path breaks.
- A filter that only inspects must not consume source data. The buffer protocol is `ReadRequest(n)` reserve, `ReadAcknowledge(n)` commit, `ReadReject(n)` release reservation.
- A recognising filter classifies pre-encoded octets before downstream transforms.
- The module contract is the registered type name; choosing a downstream sink from that name is application glue, not module responsibility.
- `Reset()` must clear recognition state and re-arm the filter.
- Internal pass-through helpers stay file-local in the module `.cpp` unless they must cross the module boundary.

## HTTP handler registration seam (qor_http / qor_httphandlers)

Landed 30 Nov 2026 (`docs/future/httpplugins/`, decisions D70-D77 in `docs/agent/DECISIONS.md`):

- `IHTTPHandler` (`src/components/protocols/http/server/handler/handler.h`) is the plugin contract: `Handle(request, response)` fills status/headers/body on the filter's response; keep-alive, version echo, logging and generation stay in the filter.
- `HTTPProtocol` owns a shared `HTTPHandlerRegistry` (`server/handler/handlerregistry.{h,cpp}`); `AddHandler(path, verbs, handler)` / `SetFallbackHandler` are construction-time setup, complete before the first accept, read-only on the hot path. `GetNewRequestFilter` hands the registry to every per-connection `HTTPFilter`.
- Dispatch in `HTTPFilter::HandleRequest`: exact path match, else longest-prefix mount at a `/` boundary; verb miss -> 405 + `Allow`; no match -> fallback handler or 404. A null registry (nothing registered) keeps the original hardcoded demo behavior, so existing tests and protocols are unaffected.
- Large bodies: `HTTPBodySource` (path + declared size, `response/bodysource.{h,cpp}`) set via `HTTPResponse::SetBodySource`; the response generator's `ResponseGenBodySource` state streams the file through the sink window in budget-sized chunks (budget = protocol request buffer size, `SetRequestBufferSize`), and the filter persists the unfinished generator across pumps (`HasPendingOutput`/`ProducePendingOutput`); the server session (`netsession.h`) pumps until output is drained.
- Plugins live in `qor_httphandlers` (`src/components/httphandlers/`), which links `qor_http`; the dependency never runs the other way. `StaticContentHandler` is the exemplar (mount prefix + filesystem root, `%xx` decode, traversal rejection, directory -> `index.html`, MIME by extension).
- MSVC export rule for new cross-DLL classes: the class marker must be `qor_pp_module_interface(QOR_<MODULE>)`, not the `_gcc` variant - the `_gcc` form expands to nothing on MSVC and produces LNK2019 for anything used across the DLL boundary.

## Connector decorator pattern

`SecureSocketConnector` (in `qor_socketconnector`) decorates `SocketConnector` by replacing the connector's `m_Socket` with a `SecureSocket` wrapper: the base connector's ISocket forwarding then carries TLS transparently, so `SocketSource`/`SocketSink` and protocol filters only ever see plaintext. The handshake runs during connect/accept (async mode when an io session/context is attached, blocking otherwise - a `SecureSocket` fixes its BIO mode at first use and must not mix them), and `Shutdown` relies on `SecureSocket::Shutdown` to send `close_notify` before the raw shutdown. Contract: `docs/src/components/io/pipeline/connectors/socketconnector/securesocketconnector.md`.

## Bluetooth AF_BTH socket layer (Windows)

Landed 14 Dec 2026 (`docs/bth_socket_design.md`): RFCOMM socket support over `AF_BTH` on Windows, so `socket → bind → listen → accept → send/recv` works over Bluetooth.

- Framework `Address` gained `SetBluetoothAddress(btAddr, serviceClassId, port)` / `GetBluetoothAddress()`; Bluetooth port is **host order** (U7). `SetPort`/`GetPort` are family-aware: `AF_Bth` reads/writes `BluetoothAddress.port`, else `IPAddress.sin_port` (network order). `GetIPV4Address` returns empty string for non-`AF_INet` families.
- Framework `Socket` stores `m_addressFamily`/`m_type`/`m_protocol` (inline public getters, no module macro); `Accept` creates the client socket with the listener's family/type/protocol instead of hard-coded `AF_INet`.
- Windows `addresshelpers.h`: `<ws2bth.h>` + `Address<->SOCKADDR_BTH` converters (family dispatch, 30-byte packed struct), plus `win_guid_to_qor_guid` / `qor_guid_to_win_guid` (field-for-field identical, memcpy).
- Windows `socket.cpp`: `AF_Bth <-> AF_BTH` family mapping; protocol 3 resolved to `BTHPROTO_RFCOMM` by family (not `IPPROTO_IP`); `WSASocket` failure throws `std::system_error`; `Bind`/`Connect`/`SendTo` use `address_to_sockaddr`; `GetPeerName`/`GetSockName`/`ReceiveFrom` use `sockaddr_storage` + decode; sync `Accept` decodes remote address. Fixed pre-existing `SendTo` bug (passed buffer length as `addrlen`).
- Accept path: `m_addressBuffer` grown to 128 bytes (64/side); `static_assert` includes `16 + sizeof(SOCKADDR_BTH)`; remote address decoded into `*m_clientAddress` via `sockaddr_to_address`; `iocpinitiator.h` passes `const_cast<Address*>(&Address)` (framework signature unchanged — Linux twin overrides it).
- `SocketConnector`: `AF_Bth` branch in `ConnectToAddress` bypasses `getaddrinfo`, builds `SOCKADDR_BTH` directly, creates socket with `BTHProto_RFCOMM`, connects synchronously. `ParseBluetoothAddress` strips `:`/`-`/space, `strtoull` base 16.
- `NetServer`: accept log is family-aware — `0x{:X}` btAddr for `AF_Bth`, else `GetIPV4Address()`.
- Server accept branches on family: `AF_Bth` uses synchronous `accept()` (`AcceptEx` is IP-family only); IP keeps async `AcceptEx`. `NetworkSession` (`netsession.h`) serves `AF_Bth` clients on the blocking path — it disposes the IO session so `SocketConnector::Receive`/`Send`/`Shutdown` take the blocking branch — because `accept()` returns a socket never created with `WSA_FLAG_OVERLAPPED` and RFCOMM only guarantees blocking I/O. IP clients keep the overlapped session-backed async path.
- Test target `QORTestBthSocket` (`test/platform/os/windows/io/network/`): 4 headless cases (family mapping round-trip, Bluetooth serialization, IPv4 serialization, Bluetooth port accessors); registered in `test/CMakeLists.txt` inside `if(WIN32)`.

Deviations: serializers live in `addresshelpers.h` (not declared in win `socket.h`); no IPv6 branch in `address_to_sockaddr` (the `Address` union has no 16-byte IPv6 storage); local assigned channel not decoded into an `Address` (retrievable via `GetSockName`); Linux twin untouched; async `ConnectEx` op left unchanged (never constructed; Bluetooth client uses sync `Connect`).

Verified on hardware 14 Dec 2026 via the `obexserver` example: U7 host-order port confirmed (binds RFCOMM channel 12); U8 — overlapped/IOCP accept is not viable for `AF_BTH` (plain `accept()` returns a non-overlapped socket), so RFCOMM client sessions run on the blocking I/O path; end-to-end OBEX PUT from a phone succeeded (file written to `obexroot`).

OBEX folder browsing added and verified 14 Dec 2026: `ObExServiceFilter` keeps the per-session current folder and dispatches SETPATH (opcode 0x85, operation 0x05; flag bit 0 backup, bit 1 don't-create) and folder-listing GETs (`x-obex/folder-listing`, matched by header identifier so any client encoding is accepted); `IOBexHandler::HandleFolderListing(request, currentFolder, response)` is the seam and `ObexFileHandler` emits the OBEX 1.5 9.1 XML listing over `obexroot`. Folder creation and PUT-into-folder added and verified the same day: `IOBexHandler::HandleSetPath(currentFolder, create, response)` lets the handler create the target (create derived from flag bit 1) or refuse with ObExError(0xC4), and the filter only moves the session folder on success; `HandlePut`/`HandleGet` now take the session's current folder so objects are placed and read in the folder the client navigated to; `ObexFileHandler` resolves targets through a shared `ResolveFolder` helper. The obexserver example is complete — folder listing, creation, navigation, PUT and GET all verified on hardware.

## Parser/generator symmetry

- Reading: `ParserSink` wraps `Parser : Fastflow`; parser states are `fastflow::Step`; `Prepare()` pushes a `NodeAdapter<T>`, `Emit()` fills an empty model.
- Writing: `GeneratorSource` wraps `Generator : Workflow`; generator states are `workflow::State`; `Prepare()` reads a populated model, `Emit()` writes octets through `Context::PutOctet()`.
- Parser and generator share token enums, node adapters, and model types. Generator node adapters carry already-populated model objects.
- JSON model ownership is ref-counted, not borrowed. `NodeAdapter<T>` holds a `ref_of<T>::type` and returns owning objects by value.
- JSON model shape: `Object` has a public member vector; `Array` has a public value vector; most other state is read through getters. `String` stores decoded text, so original escapes are not recoverable from the model.
- Empty containers need explicit generator state branches. The JSON object state advances per member and closes at `position == count * 2`, so `count == 0` needs its own branch.

## YAML parser (qor_yaml) after-state

Landed 25 Nov 2026 (`docs/future/ImplementYamlReviewFixes/`, review `docs/yamlreview.md` closed):

- One class per unique structural production under `src/components/protocols/yaml/parser/states/`, grouped by grammar chapter folder, each with a `purpose.md`. Reference grammar `test/data/yaml_grammar.md` (never Read whole; grep pinned section ranges). Three productions carry **Implementation note** blockquotes marking deliberate parser choices: `nb-json` (C1 controls admitted in quoted scalars, verbatim spec [2]), `l-yaml-stream` (mid-stream BOM rejected via `c-forbidden`, fixture `yaml_g_doc_forbidden_bom`), `c-flow-indicator` (`,` is a flow indicator in YAML 1.2.2 - the review's contrary note was a review error).
- Dead-code census is zero: the 41 unreachable state classes and 31 dead `charclass` predicates are deleted; `charclass` holds only predicates with live callers, and `YamlEnv::IsSpace/IsEol/IsHexDigit` delegate to it (single source of truth).
- The three probe-confirmed conformance fixes and the four directive/URI validation fixes landed with permanent `yaml_g_*` regression rows in `test/components/protocols/yaml/main.cpp`; the fixture bar is 215/215, run from the exe's own Debug directory.
- Shared state machinery lives in `states/base/` (e.g. `block_node_chain_base`, `flow_key_entry_frame_base`, probe bases) and `states/flow/quoted/quoted_scalar_base`; ctor `Enter`/`Resume` wiring collapses to the yaml-local free helper `WireRun` in `parser/states/wire.h` - no framework `qor::ParserState` edit.
- Every `.h`/`.cpp` under the component carries a `// doc:` line after its license header pointing at a mirrored contract doc under `docs/src/components/protocols/yaml/`; deleted sources left no orphan docs.

## SGML markup kernel (qor_sgml)

Completed 1 Dec 2026 (`docs/future/BuildQorSgmlLibrary/`, decisions D79-D86 in `docs/agent/DECISIONS.md`):

- One configurable markup kernel under `src/components/data/formats/sgml/`; XML and HTML are fixed profiles of the same engine (`config/profiles.h`: `SGMLREF`, `XML_PROFILE`, `HTML_PROFILE`), not separate parsers (D79). Every layer type is header-only inside the component; only `sgml.cpp` compiles.
- Layer chain: `config/` (code-point-keyed character-class tables, delimiter sets stored as data - role/string/recognition-mode/contextual-constraint - naming rules, quantities, feature flags) -> `scanner/` (mode-driven pushdown automaton built from the config, pull-iterator token stream, delimiter trie, pluggable DTD-aware constraint hook) -> `entities/` (lexical content-level expansion that splices back onto the scanner source stack; parameter-entity expansion feeds the prolog) -> `dtd/` (feature-gated prolog parser producing `Dtd`: element/attlist/entity/notation decls, content-model trees, shortref maps) -> `structure/` (stack machine building the shared `model/document.h` tree, pluggable `inference.h` OMITTAG policy) -> `validate/` (separate validity pass: content-model matcher + attribute checks) -> `emit/` (mirror of the scanner: same config plus `EmitOptions` minimization/escaping; parse -> emit -> re-parse tree equivalence is the correctness oracle).
- Entry points in `sgml.h`: `parse()` (XML profile), `parse_dtd()`, `parse_sgml()` (prolog complete before content, Dtd attached to the Document), `emit()`. The SGML declaration parser [171]-[199] is unimplemented and owned by no plan item - configs are constructed programmatically.
- Grammar source of truth: `test/data/sgml_grammar.md`. Numeric character references resolve to any non-UNUSED, non-shunned code including class-`None` function characters (`&#38;`) - that is how literal delimiters reach content.
- Tests: `test/components/formats/sgml/` app `QORTestSGML` (105 cases as of 4 Dec 2026), golden round-trip tests per layer.

## HTML5 DOM (qor_html)

Completed 4 Dec 2026 (`docs/future/BuildHtml5DomModule/`, decisions D94-D111 in `docs/agent/DECISIONS.md`):

- DOM over the qor_sgml model at `src/components/data/formats/html/`, namespace `qor::data::html`, SHARED dll `qor_html` linking `qor_module qor_error qor_sgml qor_signals` (D94). The DOM owns the tree structure; all contained data stays in the sgml model structs so the emitter round-trips the DOM (D95). DOMString is `std::u32string` (D96); WebIDL attributes are member functions, not data members (D97).
- `model/`: `Node`/`Element`/`Attr`/`Text`/`Comment`/`DocumentFragment`/`DocumentType`/`ProcessingInstruction`/`Document` wrap `sgml::Document`/`Element`/`Node`. Identity is one wrapper per sgml node cached in the `Document` (elements keyed by stable `sgml::Element*`, leaves by `(parent, index)` re-keyed on mutation); parent links live on the DOM wrappers; `childNodes()` returns `std::vector<Node*>` snapshots as the NodeList seam (D100); DOM misuse throws `qor::Serious` (D102).
- Parse: `Document::parse` and `DOMParser::parseFromString` (accepts only `text/html`) call `parse_sgml` with `HTML_PROFILE` and return `std::unique_ptr<Document>`; parse failure throws `qor::Serious` carrying the sgml `Diagnostic` (D103); `Document::serialize(EmitOptions)` is the DOM-side emit path (D96).
- `elements/`: ~65 `HTML*Element` classes, obsolete tags excluded (D105); trivial reflectors share one header per category, substantial classes get own file pairs (D106); `reflect.h` string/bool/int/double/enum reflectors over the sgml attribute accessors, only non-deprecated IDL attributes reflected (D107); no public `textContent`/`innerHTML` - an internal text helper backs `option.text`, `script.text`, `textarea.value` (D108); the GI-to-class factory in `elements/elementfactory.{h,cpp}` is consulted by the identity cache and `createElement` (case-insensitive ASCII, `HTMLElement` for no-interface tags, `HTMLUnknownElement` fallback).
- `events/`: `EventTarget : qor::SignalBase` base for `Node`/`Document`/elements with named zero-arg `qor_signals` members per DOM event (D99/D110); `SlotBase::sender()` identifies the firing target; `click`/`focus`/`blur` are fire points (D109/D111). The Event hierarchy and `addEventListener` dispatch stay deferred (D99).
- qor_sgml prerequisites landed with it: `Doctype` node kind (D101) and raw-text declared-content handling for script/style/title/textarea under `HTML_PROFILE` (D104).
- Tests: `test/components/formats/html/` app `QORTestHTML` (21 cases as of 4 Dec 2026); round-trip policy is re-parse-and-compare-DOM-shape, never markup-string comparison.

## Windows GUI message loop (winqor_gui MessageHandler)

Landed 11 Dec 2026, restructured 12 Dec 2026: `MessageHandler` (`src/platform/os/windows/ui/gui/view/handlers/messagehandler.{h,cpp}`) no longer blocks on `GetMessage` alone. `MessageLoop(acceleratorTable, dwTimeout)` has a single blocking point — `WaitForWake`, which calls `User32::MsgWaitForMultipleObjectsEx` (api_layer/user, checked: WAIT_FAILED throws at the layer) over a mutex-protected `std::vector<void*>` wait set plus `QS_ALLINPUT`; the old one-argument `MessageLoop` delegates with `INFINITE`. A manual-reset stop event is created in the ctor and sits at wait-set index 0 by default; `Stop()` signals it from any thread and the loop returns 0, while `WM_QUIT` still ends the loop via `RouteMessage`. After the wait, dispatch happens iff the wake was a message (Translate+Dispatch drain); a non-message wake invokes the `std::function<void(void)>` callback registered for the matching handle via `AddWaitHandle(void*, callback)` — `m_waitCallbacks` (`std::map<void*, std::function>`) runs alongside `m_waitHandles`, and `RemoveWaitHandle` erases both (the stop event cannot be added or removed). The callback is copied under `m_waitMutex` and invoked outside the lock, so a callback may call Add/Remove/Stop without deadlocking. Result filtering: `WAIT_OBJECT_0 + n` = messages, `[WAIT_OBJECT_0, WAIT_OBJECT_0 + n)` = a handle fired (stop event detected by value), `WAIT_TIMEOUT`/`WAIT_IO_COMPLETION` = keep looping.

Running the loop on a background thread (the `WindowsDeviceService` DeviceWatcher, 12 Dec 2026) exposed three `MessageHandler` invariants:

- The ctor stop event must be created with `EVENT_MODIFY_STATE` in its access mask (alongside `DELETE | READ_CONTROL | SYNCHRONIZE`), or `Stop()`'s `::SetEvent` fails with `ERROR_ACCESS_DENIED` (5) and the loop never wakes. `EVENT_MODIFY_STATE` is what authorises `SetEvent`; it was previously absent from the whole tree.
- `~MessageHandler` must not explicitly `CloseHandle` the stop event. The `Handle m_stopEvent` member already owns it (`m_needsClose`), so a second close makes the checked `Kernel32::CloseHandle` fail, raising a `Continuable` that escalates `Warning -> Continuable -> Serious -> throw` during thread teardown. On a watcher thread the throw lands after the per-thread `IssueHandler` has popped, so nothing resolves it, the thread never terminates, and the owner's `join()` blocks forever.
- Any thread running a `MessageHandler` loop must first register a resolving `qor::IssueHandler<qor::ErrorBase>`: `winqor_widgets` `AddWindowClass` raises `PrimitiveHandle`-leak warnings and checked-API `Continuable` issues (Win32 1813/1402) that would otherwise escalate to a throw escaping an implicitly noexcept `~PrimitiveHandle` and call `std::terminate`.

## Windows api_layer: Win32 entry-point binding

Each `src/platform/os/windows/api_layer/<lib>` module wraps one system DLL with a stateless idiom. Since 5 Nov 2026 the
folder `api_layer/user` also has a purpose standard (policy D18, `docs/agent/DECISIONS.md`): it intends **a full set of
wrapper functions for that DLL's exports**, so a wrapper's published signature must equal the SDK prototype for the export
it binds, and a **declared** export with no wrapper is a gap to be dispositioned. Scope was fixed the same day: the target
set is the exports the SDK header declares, superseded families excluded - exports the header does not declare are not
gaps.
1. `qor_pp_useswinapi(<dllbase>, Name)` binds `Name` at call time from the already loaded image using `GetModuleHandle` + `GetProcAddress`; no CMake link against the system DLL is needed, and the built library should not import it.
2. `Library::Call<RET, Args...>(pFunc, args...)` applies the exception filter around the call and passes SDK argument types verbatim. `Library::voidCall` is the void form.
3. `Win32ErrorHandler _;` runs the exception filter at call sites. `CheckReturn<HRESULT>::TType` / `CheckReturn<BOOL>::TType` raise a `Win32Error` only where zero/false means failure; handle/count/pointer families return raw.

Header-inline variant (D11): if the SDK header defines a `FORCEINLINE` API shim rather than a DLL export, use `qor_pp_usesinlineapi(Name)` plus `Library::inlineCall` / `Library::voidInlineCall`. Call with explicit template arguments and `::` global SDK names, e.g. `Library::voidInlineCall< ::PTP_CALLBACK_ENVIRON >( ::InitializeThreadpoolEnvironment, pcbe )`. Do not bind header-inline entry points through `qor_pp_useswinapi` / `GetProcAddress`.
A/W spelling (D13): export-bound wrappers name the variant explicitly - `qor_pp_useswinapiAW(<dllbase>, Stem)` wherever the SDK has an A/W family, bare `qor_pp_useswinapi` only for entry points that are a single export with no A/W variants. The bare stem is not reliable: `_ATXT(_NAME)` is a nested macro call, so an in-scope SDK `Stem -> StemW` macro is expanded before stringizing and silently picks the entry point; the spelling breaks at run time (`"Missing library function."`) for any stem the module `#undef`s (`user32.h:9-17` removes nine) or where a wrapper's `T` suffix stringizes into the name. Audit bindings from `cl /EP` output of the TU, never from the source text. See `docs/agent/DECISIONS.md` D13 and `src/platform/os/windows/api_layer/user/status.md`.

Audit consequence: an api_layer library that imports its intended system DLL means binding is wrong. A wrapper/header/implementation/export mismatch means either the wrapper set or the audit is wrong; compare both directions.
