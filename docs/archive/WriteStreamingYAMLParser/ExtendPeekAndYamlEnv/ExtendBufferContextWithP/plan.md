---
Type: Plan
Title: "Extend BufferContext with the peek trio"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Add GetItems to Buffer
    Status: Atomic
    Content:
  - Title: Add the trio to buffercontext.h
    Status: Atomic
    Content:
  - Title: Build and re-run the JSON gate
    Status: Atomic
    Content:
---

# Extend BufferContext with the peek trio

Slug: `ExtendBufferContextWithP` - from "Extend BufferContext with the peek trio" (`the` dropped, PascalCased, 31 chars, capped at 24: tail `eekTrio` dropped). Siblings in `../plan.md`: `Add the tag field to model::yaml::Value`, `Repair and extend parser/env.h`, `Repair and extend parser/env.cpp`, `Link the env into the module and re-run the gates`.

## Goal

Land the framework-side multi-item peek surface (`Buffer::GetItems` + the `BufferContext` trio) so `YamlEnv` can later re-read the same window, with the JSON path proven unregressed.

## Context

Inherited from `../plan.md` (Level 1): peek trio lives in `buffercontext.h`/`buffer.*`, NOT a YAML-local ring buffer; `Ensure` never reads past what the context already holds; gates green throughout (parent D9); framework buffer is SHARED with the JSON path, so this plan's own gate is JSON exit 0. Atomic tolerance (root D16): `.h`/`.cpp` pair = one artifact; build + gates = one action. Prerequisite: `RebuildComponentSkeleton` baseline green. Sibling plans: this one refines item 1; item 4 (`env.cpp`) refines to `./RepairAndExtendParserEnvC/plan.md`.

## Add GetItems to Buffer

Atomic: one artifact pair `src/framework/data/pipeline/buffer.{h,cpp}`.

Add `GetItems(pod_t*& data, size_t& count)` returning the contiguous readable run, clamped by unread count AND ring-wrap (never hands out a span that crosses the ring boundary). Match the existing Buffer member conventions (const-correctness, `pod_t` typedef usage).

Stop condition: pair carries the method; no other Buffer behavior changed (`git diff --stat` over the pair shows only the addition).

## Add the trio to buffercontext.h

Atomic: one file `src/framework/data/pipeline/buffercontext.h`.

Add `GetItems(pod_t*& data, size_t& count)`, `UnreadCount()`, `ConsumeItems(size_t)` - all delegating to the buffer, same clamping semantics.

Stop condition: trio declared/defined; delegation is the only change.

## Build and re-run the JSON gate

Atomic: one gate action (build + runs, root D16).

`cmake --build cmakebuild --target QORTestJSON QORTestYAML --config Debug`; grep build output `"\\): error|fatal error|Build FAILED"`; run `.\QORTestJSON.exe` from its Debug dir (raised timeout) and `.\QORTestYAML.exe` from `cmakebuild\test\components\protocols\yaml\Debug`.

Stop condition: grep empty, JSON exit 0, `Covered: 40/40` still printed - the peek surface is inert beside the HEAD scanner.
