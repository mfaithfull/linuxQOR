---
Type: Plan
Title: "CSS object model"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Write rulemodel.h
    Status: Atomic
    Content:
  - Title: Write declaration.h
    Status: Atomic
    Content:
  - Title: Write qualifiedrule.h and atrule.h
    Status: Atomic
    Content:
  - Title: Write stylesheet.h
    Status: Atomic
    Content:
  - Title: Aggregate model headers in css.h
    Status: Atomic
    Content:
  - Title: Build qor_css with model headers
    Status: Atomic
    Content:
---

## Goal

The `qor::data::model::css` classes — `Stylesheet`, `Rule`/`RuleType`, `QualifiedRule`, `AtRule`, `Declaration` — with structural `operator==`, compiling inside `qor_css`.

## Resume

Cursor 0: `Write rulemodel.h` is the first unexecuted item.

## Context

Parent goal: a new `qor_css` component at `src/components/data/formats/css` that parses CSS stylesheets into an object model and regenerates CSS text from that model, mirroring the parser/generator/model shape of `qor_json`, gated by a `QORTestCSS` test app: parse validation first, then round-trip model-equality validation.

Parent locked decisions (linked, not restated): D112 (location, target `qor_css`, namespaces `qor::data::{model,parser,generator}::css`), D113 (CSS Syntax L3 normative; CSSOM shapes the object model only), D114 (first-pass scope: stylesheet -> rules -> declarations; preludes/values as decoded raw text), D115 (`std::u32string` text), D116 (parser mirrors json), D117 (generator mirrors json, §9 serialization), D118 (structural `operator==`, round-trip gate `model == reparsed_model`), D119 (`QORTestCSS`). Inherited: D69 (one substantial class per file), D78 (`cmakebuild` only), D84, D86, D96.

Sibling titles: Module skeleton and build (Refined — `CMakeLists.txt`, `css.cpp` stamp TU, `purpose.md`, `model/`/`parser/`/`generator/` layout exist), CSS parser, CSS generator, QORTestCSS test app, Round-trip validation, Deferred CSS categories.

Evidence (read 4 Dec 2026): the json model (`src/components/data/formats/json/model/`) is header-only — `valuemodel.h` holds the `ValueType` enum plus the `ValueModel` base with a virtual `GetType()`; `object.h`/`array.h` hold `std::vector<ref_of<...>::type>` members; no `operator==` exists anywhere in the json model, so D118 is new ground. The repo builds with `CMAKE_CXX_STANDARD 20` (root `CMakeLists.txt:7`), so defaulted `operator==` is available for pure-value classes. The html module shows the aggregation-header pattern: `html.h` includes every public header and the stamp TU `html.cpp` includes `html.h`, so the whole public surface is compile-checked by the library build.

## Decisions

Locked by this plan 4 Dec 2026 (user-confirmed), recorded in `docs/agent/DECISIONS.md`:

- D120: value-semantics ownership — text and `Declaration`s by value, child rules via `std::vector<std::unique_ptr<Rule>>`; no `ref_of`/`polymorphic`; move-only containers, copy/clone deferred.
- D121: `AtRule` block content is two vectors (nested rules + declarations); `Declaration` is standalone, not a `Rule` subtype.

Equality mechanism (settled here, not a D-entry): `Declaration` uses a defaulted `operator==` (C++20, all members are values). `Rule` subclasses implement a protected `virtual bool equals(const Rule&) const` that `static_cast`s after the free `operator==(const Rule&, const Rule&)` has compared `GetType()`; `Stylesheet` compares its rule vector element-wise through that free operator.

## Write rulemodel.h

Create `src/components/data/formats/css/model/rulemodel.h` mirroring json's `valuemodel.h`: license header + `// doc: docs/src/components/data/formats/css/model/rulemodel.md`, include guard `QOR_PP_H_DATA_CSS_MODEL_RULEMODEL`, namespace `qor::data::model::css`, `enum class RuleType { qualified, at }`, and abstract `class Rule` with virtual destructor, pure virtual `RuleType GetType() const`, protected pure virtual `bool equals(const Rule& other) const`, plus free `operator==(const Rule&, const Rule&)` (false on type mismatch, else `a.equals(b)`) and `operator!=` — `Rule` declares `friend bool operator==(const Rule&, const Rule&);` so the free operator can call the protected `equals()`. Header-only, no `.cpp` (json model precedent). Stop condition: the file exists and `Select-String -Pattern "enum class RuleType"` prints the enum line.

## Write declaration.h

Create `src/components/data/formats/css/model/declaration.h`: `class Declaration` with `std::u32string m_name`, `std::u32string m_value`, `bool m_important`, a default constructor and a three-argument constructor, and `bool operator==(const Declaration&) const = default;` (D118/D120). Standalone class, no base (D121). Stop condition: the file exists and `Select-String -Pattern "operator=="` prints the defaulted line.

## Write qualifiedrule.h and atrule.h

Create `src/components/data/formats/css/model/qualifiedrule.h` — `class QualifiedRule : public Rule` with `std::u32string m_selector`, `std::vector<Declaration> m_declarations`, `GetType()` returning `RuleType::qualified`, and `equals()` comparing selector and declaration vector — and `src/components/data/formats/css/model/atrule.h` — `class AtRule : public Rule` with `std::u32string m_name`, `std::u32string m_prelude`, `std::vector<std::unique_ptr<Rule>> m_rules`, `std::vector<Declaration> m_declarations`, `GetType()` returning `RuleType::at`, and `equals()` comparing name, prelude, both vectors (rules element-wise via the free `operator==` on `*a`/`*b`). Move-only (D120). Stop condition: both files exist and `Select-String -Pattern "public Rule"` over the two files prints one line each.

## Write stylesheet.h

Create `src/components/data/formats/css/model/stylesheet.h`: `class Stylesheet` with `std::vector<std::unique_ptr<Rule>> m_rules`, a defaulted move constructor/assignment, and a member `bool operator==(const Stylesheet&) const` comparing size then element-wise `*a == *b` (D118). Stop condition: the file exists and `Select-String -Pattern "class Stylesheet"` prints the class line.

## Aggregate model headers in css.h

Create `src/components/data/formats/css/css.h` mirroring `html.h`: guard `QOR_PP_H_COMPONENTS_DATA_FORMATS_CSS_CSS`, `#include "src/configuration/configuration.h"`, then the five model headers (`rulemodel.h`, `declaration.h`, `qualifiedrule.h`, `atrule.h`, `stylesheet.h`), and an empty `namespace qor { namespace data { namespace css { }}}` block; add `#include "src/components/data/formats/css/css.h"` to `css.cpp` after the module include if the skeleton did not already create it. This is what compile-checks the header-only model in the library build. Stop condition: `css.h` exists and `Select-String -Pattern "css.h" src/components/data/formats/css/css.cpp` prints the include line.

## Build qor_css with model headers

Build in `cmakebuild` (D78): `cmake --build cmakebuild --target qor_css`. Because `css.cpp` includes `css.h`, this compiles every model header. Stop condition: the build prints `qor_css` (or `qor_css.dll`) with no errors.
