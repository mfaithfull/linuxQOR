---
Type: WikiPage
PageType: invariant
Title: "test"
Status: current
LastVerified: 2026-11-27
Claims: 4
Summary: "Tests run as standalone binaries, not ctest - the green ladder now covers 20 configured QORTest binaries, not the three of mid-November, but most libs still have no falsifiable behavior claim, and nothing enforces the no-ctest half."
Anchors:
  - { kind: in-tree, path: docs/agent/verification.md, symbol: Test, verified: 2026-11-18 }
Judges:
  - & build\test\uri\Debug\QORTestURI.exe
---

# test

The assertion, from `docs/agent/verification.md` section "Test": verification binaries are run
**directly** - `& build\test\<path>\<exe>` - and the file states it outright: "The QOR does not use
ctest." If the rule fails, a "tested" claim in the wiki names a suite the repo's own ladder never
runs, and ctest-shaped expectations (`ctest --test-dir`, labels, fixtures) get imported into a tree
that has none of that machinery.

- The judge run 27 Nov 2026: `& build\test\uri\Debug\QORTestURI.exe` printed `[TOTAL](26/26)`,
  `[OK](26/26)`, exit 0 - the binary is run as a process, and the verdict is read from its stdout and
  its exit code, exactly as the section prescribes.
- The 18 Nov count is gone: `build/test` now holds **20** `QORTest*.exe` (measured 27 Nov 2026), and
  the section's own example `build\test\framework\data\mime\Debug\QORTestMIME.exe` - absent on
  18 Nov - is among them. The green ladder covers twenty binaries: uri, json, json generator,
  yaml, yaml generator, five http tests, mime, pipeline, tef, dio, filesystem, frozen, argparse,
  signaltree, workitem and the bare `QORTest`.
- Its present cost: most libs still have no configured test exe - the twenty binaries above cover a
  fraction of the libs under `src/` - so a lib outside that set has, under this rule, no falsifiable
  behavior claim at all. `wiki-lint freshness` dates this page from the exe's write time, which is
  also the only instrument-side fact about the test tree's freshness.
- Nothing enforces the "no ctest" half: no instrument counts a `ctest` invocation, and measured
  27 Nov 2026 no `enable_testing`, `add_test` or `CTest` include appears anywhere in the CMake tree.

## See also

[[build-commands]] [[lint]] [[green-is-ok-and-exit-zero]] - the exe's exit code and `[OK]` pair is
the next rule. The three test pages that judge against these binaries sit in `modules/`.
