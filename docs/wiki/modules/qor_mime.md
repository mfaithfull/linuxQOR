---
Type: WikiPage
PageType: module
Title: "qor_mime"
Target: qor_mime
Status: current
LastVerified: 2026-11-25
Claims: 13
Summary: "MIME recognizer expressed as a pass-through pipeline filter: it captures a 16-octet signature window without consuming it, classifies the stream by twelve ordered guards, and answers the data-path calls with the FlowState vocabulary; its EndOfStream branch is unreachable and a signature-less stream shorter than the window stays unnamed."
Anchors:
  - { kind: in-tree, path: src/framework/data/mime, symbol: qor_mime, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/mime/CMakeLists.txt, anchor: commit:07a6485b94d9070fe1ead8316df67cc226907b8c, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/mime/mime.h, symbol: MIMERecognizerFilter, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/mime/mime.cpp, symbol: TransferOctets, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/mime/CMakeLists.txt, anchor: commit:e786acd0ecd051ac147335d2cca0d81902e786ee, verified: 2026-11-25 }
Sources:
  - hook-07a6485b94-qor_mime
  - hook-e786acd0ec-qor_mime
Judges:
  - cmake --build cmakebuild --target qor_mime --parallel 8
---

# qor_mime

"MIME type recognition as a data pipeline filter." (`src/framework/data/mime/purpose.md:3`).
Configured at `src/framework/data/CMakeLists.txt:3`; built SHARED from `qor_mime.cpp mime.cpp`
(`src/framework/data/mime/CMakeLists.txt:3`). The folder is 6 files: 13-line `CMakeLists.txt`,
93-line `mime.h`, 493-line `mime.cpp`, 14-line bootstrap, 33-line `purpose.md`, 282-line
`status.md`.

- Link line names six: `qor_module qor_host qor_current qor_sync qor_signals qor_pipeline`
  (`src/framework/data/mime/CMakeLists.txt:13`); the file sets no version properties, unlike the
  0.5.0/0.0.x versions the sibling framework targets carry.
- `MIMERecognizerFilter : public qor::pipeline::Filter` (`src/framework/data/mime/mime.h:38`)
  in namespace `qor::mime` (`:17`); it is a recognizer, not a transformer - the header and the
  purpose both state the octets pass through unchanged, and the pass-through is one function,
  `TransferOctets` (`mime.cpp:41-79`).
- `ReadFilter` and `WriteFilter` are identical bodies: `Inspect` first, then `TransferOctets`
  (`mime.cpp:17-27`, `:29-39`), so the element classifies whichever way the pipeline is pumped;
  all three data-path calls answer `pipeline::FlowState`, not `bool`, since `commit:07a6485b94`.
- The `MIMEType` enum has thirteen values (`mime.h:21-36`): the eleven named types, the
  `OctetStream` fallback, and `Unresolved`; `GetTypeName` maps every one (`mime.cpp:461-480`)
  and returns `""` only for `Unresolved` (`:478`).
- `Inspect` captures the leading octets without consuming them: `ReadRequest` then
  `ReadReject` the same amount (`mime.cpp:153-158`), into a window of
  `SIGNATURE_WINDOW_BYTES = 16` (`mime.h:84`); once full, inspection is a no-op (`mime.cpp:128-132`).
- The guards run in a fixed order - png, jpeg, gif, pdf, zip, xml, html, json, javascript,
  yaml, plain text, octet-stream (`mime.cpp:168-442`) - and each asks only the octets its own
  signature needs, so a short signature can decide before the window fills. The text markups
  compare ASCII case-folded through the file-local `markupMatch` (`mime.cpp:94-118`).
- The YAML guard (plan step 18, `mime.cpp:362-378`) has no magic number to ask for, so it reads
  two leading signatures - `---` followed by space, tab, line feed or carriage return, or
  `%YAML ` - by plain octet compare, not `markupMatch`, and sits after the JavaScript guards so
  the text default cannot claim a YAML stream first.
- `purpose.md` names the work this target exists for - the HTTP TODO, the hand-rolled renderer
  mime-string conversion, `Resource::Type()`'s "maybe mime-type" (`src/framework/data/mime/purpose.md:18-21`) -
  and `mime.h:11-15` cites `purpose.md` and `docs/archive/qor_mime_plan.md`; the plan file exists.
- The only consumer in the tree is `QORTestMIME` (`test/framework/data/mime/CMakeLists.txt:15`,
  configured at `test/CMakeLists.txt:134`); no `src` target links it.
- The judge builds green: `qor_mime.dll` is 92,160 bytes with no warnings from this folder's
  sources (run 25 Nov 2026).

## Failure modes

- The EndOfStream answer is unreachable: the `unitsToTransfer == 0 && sourceBuffer->GetEOS()`
  test (`mime.cpp:63-67`) sits inside `if(unitsToTransfer)` (`:44`), so it can never see zero
  units; a zero-count call leaves `result` at `Empty` (`:43`) and returns it (`:78`), and
  `flow.h` treats `Empty` as live and retryable.
- A signature-less stream shorter than the window is never named: the plain text and
  octet-stream guards both demand `m_signatureCount >= SIGNATURE_WINDOW_BYTES` (`mime.cpp:396`,
  `:439`), so a fully pumped 12-byte signature-less stream stays `Unresolved` and
  `GetTypeName()` answers `""` (`:478`) - the opposite of the fallback comment's claim that an
  application "never sees an empty name for a stream it has pumped in full" (`:428-429`).
- A missing buffer reads as retryable: `Inspect` returns `false` when `ReadRequest` yields
  null (`mime.cpp:153`, `:446`) and the filter calls answer `Empty` (`:24`, `:36`);
  `TransferOctets` leaves `Empty` the same way when either buffer is null (`:48`). Neither
  path ever answers `Error`.

## See also

[[qor_pipeline]] [[qor_module]] [[qor_base64encodefilter]] [[qor_stringsource]] [[qor_stringsink]]
