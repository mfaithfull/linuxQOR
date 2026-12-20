# engine/cluster contract

The cluster shaping driver, extracted verbatim from qor_textshaping.h (plan
Step C) and decomposed into a declarations-only header plus its TU (plan Step
D). It owns the begin/end-of-cluster logic that the shaping engine runs around
each grapheme cluster, plus the single-glyph substitution helper the Indic
shaper uses. Every symbol is file-internal, not part of the exported interface
(plan Step F).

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

The header (cluster.h) is declarations-only: it declares the three helpers
plainly and keeps the `kbts__attach_state` typedef (the shapers carry it by
value, so the type must stay visible to consumers); the definitions live in
cluster.cpp with the `static` markers dropped per the Step D de-staticising
convention. The block carries no data tables — the syllabic transition tables
it reads live in segment/classification.h — and no direct allocation sites:
the `OutOfMemory` label is an error path, and the dotted-circle insertion goes
through `kbts__InsertGlyphBefore`, whose allocation is already marked in
engine/glyph_storage_ops.cpp.

The TU depends on the glyph, glyph-storage, glyph-parent and shaping-table
types from definitions.h and core/types.h, the macros from core/macros.h, the
feature-set/op-list and reph/syllabic position types from engine/pipeline.h,
the syllabic classes and states from segment/classification.h, the lookup-list/
lookup/coverage/device record types from font/ttf_tables.h, the unpacked record
types from font/ttf_unpack.h and the byteswap context from font/ttf_byteswap.h
(both pulled in transitively by the declarations of engine/lookup_filter.h and
font/ttf_byteswap_tables.h), the table accessors from font/ttf_access.h and
font/blob.h, the glyph-list operations from engine/glyph_list.h, the gsub frame
from engine/glyph_storage.h and the glyph-insertion helpers from
engine/glyph_storage_ops.h, the glyph filtering and skip flags from
engine/lookup_filter.h, the lookup iteration from engine/iteration.h, the
substitution helpers from engine/gsub_substitution.h, the shaper-support and
driver-support helpers from engine/shaper_support.h and engine/driver_support.h,
and the public API from api.h. It is included at its extraction point in
qor_textshaping.h and must keep compiling. These helpers are consumed by the
run driver later in the aggregate.