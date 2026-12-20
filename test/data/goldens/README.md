# qor_textshaping golden corpus

Committed baseline glyph output for the qor_textshaping port. Each file is produced by the
reference tool (`qor_textshaping_golden`, which drives the unmodified `kb_text_shape`
reference) over one corpus case, and is checked against by the drift driver
(`qor_textshaping_golden_ported`, which drives the ported `qor::textshaping` copy) at every
Step D transformation stage (plan D7 / Step D; turned into a QORTest case in Step G).

## Corpus

`corpus.tsv` enumerates every case: one line per case, tab-separated
`<font-stem><TAB><run-key><TAB><text>` (text is the remainder of the line); `#` comment
lines are skipped. The corpus currently carries 34 cases over 12 fonts.

Fonts (all under `test/data/`, resolved as `sample-font-<stem>.ttf`):

Latin (5):

- `sample-font-roboto-regular.ttf`
- `sample-font-roboto-mono-regular.ttf`
- `sample-font-open-sans-regular.ttf`
- `sample-font-lora-regular.ttf`
- `sample-font-inter-regular.ttf`

Script (7 — Noto, OFL-1.1, license at `test/data/noto-OFL-LICENSE.txt`):

- `sample-font-noto-arabic-regular.ttf`
- `sample-font-noto-devanagari-regular.ttf`
- `sample-font-noto-bengali-regular.ttf`
- `sample-font-noto-thai-regular.ttf`
- `sample-font-noto-myanmar-regular.ttf`
- `sample-font-noto-khmer-regular.ttf`
- `sample-font-noto-hebrew-regular.ttf`

Latin text runs (each of the five Latin fonts):

- `roboto` — `Roboto`: baseline single-word shaping.
- `ligatures` — `fi flffffi Office`: exercises GSUB ligature substitution (f_i, f_l, f_f_i).
- `kerning` — `AVATAR To Wave`: exercises GPOS kerning / pair adjustments.
- `sentence` — `The quick brown fox jumps over the lazy dog. 0123456789`: mixed case,
  spaces, punctuation and digits across a full sentence.

Script runs (run keys `arabic`, `devanagari`, `bengali`, `thai`, `myanmar`, `khmer`,
`hebrew`): one case per script font, shaping a full sentence in that script.

Mixed-script runs (on `roboto-regular`): `mix-arabic`, `mix-deva`, `mix-bengali`,
`mix-thai`, `mix-hebrew`, `mix-common`, `mix-multi` — Latin mixed with one or more
scripts, exercising script-boundary run splitting (e.g. `mix-arabic` shapes
Latin + Arabic + Latin as runs 72/1, 4/2, 4/1, 72/1).

## Format

Each golden file is the reference tool's stdout for one case: a `run ...` line per shaping
run (script and direction), then one indented `glyph ...` line per glyph (id, codepoint,
advance x/y, offset x/y). Files are UTF-8 without BOM with LF line endings.

Text runs are passed to the tools as paths to UTF-8 (no BOM) files, not argv literals:
non-ASCII text does not survive the Windows ANSI argv boundary (it arrives as `?`). The
tools' stdout is pure ASCII (codepoints printed as decimals), so captured output is
encoding-safe.

## Regenerating and checking

`tools/goldensweep` drives the whole manifest (doc: `memory-bank/tools/goldensweep/tool.md`).
From the workspace root, with the Debug build present:

Check mode — ported driver vs the committed goldens (writes nothing but its scratch file):

    powershell -NoProfile -ExecutionPolicy Bypass -File tools\goldensweep\goldensweep.ps1 `
      -Manifest test\data\goldens\corpus.tsv `
      -RefExe cmakebuild\src\qor\essentials\text\shaping\Debug\qor_textshaping_golden.exe `
      -PortedExe cmakebuild\src\qor\essentials\text\shaping\Debug\qor_textshaping_golden_ported.exe `
      -FontDir test\data -GoldensDir test\data\goldens

Regen mode — rewrites every golden from the reference tool and drift-checks the ported copy:

    powershell -NoProfile -ExecutionPolicy Bypass -File tools\goldensweep\goldensweep.ps1 `
      -Manifest test\data\goldens\corpus.tsv `
      -RefExe cmakebuild\src\qor\essentials\text\shaping\Debug\qor_textshaping_golden.exe `
      -PortedExe cmakebuild\src\qor\essentials\text\shaping\Debug\qor_textshaping_golden_ported.exe `
      -FontDir test\data -GoldensDir test\data\goldens -Regen

Regeneration on 20 Dec 2026 left the original 20 Latin goldens byte-identical and added
the 14 script/mixed goldens; both modes are green over all 34 cases.

## Drift criterion

The port is green at a given stage only when `qor_textshaping_golden_ported` reproduces
every golden file exactly. A mismatch means the transformed copy has drifted from the
reference and must be fixed before the next header is converted. Goldens are never
regenerated as a Step E outcome: a diff is a derivation bug to fix, not a baseline to
move (`src/qor/essentials/text/Shaping_StepE_design.md` section 6, R3).