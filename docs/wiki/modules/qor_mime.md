---
Type: WikiPage
PageType: module
Title: "qor_mime"
Target: qor_mime
Status: current
LastVerified: 2026-11-20
Claims: 12
Summary: "MIME recognizer expressed as a pass-through pipeline filter: it captures a 16-octet signature window without consuming it, classifies the stream by eleven ordered guards, and answers the data-path calls with the FlowState vocabulary; its EndOfStream branch is unreachable and streams shorter than the window stay unnamed."
Anchors:
  - { kind: in-tree, path: src/framework/data/mime, symbol: qor_mime, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/mime/CMakeLists.txt, anchor: commit:07a6485b94d9070fe1ead8316df67cc226907b8c, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/mime/mime.h, symbol: MIMERecognizerFilter, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/mime/mime.cpp, symbol: TransferOctets, verified: 2026-11-20 }
Sources:
  - hook-07a6485b94-qor_mime
Judges:
  - cmake --build cmakebuild --target qor_mime --parallel 8
---

# qor_mime

"MIME type recognition as a data pipeline filter." (`src/framework/data/mime/purpose.md:3`).
Configured at `src/framework/data/CMakeLists.txt:3`; built SHARED from `qor_mime.cpp mime.cpp`
(`src/framework/data/mime/CMakeLists.txt:3`). The folder is 6 files: 13-line `CMakeLists.txt`,
91-line `mime.h`, 457-line `mime.cpp`, 14-line bootstrap, 32-line `purpose.md`, 252-line
`status.md`.

- Link line names six: `qor_module qor_host qor_current qor_sync qor_signals qor_pipeline`
  (`src/framework/data/mime/CMakeLists.txt:13`); the file sets no version properties, unlike the
  0.5.0/0.0.x versions the sibling framework targets carry.
- `MIMERecognizerFilter : public qor::pipeline::Filter` (`src/framework/data/mime/mime.h:36`)
  in namespace `qor::mime` (`:16`); it is a recognizer, not a transformer - the header and the
  purpose both state the octets pass through unchanged, and the pass-through is one function,
  `TransferOctets` (`mime.cpp:40-78`).
- `ReadFilter` and `WriteFilter` are identical bodies: `Inspect` first, then `TransferOctets`
  (`mime.cpp:16-26`, `:28-38`), so the element classifies whichever way the pipeline is pumped;
  all three data-path calls answer `pipeline::FlowState`, not `bool`, since `commit:07a6485b94`.
- The `MIMEType` enum has twelve values (`mime.h:20-34`): the ten named types, the
  `OctetStream` fallback, and `Unresolved`; `GetTypeName` maps every one (`mime.cpp:426-444`)
  and returns `""` only for `Unresolved` (`:442`).
- `Inspect` captures the leading octets without consuming them: `ReadRequest` then
  `ReadReject` the same amount (`mime.cpp:152-157`), into a window of
  `SIGNATURE_WINDOW_BYTES = 16` (`mime.h:82`); once full, inspection is a no-op (`mime.cpp:127-131`).
- The guards run in a fixed order - png, jpeg, gif, pdf, zip, xml, html, json, javascript,
  plain text, octet-stream (`mime.cpp:167-407`) - and each asks only the octets its own
  signature needs, so a short signature can decide before the window fills. The text markups
  compare ASCII case-folded through the file-local `markupMatch` (`mime.cpp:93-117`).
- `purpose.md` names the work this target exists for - the HTTP TODO, the hand-rolled renderer
  mime-string conversion, `Resource::Type()`'s "maybe mime-type" (`src/framework/data/mime/purpose.md:18-21`) -
  and `mime.h:10-14` cites `purpose.md` and `docs/archive/qor_mime_plan.md`; the plan file exists.
- The only consumer in the tree is `QORTestMIME` (`test/framework/data/mime/CMakeLists.txt:15`,
  configured at `test/CMakeLists.txt:133`); no `src` target links it.
- The judge builds green: `qor_mime.dll` is 92,160 bytes with no warnings from this folder's
  sources (run 20 Nov 2026).

## Failure modes

- The EndOfStream answer is unreachable: the `unitsToTransfer == 0 && sourceBuffer->GetEOS()`
  test (`mime.cpp:62-66`) sits inside `if(unitsToTransfer)` (`:43`), so it can never see zero
  units; a zero-count call leaves `result` at `Empty` (`:42`) and returns it (`:77`), and
  `flow.h` treats `Empty` as live and retryable.
- A stream shorter than the window is never named: the plain text and octet-stream guards both
  demand `m_signatureCount >= SIGNATURE_WINDOW_BYTES` (`mime.cpp:361`, `:404`), so a fully
  pumped 12-byte signature-less stream stays `Unresolved` and `GetTypeName()` answers `""`
  (`:442`) - the opposite of the fallback comment's claim that an application "never sees an
  empty name for a stream it has pumped in full" (`:391-393`).
- A missing buffer reads as retryable: `Inspect` returns `false` when `ReadRequest` yields
  null (`mime.cpp:153`, `:411`) and the filter calls answer `Empty` (`:23`, `:35`);
  `TransferOctets` leaves `Empty` the same way when either buffer is null (`:47`). Neither
  path ever answers `Error`.

## See also

[[qor_pipeline]] [[qor_module]] [[qor_base64encodefilter]] [[qor_stringsource]] [[qor_stringsink]]
