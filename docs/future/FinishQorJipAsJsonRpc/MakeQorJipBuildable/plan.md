---
Type: Plan
Title: "Make qor_jip buildable"
Parent: ../plan.md
Level: 1
Cursor: 5
Items:
  - Title: Strip dead parser wiring from the service filter
    Status: Atomic
    Content:
  - Title: Strip dead parser wiring and echo graft from the response filter
    Status: Atomic
    Content:
  - Title: Fix the jip CMakeLists source list
    Status: Atomic
    Content:
  - Title: Register the jip subdirectory
    Status: Atomic
    Content:
  - Title: Build gate for qor_jip
    Status: Atomic
    Content:
---

## Goal

`qor_jip` configures and builds green as the string-placeholder echo skeleton: phantom sources and dead parser wiring removed, the target registered in the build.

## Resume

Execute from item 0. Items 1-2 cut the dead wiring, 3-4 fix registration, 5 is the gate.

## Context

Inherited from the parent plan (`docs/future/FinishQorJipAsJsonRpc/plan.md`): finish qor_jip as a JSON-RPC over TCP library on the qor_http pattern. Locked decisions D87-D90. Sibling items: Adopt the JSON model; Server request parser; Server response generator; Registry and RPC dispatch; Client response filter; Example and integration gate.

Evidence: `CMakeLists.txt:3-5` lists `jipresponseparser.cpp`/`jiprequestparser.cpp` (absent); `jipservicefilter.h:8-10` includes `src/components/data/parser/context.h` + `requestnode.h` (absent) and declares `m_sourceContext`/`m_requestParser` members used at `jipservicefilter.cpp:19-24,32-39,58-59`; `jipresponsefilter.h:8-11` includes `context.h`, commented `jipresponseparser.h`/`responsenode.h`, and `echoresponse.h` (absent in jip — the echo copy at `src/components/protocols/echo/echoresponse.h`); `jipresponsefilter.cpp:17-20,29-35,53-54` reference a `response` state and `ResponseNode` that do not exist. `src/components/protocols/CMakeLists.txt` has no `add_subdirectory(jip)`. Module recipe: `docs/agent/add_module.md`; `qor_jip.cpp` already matches its singleton template.

## Decisions

Inherited: D87 (self-delimiting framing — the parser wiring returns in the ServerRequestParser sibling, not here), D88 (keep name/location), D69 (one class per file), D78 (`cmakebuild`).

Local: this pass makes the skeleton honest, not functional — both filters become plain byte passthrough `InlineFilter<byte>`s (write-through of `m_sourceBuffer` to `m_sinkBuffer`), keeping the `JipRequest`/`JipResponse` headers untouched for the AdoptJsonModel sibling. No `// doc:` lines are added to files this plan does not edit (AGENTS.md: no retrofit).

## Strip dead parser wiring from the service filter

Edit `jipservicefilter.h` + `jipservicefilter.cpp` (2 units): drop the `context.h`/`requestnode.h` includes, the `m_sourceContext`/`m_requestParser` members, the `request`-state construction in the ctor, the `FinalParse`/`IsComplete`/`PopNode` block in `WriteAcknowledge`, and the re-arm tail in `HandleRequest`. `WriteAcknowledge` becomes: acknowledge `itemCount` into `m_sourceBuffer`, copy the unread bytes straight to `m_sinkBuffer` (`WriteRequest`/`memcpy`/`WriteAcknowledge`), set `itemCount` to `m_sinkBuffer.UnreadCount()` (the InlineFilter contract, `httpservicefilter.cpp:86-91`), return `m_sourceBuffer.WriteCapacity()`. Add the `// doc: docs/src/components/protocols/jip/jipservicefilter.md` line after the license header in both files.

Stop: `grep -n "requestParser\|requestnode\|parser::Context" jipservicefilter.*` prints 0 matches.

## Strip dead parser wiring and echo graft from the response filter

Edit `jipresponsefilter.h` + `jipresponsefilter.cpp` (2 units): drop the `context.h` include, the commented `jipresponseparser.h`/`responsenode.h` lines, the `echoresponse.h` include, the `m_sourceContext`/`m_responseParser` members, the `response`-state construction, the parse block in `WriteAcknowledge`, and the re-arm tail in `HandleResponse`; same byte-passthrough body as the service filter. Add the `// doc: docs/src/components/protocols/jip/jipresponsefilter.md` line after the license header in both files.

Stop: `grep -n "echoresponse\|responseParser\|responsenode" jipresponsefilter.*` prints 0 matches.

## Fix the jip CMakeLists source list

Edit `src/components/protocols/jip/CMakeLists.txt` (1 unit): remove `jipresponseparser.cpp` and `jiprequestparser.cpp` from `add_library` so the list is exactly `qor_jip.cpp jipprotocol.cpp jipresponsefilter.cpp jipservicefilter.cpp`.

Stop: every `.cpp` named in the file exists on disk (re-read prints 4 sources, 0 missing).

## Register the jip subdirectory

Edit `src/components/protocols/CMakeLists.txt` (1 unit): add `add_subdirectory(jip)` after `add_subdirectory(http)`.

Stop: re-read shows 5 `add_subdirectory` lines including `jip`.

## Build gate for qor_jip

`cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target qor_jip` (D78).

Stop: configure lists the `qor_jip` target; build exits 0 with no `error C`/`LNK`; `qor_jip.dll` + `qor_jip.lib` exist under `cmakebuild`.
