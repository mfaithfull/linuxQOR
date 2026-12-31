---
Type: Tool
Scripts:
  - File: tools/port-census/port-census.ps1
    Usage: "-Root <dir> (required) -Files <relative paths> (required) -Markers <'Name|regex'> entries (optional)"
    Output: "stdout: 'files: claimed = N of M' plus missing list, then one line per marker"
---

# port-census

## What it does

Verifies a declared file list (e.g. a CMake source variable) against the files on
disk under a root, and counts adaptation markers - regex patterns - across exactly
those files. Used to verify port inventories before and after conformance passes:
the same census re-run over the copied tree shows which markers remain.

## Contract

`-Root` and `-Files` are required; there are no defaults. `-Markers` entries are
`Name|regex`, split on the first `|`. Reads files read-only; writes nothing.

## Provenance

Written for the qurses port (docs/future/Qurses), whose leaves each need a census
over a claimed source list. An earlier inline extraction drifted - it counted
lines instead of matches and ran past the `set(QURSES_SOURCES)` closing paren into
the backend lists - so the script takes the verified file list as a required
argument rather than re-deriving it; marker counting is per-match, not per-line.