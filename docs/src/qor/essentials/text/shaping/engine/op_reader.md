# engine/op_reader contract

The op-list reader, extracted verbatim from qor_textshaping.h (plan Step C) and
decomposed into a declarations-only header plus its TU (plan Step D). It pulls
the next shaping operation off the scratchpad's op list and is the cursor the
cluster shaper and the main shaping loop advance through each config's op
sequence. Every symbol is file-internal, not part of the exported interface
(plan Step F).

- `kbts__ReadOp`: reads the next op from `Scratchpad->Config->OpList` into
  `Scratchpad->OpKind`, advancing `Scratchpad->Ip`, and returns whether the op
  is not the `End` sentinel. It folds the
  `KBTS__OP_KIND_GSUB_FEATURES_WITH_USER` stage op into
  `KBTS__OP_KIND_GSUB_FEATURES` and counts feature-stage reads
  (`Scratchpad->FeatureStagesRead`), so callers see one canonical GSUB-features
  kind. Returns false when the op list is exhausted or the config is absent.

The header (op_reader.h) is declarations-only: it declares `kbts__ReadOp` plainly
and keeps nothing else (no typedefs, no macros, no data); the definition lives in
op_reader.cpp with the `static` marker dropped per the Step D de-staticising
convention. The block carries no data tables and no allocation sites (the body is
pure cursor arithmetic over the config's op list).

The TU takes only the prerequisites its declarations and body reach, in aggregate
order: definitions.h (`kbts_b32`, the glyph/font/allocator/arena types core/types.h
references), core/macros.h (`KBTS_INSTRUMENT_FUNCTION_BEGIN`/`_END`,
`KBTS__BUCKETED_GLYPHS_PER_BLOCK`), engine/pipeline.h (the op kinds, op lists and
feature-stage layout, the reph/syllabic position enums and the feature-set types
core/types.h references) and core/types.h (the shape scratchpad and shape config
types), plus op_reader.h itself. api.h, ucd/tables.h, segment/classification.h and
every font/ and engine/ header after pipeline.h are not needed (the body references
no public-API, UCD, classification, font, glyph-storage, bucketed, sequence or GPOS
symbols — the script_shaper.cpp precedent). It is included at its extraction point
in qor_textshaping.h and must keep compiling.