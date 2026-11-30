---
Type: WikiPage
PageType: invariant
Title: "build-commands"
Status: current
LastVerified: 2026-11-30
Claims: 4
Summary: "One QOR lib is the unit of verification and only the touched lib rebuilds - the rule text now names cmakebuild and --parallel 8, matching how the tree runs; the earlier build/-j4 drift was corrected 30 Nov 2026 (D78)."
Anchors:
  - { kind: in-tree, path: docs/agent/verification.md, symbol: incremental, verified: 2026-11-18 }
Judges:
  - cmake --build cmakebuild --target qor_signals --parallel 8
---

# build-commands

The assertion, from `docs/agent/verification.md` section "Build commands (incremental)": the unit of
verification is **one QOR lib** (one `set(target qor_X)`), the rebuild is **incremental and only the
touched lib**, and one entry per verification run is recorded newest-first. If it fails, a verification
run silently covers less (or more) than the increment it names, and the Results log entries stop
corresponding to any reproducible build.

- The rule text names `cmake -S . -B cmakebuild` and `--build cmakebuild --target qor_<NAME>`,
  matching the configured directory the tree actually builds and the directory every module page
  judges with (`cmake --build cmakebuild --target qor_<NAME> --parallel 8`). The earlier text named
  `build`, a directory the wiki's pages never judged; the drift was closed 30 Nov 2026 by D78, which
  fixes `cmakebuild` as the only CMake build tree and reserves `build/` for generated IDE project
  files. Historical Results entries that quote `build` stay as written - they record what was run.
- The judge run 18 Nov 2026: `cmake --build cmakebuild --target qor_signals --parallel 8` exit 0,
  `qor_signals.dll` relinked - the incremental rule holds today against a core lib with five
  framework dependencies rebuilt ahead of it.
- What is not falsified here: "only the touched lib" is a habit, not a mechanism - the target
  dependency graph pulls what it pulls; nothing in `tools/wiki-*` checks that a run stayed narrow.

Nothing about the per-run entries is a rule the wiki re-states: the Results log is evidence, not the
rule (the judge vocabulary is sections L1-15 only).

## See also

[[lint]] [[test]] [[green-is-ok-and-exit-zero]] - the other three rules of the same file.
Folder rule: `docs/wiki/invariants/purpose.md`.
