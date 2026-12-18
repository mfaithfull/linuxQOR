# engine/cluster contract

The cluster shaping driver, extracted verbatim from qor_textshaping.h (plan
Step C). It owns the begin/end-of-cluster logic that the shaping engine runs
around each grapheme cluster, plus the single-glyph substitution helper the
Indic shaper uses. Every symbol is file-internal, not part of the exported
interface (plan Step F).

- `kbts__Substitute1`: applies one GSUB feature to a single glyph by pushing a
  one-glyph list, iterating the feature's lookups, initialising a GSUB frame,
  and driving `kbts__DoSubstitution` until the frame stack drains; returns the
  substituted glyph. Used by the Indic shaper's virama handling.
- `kbts__attach_state`: the syllable-tracking state the cluster shaper carries
  — current and last-non-pre-base-matra syllabic positions, last Indic
  syllabic class, and the start/one-past-last/at glyph cursors.
- `kbts__BeginCluster`: begins a shaping cluster, dispatching on
  `Config->Shaper`. The Indic path runs the syllabic-state machine over the
  cluster's glyphs (using the Indic syllabic classes and states, the per-script
  Indic properties — virama codepoint, reph position/encoding, matra positions —
  and the reph/syllabic position enums), scanning for the cluster's base,
  handling reph and virama, and tracking syllable boundaries; the Use, Khmer and
  Myanmar paths apply their script-specific cluster rules. Returns the glyph
  where the cluster ends.
- `kbts__EndCluster`: finalises the cluster, again dispatching on the shaper —
  the Indic path resolves matra/matra-group attachment and syllable-end state
  via the attach state, and the Use and Myanmar paths apply their script-specific
  finalisation.

The block depends on content above the extraction point: the glyph storage and
list operations (`kbts__PushGlyphList`, `kbts__PopGlyphList`,
`kbts__GsubFrameInitialize`) from engine/glyph_list.h and
engine/glyph_storage.h, the lookup iteration (`kbts__IterateLookups`,
`kbts__NextLookup`) from engine/iteration.h, the substitution driver
(`kbts__DoSubstitution`) from engine/gsub_substitution.h, glyph validity
(`kbts__GlyphIsValid`) from engine/lookup_filter.h, the table accessors
(`kbts__GetLookupList`, `kbts__BlobTableDataType`) from font/ttf_access.h and
font/blob.h, the Indic syllabic classes and states from
segment/classification.h, the reph/syllabic position enums from
engine/pipeline.h, the Indic script properties and accessors from core/types.h,
and the macros from core/macros.h. It is included at its extraction point in
qor_textshaping.h and must keep compiling.