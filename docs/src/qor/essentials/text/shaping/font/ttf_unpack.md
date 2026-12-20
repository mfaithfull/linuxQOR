# font/ttf_unpack contract

The TTF unpack subsystem, extracted verbatim from qor_textshaping.h (plan Step C).
It converts the raw on-disk records in font/ttf_tables.h into endianness-normalised
"unpacked" forms the shaper works with. Every symbol is file-internal, not part of
the exported interface (plan Step F).

- Pointer typedefs pairing a tag with a resolved table pointer:
  `kbts__script_pointer`, `kbts__langsys_pointer`, `kbts__feature_pointer`,
  `kbts__feature_variation_pointer`, `kbts__feature_substitution_pointer`,
  `kbts__cmap_subtable_pointer`.
- Unpacked record types: `kbts__unpacked_chained_sequence_rule`,
  `kbts__unpacked_chained_sequence_context_3`,
  `kbts__unpacked_reverse_chain_substitution`, `kbts__unpacked_value_record`,
  `kbts__resolved_value_record`, and `kbts__unpacked_lookup`.
- Conversion helpers: `kbts__UnpackValueRecord`, `kbts__FloatToFixed2_14`,
  `kbts__Fixed2_14ToFloat`, `kbts__ItemVariationStoreDelta`, `kbts__ResolveDevice`,
  `kbts__ResolveValueRecord`, `kbts__UnpackReverseChainSubstitution`,
  `kbts__UnpackChainedSequenceRule`, `kbts__UnpackChainedSequenceContext3` and
  `kbts__UnpackLookup` (which reads a lookup's coverage, mark filtering set and
  unpacked subtables from a `kbts__gdef`). Declared here, defined in
  font/ttf_unpack.cpp.

Per plan Step D the header is declarations-only: the ten conversion helpers left
the header as external-linkage definitions in font/ttf_unpack.cpp (the `static`
dropped). The block depends only on the table structs from font/ttf_tables.h, the
`kbts__ByteSwap16`/`kbts__Round32`/`KBTS__POINTER_OFFSET`/`KBTS__POINTER_AFTER`
helpers from core/macros.h, the unaligned-read macros and `kbts_shape_scratchpad`
from core/types.h; it is included at its extraction point in qor_textshaping.h
and must keep compiling.