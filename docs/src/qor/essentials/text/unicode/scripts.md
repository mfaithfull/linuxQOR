# scripts.h contract

`script` is an enum class over `uint32_t` whose values are ISO 15919
four-character script tags packed by `make_tag`.

## Contract

- A script value is its tag. `INVALID` is the all-zero tag
  (`tag_none`), the empty-script value of the vocabulary.
- `_MAX_VALUE` (the signed-maximum tag) and the `tag_max` helper are
  sentinels carried over from the HarfBuzz script vocabulary; nothing
  in the tree currently references them.
- The generated script table (`ucd_sc_map` in `ucdtables_gen.hh`) maps the
  `ucd_sc` accessor's index onto these enumerators. Every index the
  accessor can produce must name a script in this enum, so adding or
  removing scripts requires regenerating the enum and the table
  together. Codepoints outside the table's coverage map to `UNKNOWN`
  through the accessor's sentinel index, not to `INVALID`.
- The set of scripts matches the Unicode version the tables were
  generated for; a newer Unicode version requires regenerating both.
  As of UCD 18.0.0 the enum carries Jurchen, Proto_Cuneiform and Seal;
  the former `MATH` (Zmth) entry has been removed — Zmth is not a
  Unicode 18 script and no codepoint maps to it. The enum now matches
  the 178 primary Unicode 18 scripts. `Hrkt` (Katakana_Or_Hiragana) is
  deliberately absent: it is Script_Extensions-only with no primary
  codepoints in Scripts.txt.
- `untag` splits a tag back into its four characters; it is part of
  the tag vocabulary and is currently unused by the tree.

Note: a second, ordinal script vocabulary now coexists in this module — the ported
`TS_script` / `TS_script_tag` (with `TS_script_enum` / `TS_script_tag_enum`, the
`QOR_PP_TS_FOURCC` macro and the `TS_ScriptTagToScript` lookup) in `scripts_ts.h`. It is
the KBTS shaping vocabulary re-homed unmodified from `qor_textshaping`; consolidating it
with the UCD-faithful `script` above is a deferred value-space change (opportunities doc
§8), so the two enums live side by side and `TS_ScriptTagToScript` stays a real lookup.