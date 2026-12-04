---
Type: Plan
Title: "Sgml raw text elements"
Parent: "../plan.md"
Level: 2
Cursor: 0
Items:
  - Title: HtmlRawText flag in ConcreteSyntax
    Status: Atomic
    Content:
  - Title: Built-in raw-text element table
    Status: Atomic
    Content:
  - Title: Case-insensitive declared-content scan
    Status: Atomic
    Content:
  - Title: Builder declared-content fallback
    Status: Atomic
    Content:
  - Title: Emitter decl fallback
    Status: Atomic
    Content:
  - Title: QORTestSGML raw-text fixtures
    Status: Atomic
    Content:
  - Title: Build and run QORTestSGML
    Status: Atomic
    Content:
---

## Goal

`qor_sgml` parses and re-emits HTML raw-text element bodies (`script`, `style`, `title`, `textarea`) without a DTD under `HTML_PROFILE`, so `<` and `&` inside them survive parse -> emit (D104), giving the DOM parse entry point correct HTML bodies.

## Context

Inherited from the Parse entry point plan (4 Dec 2026):

- Parent goal: `Document::parse`/`DOMParser` over `parse_sgml(HTML_PROFILE)` plus a DOM-side `serialize`; this item is the prerequisite engine change (D104) that must land before the DOM parse entries are useful on real HTML.
- Locked decisions: D104 (special-case HTML raw-text elements in qor_sgml under `HTML_PROFILE` - user-confirmed 4 Dec 2026), D84 (parse -> model -> emit through the same config), D95 (the emitter sees the sgml tree), D78 (`cmakebuild` only). Sibling items in the parent plan: Sgml raw text elements (this plan), Document::parse and serialize, DOMParser class, Umbrella header wiring, Build gate qor_html.

Evidence of the mechanism to reuse (read 4 Dec 2026):

- `structure/builder.h:448-457`: after each token, if the innermost `OpenElementInfo::Decl` is `CData`/`RcData`, the builder calls `scanner.ReadDeclaredContent(gi, raw)`, appends `NormalizeNewlines(raw)` as one Text child, and closes the element - the whole raw-text path already exists, gated on a DTD decl.
- `structure/builder.h:210`: `const ElementDecl* decl = d_dtd != nullptr ? d_dtd->FindElement(gi) : nullptr;` - null without a DTD, so the path never fires for `HTML_PROFILE` documents.
- `scanner/scanner.h:456-494`: `ReadDeclaredContent(endGi, out)` scans for the exact-case `ETAGO + endGi + TAGC` and copies the body verbatim - no tags, no entities.
- `emit/emitter.h:94-107`: `FindElementDecl(d_dtd, element.GI)`; a `CData`/`RcData` decl emits Text children unescaped (`Utf8FromU32`) - the emit-side twin of the same gate.
- `ElementDecl` (`dtd/dtdmodel.h:51-65`): `Gi`, `DeclContent{ Model, CData, RcData, Empty }`, omit/rank flags - default-constructed with `Gi` + `Content` set is a valid table entry.
- `ConcreteSyntax` (`config/concretesyntax.h:26-67`): plain struct with `constexpr Validate()`; `HTML_PROFILE` (`config/profiles.h:184-192`) copies `SGMLREF` and flips `Features`.
- Name case: `HTML_PROFILE` keeps `NameCaseGeneral = false`, so GIs keep source case; HTML end tags may differ in case (`<SCRIPT>...</script>`).
- Test app: `test/components/formats/sgml/` - `structure_tests.cpp` (capture) and `emit_tests.cpp` (round-trip), per the SgmlDoctypeSupport precedent.

## Decisions

Choices this plan locks:

- `ConcreteSyntax` gains `bool HtmlRawText{ false };` (a dialect flag, not an SGML `FeatureUse` bit); `HTML_PROFILE` sets it true. XML/SGMLREF behavior is unchanged.
- New header `config/htmlelements.h`: a static table of four `ElementDecl`s - `script`, `style` with `Content = RcData`; `title`, `textarea` with `Content = CData` - and `inline const ElementDecl* HtmlRawTextDecl(const std::u32string& gi)` doing case-insensitive ASCII GI lookup. First pass treats all four bodies as raw: no entity expansion even for the `CData` pair (known deviation from HTML5's escapable raw text; entities stay literal and round-trip verbatim).
- `Scanner::ReadDeclaredContent` gains `bool ignoreCase = false`; when true the end-tag search compares ASCII-case-insensitively. DTD-driven callers keep the default.
- Builder: at the decl lookup (`builder.h:210`), when `d_config.HtmlRawText` and the DTD lookup is null, fall back to `HtmlRawTextDecl(gi)`; `OpenElementInfo` gains a `bool RawText` flag set when the decl came from the table, and the post-token path (448-457) passes it as the `ignoreCase` argument. The table decls are static storage, so the `const ElementDecl*` stays valid.
- Emitter: when `d_config.HtmlRawText` and `FindElementDecl(d_dtd, GI)` is null, consult `HtmlRawTextDecl(GI)`; the existing unescaped `CData`/`RcData` branch then fires unchanged.
- Fixtures go in the existing `structure_tests.cpp` and `emit_tests.cpp`; no new test files (SgmlDoctypeSupport precedent).

## HtmlRawText flag in ConcreteSyntax

Edit `src/components/data/formats/sgml/config/concretesyntax.h`: add `bool HtmlRawText{ false };` to the struct; edit `config/profiles.h`: `HTML_PROFILE` sets `cs.HtmlRawText = true;`. No `Validate()` change.

## Built-in raw-text element table

Create `src/components/data/formats/sgml/config/htmlelements.h`: license header and `// doc: docs/src/components/data/formats/sgml/config/htmlelements.md` mirror line, the four-entry static `ElementDecl` table, and `HtmlRawTextDecl` with case-insensitive ASCII comparison.

## Case-insensitive declared-content scan

Edit `scanner/scanner.h`: `ReadDeclaredContent(const std::u32string& endGi, std::u32string& out, bool ignoreCase = false)`; the end-tag compare loop (476-483) folds ASCII case when the flag is set.

## Builder declared-content fallback

Edit `structure/builder.h`: the `builder.h:210` lookup falls back to `HtmlRawTextDecl(gi)` when `d_config.HtmlRawText` and no DTD decl; add `bool RawText` to `OpenElementInfo`; the post-token block (448-457) passes `info.RawText` as the `ignoreCase` argument.

## Emitter decl fallback

Edit `emit/emitter.h`: in `EmitElement`, when `FindElementDecl` returns null and `d_config.HtmlRawText`, use `HtmlRawTextDecl(element.GI)` as `decl`; include `config/htmlelements.h`.

## QORTestSGML raw-text fixtures

Add to `test/components/formats/sgml/structure_tests.cpp`: `HTML_PROFILE` parse of `<div><script>if (a < b && c) {}</script></div>` yields the script element with one Text child holding the body verbatim; `<STYLE>` opened uppercase closed `</style>` still captures (case-insensitive end tag); a `<title>a &amp; b</title>` body stays literal. Add to `emit_tests.cpp`: the same documents round-trip with the bodies unescaped. XML/SGMLREF parses are unaffected.

## Build and run QORTestSGML

Gate run (D78): `cmake --build cmakebuild --target QORTestSGML --config Debug` then run `cmakebuild/test/components/formats/sgml/Debug/QORTestSGML.exe`. Stop condition: exit 0 with the new raw-text cases passing and existing sgml cases still passing.
