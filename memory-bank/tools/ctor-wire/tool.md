---
Type: Tool
Scripts:
  - File: tools/ctor-wire/collapse-ctor.ps1
    Usage: "-StatesRoot <dir holding wire.h> -DocRoot <docs/src mirror root> -Files <cpp file list> (all required)"
    Output: "rewrites the named files in place; per-file OK/SKIP/FAIL lines plus VERDICT to stdout; exit 1 on any FAIL"
---

# ctor-wire

## What it does

Collapses the yaml state ctor wiring boilerplate
(`Enter = [this](){ Run(); }; Resume = [this](){ Run(); };`) into one
`WireRun(*this, &Class::Run);` call, inserts the relative `wire.h`
include after the file's own-header include, and adds the `// doc:`
line after the license header when missing. Idempotent: files without
the boilerplate are SKIPped, an already-present include or doc line is
not duplicated.

## Contract

- All three args are required; no default encodes a task.
- `-StatesRoot` is the directory holding `wire.h`; the include path and
  the doc path are computed from it, so the tool is not tied to yaml.
- `-DocRoot` is the docs tree root the `// doc:` line points under
  (e.g. `docs/src/components/protocols/yaml/parser/states`).
- The class name is taken from the file's base name and must have a
  matching `name::name(` ctor in the file; a file whose ctor shape or
  boilerplate shape does not match is FAILed and left untouched.
- Writes only the named files; reports land on stdout.

## Provenance

Written 25 Nov 2026 for ImplementYamlReviewFixes/CollapseCtorBoilerplate.
Bugs fixed during authoring: PS 5.1 has no `[System.IO.Path]::GetRelativePath`
(replaced by a manual segment-diff helper); a newline interpolated into a
regex pattern as a literal character made the optional-newline match
degenerate (use `\r?\n` escapes in patterns, keep `$nl` for insertions);
the Enter lambda's closing `};` must be in the boilerplate pattern.
