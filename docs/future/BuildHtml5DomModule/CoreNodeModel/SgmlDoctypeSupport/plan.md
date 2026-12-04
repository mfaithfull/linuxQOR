---
Type: Plan
Title: "Sgml doctype support"
Parent: "../plan.md"
Level: 2
Cursor: 5
Items:
  - Title: Doctype kind in document.h
    Status: Atomic
    Content:
  - Title: Builder doctype capture
    Status: Atomic
    Content:
  - Title: Emitter doctype output
    Status: Atomic
    Content:
  - Title: QORTestSGML doctype fixtures
    Status: Atomic
    Content:
  - Title: Build and run QORTestSGML
    Status: Atomic
    Content:
---

## Goal

`qor_sgml` captures `<!DOCTYPE ...>` as a document child node and re-emits it, so doctypes survive parse -> mutate -> emit (D101), giving the DOM `DocumentType` node real sgml storage.

## Context

Inherited from the Core node model plan (4 Dec 2026):

- Parent goal: the DOM core classes in `qor::data::html` over sgml storage with stable identity and real tree surgery; this item is the prerequisite engine change (D101) that item `DocumentFragment and DocumentType` depends on.
- Locked decisions: D95 (DOM wrappers over sgml structs, emitter sees the sgml tree), D101 (extend qor_sgml rather than stub or DOM-side-store the doctype), D78 (`cmakebuild` only), D84 (parse -> model -> emit round-trip). Sibling items in the parent plan: Sgml doctype support (this plan), Node base class, Character data leaves, Element and Attr, DocumentFragment and DocumentType, Document and identity cache, Build gate qor_html.

Evidence (read 4 Dec 2026):

- `structure/builder.h:298-300`: `case TokenKind::DeclOpen: case TokenKind::DeclClose: break;` - declaration containers in the instance are discarded today; the scanner emits `DeclOpen`/`DeclClose` with nesting (mdmode.h).
- `dtd/prolog.h:159` `ParseDoctype(body, pos, error)` already parses a doctype from declaration-body tokens (keyword + name + external identifier) for the DTD prolog - the token-level approach to mirror.
- `dtd/dtdmodel.h:103` `DoctypeDecl { std::u32string Name; ExternalIdentifier External; }`; `entities/entitymodel.h:31` `ExternalIdentifier { bool IsPublic; std::u32string PublicId, SystemId; }`. `model/document.h` already includes `dtd/dtdmodel.h`.
- `emit/emitter.h:75-84`: the child-node switch over `NodeKind` (Element/Text/Comment/PI) - the Doctype case joins it.
- Unaffected switches: `validate/validity.h:52,99` skip non-Element nodes; `emit/minimize.h:24` tests only Text children; `model/document.h:64` `Root()` looks only for Element.
- Test app: `test/components/formats/sgml/` - `QORTestSGML` executable, per-area files including `structure_tests.cpp` and `emit_tests.cpp` (all listed in its `CMakeLists.txt` line 5).

## Decisions

Choices this plan locks:

- `enum class NodeKind` gains `Doctype`; `struct Node` gains `std::shared_ptr<DoctypeDecl> Doctype;` - reuse the existing `DoctypeDecl`, no new struct.
- Builder: on `DeclOpen`, collect body tokens to the matching `DeclClose` with a depth counter (as `prolog.h` `CollectBody` does); if the first Text token is `U"DOCTYPE"` **and** the root element has not been seen, parse name + optional `PUBLIC "id" ["sysid"]` / `SYSTEM "sysid"` into a `DoctypeDecl` (mirroring `prolog.h:ParseDoctype`'s token handling) and attach a `Kind::Doctype` leaf; otherwise discard as today (`<!SGML` declarations, stray declarations). Only the first pre-root DOCTYPE is recorded.
- Emitter: `case NodeKind::Doctype:` emits `<!DOCTYPE Name` + (`IsPublic` ? ` PUBLIC "PublicId"` plus optional ` "SystemId"` : `SystemId` non-empty ? ` SYSTEM "SystemId"` : "") + `>`.
- Fixtures go in the existing `structure_tests.cpp` (capture) and `emit_tests.cpp` (round-trip); no new test files.

## Doctype kind in document.h

Edit `src/components/data/formats/sgml/model/document.h`: add `Doctype` to `NodeKind` and `std::shared_ptr<DoctypeDecl> Doctype;` to `Node`. No other model change.

## Builder doctype capture

Edit `src/components/data/formats/sgml/structure/builder.h`: replace the discarding `case TokenKind::DeclOpen:` (line 298) with the locked capture logic - depth-counted body collection, `DOCTYPE` keyword test gated on `!d_rootSeen`, name + external-identifier parse into `DoctypeDecl`, attach a `Kind::Doctype` node into the current sibling list (extend `AttachLeaf` or build the `Node` inline). `DeclClose` alone stays discarded.

## Emitter doctype output

Edit `src/components/data/formats/sgml/emit/emitter.h`: add the `NodeKind::Doctype` case to the child switch (line 75) emitting the locked `<!DOCTYPE ...>` form; `<!`/`>` come from the config's declared delimiters where the emitter already uses them.

## QORTestSGML doctype fixtures

Add cases to `test/components/formats/sgml/structure_tests.cpp`: `HTML_PROFILE` parse of `<!DOCTYPE html><html><p>x</p></html>` yields `Children[0].Kind == NodeKind::Doctype` with `Doctype->Name == U"html"`; a `PUBLIC` id variant fills `External`; a `<!SGML` declaration and a post-root `<!DOCTYPE>` are still discarded. Add to `emit_tests.cpp`: parse -> emit round-trips the doctype text.

## Build and run QORTestSGML

Gate run (D78): `cmake --build cmakebuild --target QORTestSGML --config Debug` (configure already done by the parent skeleton gate; re-configure if CMakeLists changed - it does not) then run `cmakebuild/test/components/formats/sgml/Debug/QORTestSGML.exe`. Stop condition: exit 0 with the new doctype cases passing; existing sgml cases still pass.
