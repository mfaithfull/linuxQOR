# engine/script_shaper contract

The script/shaper classification helpers, extracted verbatim from
qor_textshaping.h (plan Step C). They decide how the engine treats scripts it
cannot identify, right-to-left shapers, and whether a script needs a complex
shaper. Only `kbts_ScriptIsComplex` carries a public declaration; the rest are
file-internal helpers, not part of the exported interface (plan Step F).

- `kbts__ScriptIsWeak`: the script is KBTS_SCRIPT_DONT_KNOW, KBTS_SCRIPT_DEFAULT
  or KBTS_SCRIPT_DEFAULT2 — weak enough that shaping cannot rely on it alone.
- `kbts__ShaperRtl`: the shaper is KBTS_SHAPER_ARABIC or KBTS_SHAPER_HEBREW.
- `kbts__ShaperIsComplex`: the shaper is not KBTS_SHAPER_DEFAULT (appended in a
  later Step C cut; the `// @Incomplete?` marker is kept verbatim).
- `kbts_ScriptIsComplex`: public — clamp an out-of-range script to
  KBTS_SCRIPT_DONT_KNOW, then report whether that script's shaper is complex.
- `kbts_ScriptDirection`: public — map KBTS_SCRIPT_ARABIC or KBTS_SCRIPT_HEBREW to
  KBTS_DIRECTION_RTL and every other script to KBTS_DIRECTION_LTR (appended in a
  later Step C cut).

The block depends only on the kbts_script, kbts_shaper and kbts_direction enums,
the `kbts__script_properties` type and the `kbts__ScriptProperties` table
(engine/pipeline.h), and the `KBTS_SCRIPT_COUNT` / `KBTS_SCRIPT_DONT_KNOW` /
`KBTS_SHAPER_DEFAULT` / `KBTS_SCRIPT_ARABIC` / `KBTS_SCRIPT_HEBREW` enums and the
`KBTS_DIRECTION_RTL` / `KBTS_DIRECTION_LTR` values from the public declarations;
it is included at its extraction point in qor_textshaping.h and must keep
compiling. kbts__ShaperRtl is consumed by the shaping code later in the header;
kbts__ScriptIsWeak has no caller and is kept verbatim (plan D7);
kbts__ShaperIsComplex is consumed only by kbts_ScriptIsComplex; kbts_ScriptDirection
is consumed by the shaping code later in the header.