# qor_textshaping golden corpus

Committed baseline glyph output for the qor_textshaping port. Each file is produced by the
reference tool (`qor_textshaping_golden`, which drives the unmodified `kb_text_shape`
reference) over one corpus case, and is checked against by the drift driver
(`qor_textshaping_golden_ported`, which drives the ported `qor::textshaping` copy) at every
Step D transformation stage (plan D7 / Step D; turned into a QORTest case in Step G).

## Corpus

Five Latin sample fonts under `test/data/`, each shaped over four representative text runs.
Every (font, run) pair is one golden file, named `<font>__<run>.txt`.

Fonts:

- `sample-font-roboto-regular.ttf`
- `sample-font-roboto-mono-regular.ttf`
- `sample-font-open-sans-regular.ttf`
- `sample-font-lora-regular.ttf`
- `sample-font-inter-regular.ttf`

Text runs:

- `roboto` — `Roboto`: baseline single-word shaping.
- `ligatures` — `fi flffffi Office`: exercises GSUB ligature substitution (f_i, f_l, f_f_i).
- `kerning` — `AVATAR To Wave`: exercises GPOS kerning / pair adjustments.
- `sentence` — `The quick brown fox jumps over the lazy dog. 0123456789`: mixed case,
  spaces, punctuation and digits across a full sentence.

Latin-only for now; script fixtures are added when the D3 fonts land.

## Format

Each golden file is the reference tool's stdout for one case: a `run ...` line per shaping
run (script and direction), then one indented `glyph ...` line per glyph (id, codepoint,
advance x/y, offset x/y). Files are UTF-8 without BOM with LF line endings.

## Regenerating

From the workspace root, with the Debug build present, a single case is:

    cmakebuild\src\qor\essentials\text\shaping\Debug\qor_textshaping_golden.exe `
      test\data\sample-font-roboto-regular.ttf "Roboto"

The full sweep regenerates every case and confirms the drift driver reproduces it:

    $ref    = "cmakebuild\src\qor\essentials\text\shaping\Debug\qor_textshaping_golden.exe"
    $ported = "cmakebuild\src\qor\essentials\text\shaping\Debug\qor_textshaping_golden_ported.exe"
    $fonts = "roboto-regular","roboto-mono-regular","open-sans-regular","lora-regular","inter-regular"
    $runs  = @{ roboto="Roboto"; ligatures="fi flffffi Office"; kerning="AVATAR To Wave";
                sentence="The quick brown fox jumps over the lazy dog. 0123456789" }
    $enc = New-Object System.Text.UTF8Encoding($false)
    foreach ($f in $fonts) {
      foreach ($r in $runs.GetEnumerator()) {
        $out = & $ref ("test\data\sample-font-" + $f + ".ttf") $r.Value
        [System.IO.File]::WriteAllText(("test\data\goldens\" + $f + "__" + $r.Key + ".txt"),
          ($out -join "`n") + "`n", $enc)
        $p = & $ported ("test\data\sample-font-" + $f + ".ttf") $r.Value
        if (($p -join "`n") + "`n" -ne ($out -join "`n") + "`n") { "DRIFT: " + $f + "__" + $r.Key }
      }
    }

## Drift criterion

The port is green at a given stage only when `qor_textshaping_golden_ported` reproduces
every golden file exactly. A mismatch means the transformed copy has drifted from the
reference and must be fixed before the next header is converted.