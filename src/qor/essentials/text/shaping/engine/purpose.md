qor_textshaping shaping-engine subsystem.

The lookup-application layer extracted from qor_textshaping.h: the glyph and
lookup filtering rules (skip flags following HarfBuzz's ZWNJ/ZWJ behaviour, the
lookup filter and glyph validity checks) and the lookup matrix indexing that
records which glyphs fall in which lookups and subtables. These decide which
lookups apply to which glyphs while shaping. The feature/lookup iteration
(iteration.h) walks the shaping tables' feature and lookup structure, and the
script/shaper classification helpers (script_shaper.h) decide weak-script
inference and right-to-left shaping, the glyph linked-list operations
(glyph_list.h) sort and splice the engine's glyph lists, and the storage and
state declarations (glyph_storage.h) hold the op lists, GSUB frame, bump
allocator and lookup counts the scratchpad and bucketing build on. The shape
scratchpad (shape_scratchpad.h) is sized, placed and created per shape, and
the bucketed-glyph subsystem (bucketed_glyphs.h) files glyphs into
per-lookup buckets, sorts them and re-buckets after substitution, and the
glyph storage-management operations (glyph_storage_ops.h) insert, free and
copy glyphs within the storage, the sequence-lookup matching
(sequence_lookup.h) matches input sequences against the GSUB/GPOS
sequence-context rules, the GPOS adjustment application (gpos_adjust.h)
applies one positioning lookup — single/pair adjustments, cursive and mark
attachments, and nested sequence lookups — to the current glyph and its
neighbours, and the GSUB substitution application (gsub_substitution.h)
applies one substitution lookup — single/multiple/alternate/ligature/
reverse-chain and sequence substitutions — mutating glyphs and advancing the
GSUB frame stack. The shaping operations driver (shaping_ops.h) dispatches on
the current operation kind and applies dotted-circle pre-normalisation, full
NFD decomposition and selective recomposition, and Hangul syllable composition.
The main shaping entry points and the remaining subtable byteswappers follow
here. Internal to the module, not part of the exported interface.