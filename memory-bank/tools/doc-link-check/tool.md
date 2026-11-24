---
Type: Tool
Scripts:
  - File: tools/doc-link-check/doc-link-check.ps1
    Usage: "-TreeRoot <dir> (required) -Report <file> (required) (-Staged | -Paths \"src/a.h,src/b.cpp\") [-Fix] [-Help]. -Staged is the gate mode: the staged src/ sources read from the index. -Paths checks named worktree files. -Fix inserts the derived // doc: line into MISSING files (worktree only - the index is never rewritten). -Help prints the contract and touches no file."
    Output: "the -Report file and the same lines on stdout: per file OK / MISSING / MISMATCH / DUPLICATE (expected = docs/src/<path>/<name>.md), then VERDICT fail=N; exit 1 when fail>0, which is what blocks the commit."
  - File: .git/hooks/pre-commit
    Usage: "untracked git hook (sh): resolves the repo root and runs the tool in -Staged mode, report to tmp/doc-link-check-pre-commit.txt. Not versioned by git - recreate it with the script text in this doc's Provenance if the clone is fresh."
    Output: "the tool's verdict lines on the terminal (the commit author sees them) and in the report; exit code is the tool's, so the commit fails when fail>0. Missing pwsh prints the skip line and exits 0 - absent tooling never blocks a commit."
---

# doc-link-check

## What it does

The gate half of the doc-link convention (`memory-bank/codingConventions.md` ## Comments): a
`src/` TU touched by a change must carry `// doc: docs/src/<path>/<name>.md` after its license
header, the path derived mechanically from the source path. Since the links are added as files
are edited, forgetting one is the failure mode; this catches it at commit time. The pre-commit
hook runs `-Staged` mode: every staged file under `src/` with a source extension
(`.c .cpp .h .hh .hpp .inl`) is read **from the index** (`git show :<path>` - what the commit
would land, not the worktree) and its doc line checked.

Statuses: `MISSING` (no link), `MISMATCH` (link present but not the derived path), `DUPLICATE`
(more than one link). Any of them counts into `fail` and blocks the commit. Other staged paths
(docs, CMakeLists, md) are counted as `other_staged` and not checked - the convention only
binds `src/` sources. `git commit --no-verify` remains the escape hatch.

`-Fix` inserts `// doc: <expected>` into the **worktree** copy of MISSING files, after the
leading comment block (license header) and before the blank line preceding the include guard,
preserving line endings and any BOM. The index is never rewritten: the verdict after a fix
still lists the MISSING files and prints `restage = N` with the `git add` instruction, so the
author re-stages deliberately rather than the hook sneaking worktree hunks into the commit.
MISMATCH and DUPLICATE are never auto-fixed - a wrong or doubled link is a human call.

## Contract

```
mode = staged  fix = 0  staged = 3  src_sources = 3  other_staged = 0
MISMATCH src/qor/flyers/error/_dlc_probe2.h  found = docs/src/qor/flyers/error/wrong/path.md  expected = docs/src/qor/flyers/error/_dlc_probe2.md
MISSING src/qor/flyers/error/_dlc_probe3.h  expected = docs/src/qor/flyers/error/_dlc_probe3.md
VERDICT fail=2
```

With `-Staged -Fix`, MISSING files are fixed in the worktree and the run adds:

```
fixed = 1  (worktree only)
FIXCMD pwsh -NoProfile -File tools/doc-link-check/doc-link-check.ps1 -TreeRoot "<root>" -Report "<report>" -Staged -Fix
restage = 1  - run: git add <files above>, then commit again
```

A doc-only or docs-heavy commit prints `src_sources = 0` and passes. Missing args: `USAGE`,
`MISSING args=<name>`, `VERDICT fail=1`, exit 1, nothing touched. Git index unreadable:
`GIT git-diff-failed` plus the reason, `VERDICT fail=1` - a gate that cannot read the index
fails closed.

## Provenance

Written 24 Nov 2026: the convention landed in commit 79cbeb2b (AGENTS.md + codingConventions
## Comments) with no enforcement; this is the pre-commit counterpart of the post-commit
`wiki-enqueue` hook, deliberately not fail-silent: a queue producer must never break a commit,
a gate must break the commit. Red cases proven on the real tree (24 Nov 2026): staged probes →
hook exit 1 with MISMATCH+MISSING listed and the commit refused (HEAD unmoved); `-Staged -Fix`
→ `fixed = 1  restage = 1`, index untouched; fix output verified byte-for-byte (link after the
SPDX line, guard block unchanged); rerun after fixing → `VERDICT fail=0`. Hook file is
untracked by git; recreate `.git/hooks/pre-commit` with:

```sh
#!/bin/sh
# pre-commit - doc-link gate (memory-bank/codingConventions.md ## Comments).
# Every src/ source file a commit lands must carry its '// doc: docs/src/<path>/<name>.md'
# line after the license header. The verdict is the tool's: MISSING / MISMATCH / DUPLICATE
# block the commit (fail = their count); OK passes. Unlike post-commit this hook MAY fail -
# that is the whole point - but pwsh being absent is not a reason to block, so that skips.
# Escape hatch: git commit --no-verify. Contract: memory-bank/tools/doc-link-check/tool.md
root=$(git rev-parse --show-toplevel)
mkdir -p "$root/tmp"
if command -v pwsh >/dev/null 2>&1; then
  pwsh -NoProfile -ExecutionPolicy Bypass -File "$root/tools/doc-link-check/doc-link-check.ps1" \
    -TreeRoot "$root" -Staged -Report "$root/tmp/doc-link-check-pre-commit.txt"
  exit $?
fi
echo "doc-link-check skipped: pwsh (PowerShell 7) not on PATH" | tee -a "$root/tmp/doc-link-check-pre-commit.txt"
exit 0
```
