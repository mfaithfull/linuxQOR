---
Type: Plan
Title: "Range and Selection"
Parent: "../plan.md"
Level: 1
Cursor: 4
Items:
  - Title: Range boundary and query API
    Status: Atomic
    Content:
  - Title: Range mutation API
    Status: Atomic
    Content:
  - Title: Selection and getSelection
    Status: Atomic
    Content:
  - Title: Build gate qor_html
    Status: Atomic
    Content:
---

## Goal

`Range` (live boundary points, query surface, mutation surface) and a single-range `Selection` behind `Document::getSelection()` in `qor_html` - the last D100-deferred category (D134).

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: complete the D100-deferred HTML5 DOM interface categories on the finished `qor_html` module; this plan is the sixth root item, after the qor_css prerequisites, Collections and DOM views, Node text and markup (whose fragment machinery this reuses), CSS style attribute, and Traversal and selectors, before Events and dispatch.
- Locked decisions: D134 (Range/Selection in scope), D135 (live views - Range boundary points are live like the collections), D100's original deferral closed here. Inherited from html5dom: D95 (mutations edit sgml `Children` in place), D96, D97, D102 (`qor::Serious` misuse; cross-document surgery already throws), D108-adjacent text handling. Inherited: D69, D78, D86.
- Sibling state: Collections and DOM views (Refined - `NodeList` handles); Node text and markup (Refined - `Document::parseFragment`, fragment splice path); identity cache re-key helpers (`adjustLeafIndices`, `removeLeafWrapperAt`, `attachDetachedLeaf`, `insertFragmentBefore`) are the mutation machinery Range edits must reuse.

Evidence (read 4 Dec 2026):

- `Document` already owns per-document helper objects with wrapper lifetime (`d_fragments` for `DocumentFragment`s); `DocumentFragment` owns a DOM-side `std::vector<sgml::Node>` child storage.
- Tree surgery (`Node::appendChild`/`insertBefore`/`removeChild`/`replaceChild`) edits sgml `Children` vectors and re-keys the leaf cache; detached leaves move their `sgml::Node` struct into wrapper storage (`d_detachedNode`).
- Text nodes are `sgml::Node{ Kind::Text, Text }` entries in the parent's `Children`; a text offset is an index into `sgml::Node::Text`; adjacent `Text` siblings are never merged (CoreNodeModel decision), so splitting a text node is safe.

## Decisions

Choices this plan locks:

- **Files** (D69): `html/ranges/range.h/.cpp`, `html/ranges/selection.h/.cpp` + a real `purpose.md` for the new directory; license header + `// doc:` mirror lines; the `.cpp` files join the `qor_html` sources.
- **`Range` lifetime and points**: created only by `Document::createRange() -> Range*`, owned by the `Document` (a `d_ranges` vector beside `d_fragments`); boundary points are live `(Node* container, std::size_t offset)` pairs (D135) - a container wrapper stays valid through detach/re-attach exactly as `Node` handles do; every accessor re-validates the point (offset <= child count for parents, <= text length for text nodes) and throws `qor::Serious` on a stale/invalid point (D102). Cross-document ranges (containers in different `Document`s) are rejected at set time (D102).
- **Query surface**: `startContainer`/`startOffset`/`endContainer`/`endOffset` get/set, `collapsed()`, `commonAncestorContainer()`, `compareBoundaryPoints(how, range)` with `enum class CompareHow { StartToStart, StartToEnd, EndToStart, EndToEnd }`, `comparePoint(node, offset)`, `intersectsNode(node)`, `isPointInRange(node, offset)`, `cloneRange()`, `detach()` no-op; `selectNode(node)`/`selectNodeContents(node)`/`setStart`/`setEnd`/`collapse(toStart)` with the spec's ordering normalization (end before start swaps).
- **Mutation surface** (all edit sgml storage in place through the existing surgery/re-key machinery): `deleteContents()`, `extractContents() -> DocumentFragment*`, `cloneContents() -> DocumentFragment*`, `insertNode(Node*)` (splitting the text node when the point is inside text), `surroundContents(Node*)` (throws `qor::Serious` when the range partially selects a non-text node, per spec), `cloneNode`-style deep copies for `cloneContents` reusing `Document::cloneSgmlElement`. Text splitting creates adjacent `Text` siblings - allowed (no-merge decision).
- **`Selection`**: one per `Document`, `Document::getSelection() -> Selection&` (owned member); single-range model - `rangeCount()` (0/1), `getRangeAt(0)`, `addRange(range)` (replaces any existing; spec's multi-range model deviated, recorded), `removeRange`, `removeAllRanges`, `isCollapsed`, `toString()` (concatenated text of the range), `anchorNode`/`anchorOffset`/`focusNode`/`focusOffset` derived from the stored range's endpoints. No rendering, no user-selection semantics.

## Range boundary and query API

Create `html/ranges/range.h/.cpp` with the boundary storage, validation, and the full query surface per Decisions; edit `model/document.h/.cpp` for `createRange()` + `d_ranges`. Stop condition: `qor_html` compiles with `Range` in place.

## Range mutation API

Extend `html/ranges/range.cpp` with `deleteContents`/`extractContents`/`cloneContents`/`insertNode`/`surroundContents` per Decisions, reusing the `Document` surgery helpers (`friend Document` or public helpers as the CoreNodeModel plan shaped them).

## Selection and getSelection

Create `html/ranges/selection.h/.cpp` per Decisions; edit `model/document.h/.cpp`: `Selection& getSelection()` and the owned member.

## Build gate qor_html

Add `test/components/formats/html/range_tests.cpp` (wire into the QORTestHTML `CMakeLists.txt` + `main.cpp` factory): boundary set/get + ordering normalization + cross-document/stale-point throws; `commonAncestorContainer`/`comparePoint`/`intersectsNode`; `extractContents`/`deleteContents`/`cloneContents` across partial-text and multi-element spans (results checked by DOM shape, and `extractContents` output re-inserted and `serialize`-checked); `insertNode` text split; `surroundContents` success + throw; `getSelection` single-range behavior and `toString`. Gate run (D78): build `qor_html QORTestHTML`, run `QORTestHTML.exe`. Stop condition: exit 0 with the range fixtures included.

## Done

Complete (5 Dec 2026): gate `QORTestHTML.exe` 66/66 exit 0.

- `html/ranges/`: `range.h/.cpp` (live `(Node*, offset)` points re-validated on every accessor; `CompareHow` enum; ordering normalization on `setStart`/`setEnd`; `deleteContents`/`extractContents`/`cloneContents`/`insertNode` text-split path/`surroundContents` with the partial-non-text-node throw), `selection.h/.cpp` (single-range model: `rangeCount` 0/1, `addRange` replaces, anchor/focus derived from the stored range endpoints, `toString()` concatenates range text), `purpose.md`.
- `Document`: `createRange()` (owned in `d_ranges`), `getSelection()` (owned member), private Range helpers `childStorageOf`/`sgmlCopyOf`/`deepCopyOf`/`fragmentChildrenOf`, `friend class Range`.
- Deviations/fixes found while gating: `Selection` is single-range (spec multi-range model deviated, per Decisions); `Document::sgmlCopyOf` had to special-case `Element` wrappers — element wrappers carry `d_index = max()` so `constSgmlNode()` returns null for them, and the copy takes the wrapper's `d_element` shared_ptr directly (shallow, correct for move semantics; `deepCopyOf` already handled Elements); `Document::removeLeafWrapperAt` must capture the `sgml::Node` into `d_detachedNode` before the caller erases the storage entry, otherwise detached leaf data is lost.
