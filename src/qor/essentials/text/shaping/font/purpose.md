qor_textshaping font subsystem.

The font-file layer extracted from qor_textshaping.h. It starts with the OpenType
/TTF table structure definitions (ttf_tables.h): the raw on-disk table records
(sfnt header, table directory, cmap and its subtables, GSUB/GPOS and their
lookup/substitution records, GDEF mark/attach tables, head/hea/hhea/os2/name, the
variation tables fvar/avar/HVAR/VVAR/MVAR and the item variation store), plus the
glyph-class and lookup-flag constants. Then the unpack layer (ttf_unpack.h) turns
those raw records into endianness-normalised forms the shaper works with, the
access layer (ttf_access.h) resolves them into typed pointers and mark/anchor
positions, and the byteswap layer (ttf_byteswap.h, ttf_byteswap_tables.h,
ttf_classdef.h and ttf_byteswap_subtables.h) normalises table endianness in place
under bounds checking, covering the class-definition, sequence-context and GSUB/GPOS
lookup subtables. The blob layer (blob.h) reaches into the loaded font image to
resolve its tables and glyph classes, and the codepoint-to-glyph mapping
(glyph_lookup.h) resolves codepoints through the cmap table and builds glyph
records. Font loading and coverage testing follow here. Internal to the module,
not part of the exported interface.