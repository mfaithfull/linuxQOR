---
Type: Tool
Scripts:
  - File: tools/goldensweep/goldensweep.ps1
    Usage: "-Manifest <corpus.tsv> -RefExe <qor_textshaping_golden.exe> -PortedExe <qor_textshaping_golden_ported.exe> -FontDir <dir> -GoldensDir <dir> [-TmpDir <scratch dir>] [-Regen] — the first five are required, no defaults; -TmpDir defaults to tmp/ (task-neutral scratch); -Regen rewrites the goldens from the reference tool, absent it only checks the ported driver"
    Output: "stdout: per-case DRIFT / ERROR / MISSING GOLDEN lines, then cases=/written=/checked=/drift=/errors= and VERDICT fail=0|1; exit 0 clean, 1 on any drift, error or usage fault. -Regen writes <GoldensDir>/<font-stem>__<run-key>.txt per case (UTF-8 no BOM, LF), from the reference tool's stdout"
---

# goldensweep

## What it does

Drives the qor_textshaping golden oracle over a whole corpus manifest: for each
case it writes the case text to a UTF-8 (no BOM) file, runs the reference golden
tool and the ported drift driver over it, and either rewrites the committed
goldens from the reference output (`-Regen`) or compares the ported driver's
output against the committed goldens (default check mode). Text runs are passed
to the tools as file paths, not argv literals, so script runs (Arabic, Indic,
Thai, ...) survive the Windows ANSI argv boundary; the tools' stdout is pure
ASCII (codepoints printed as decimals), so captured output is encoding-safe.

## Contract

Required arguments (none may default, per TOOL-FORMAT):

- `-Manifest` — corpus manifest (`test/data/goldens/corpus.tsv`): tab-separated
  `<font-stem> <run-key> <text>` per line; `#` comment lines and blank lines
  skipped; text is the remainder of the line (no tabs inside).
- `-RefExe` / `-PortedExe` — the two golden executables
  (`qor_textshaping_golden` / `qor_textshaping_golden_ported`).
- `-FontDir` — directory holding `sample-font-<stem>.ttf`, resolved per case.
- `-GoldensDir` — directory holding the committed `<stem>__<run-key>.txt`
  goldens; also the write target under `-Regen`.

Task-neutral default: `-TmpDir` (scratch text file), default `tmp/`.

Resolved paths the run writes: under `-Regen`, one golden per case in
`-GoldensDir`; plus `<TmpDir>/goldensweep-text.txt` (scratch) in both modes.
Nothing else is written; the report goes to stdout.

Exit codes: `0` clean (`VERDICT fail=0`); `1` on usage faults, a missing font,
a missing golden, a tool failure (non-zero exit, e.g. font load failure), any
drift, or any error (`VERDICT fail=1`).

The goldens are never regenerated as a Step E outcome: a diff is a derivation
bug to fix, not a baseline to move (Shaping_StepE_design.md section 6 R3).

## Provenance

Promoted from the inline sweep snippet in `test/data/goldens/README.md`
(20 Dec 2026). Bugs it fixes relative to that snippet:

- The snippet passed text runs as argv literals, so non-ASCII script runs were
  mangled to `?` (codepoint 63) by Windows ANSI decoding and never exercised
  script breaking; the tool passes each case's text as a UTF-8 file, matching
  the golden tools' `ReadTextOrLiteral` contract.
- The snippet ignored tool exit codes, so a font-load failure looked like empty
  output; the tool checks `$LASTEXITCODE` per tool and reports it as ERROR.
- The snippet's font and run lists were hardcoded; the manifest drives them, so
  corpus growth is one line per case.