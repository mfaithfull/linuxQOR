# hproroman8.h contract

Generated hp-roman8 byte-to-code-point table for HPRoman8CodePage. Never
hand-edited; regenerate with
`tools/codepage-tables/gen_codepage_tables.py --family hproroman8` from
`glibc-HP_ROMAN8-2.1.2.xml` (icu-data UTR #22 characterMapping,
charset/data/xml — the glibc-derived source; the hpux-roma8 alternative is
recorded, not used).

The table covers the 256-byte range; zero marks an unmapped byte. Byte 0x00
is left unmapped even though the source defines it as U+0000, because
U+0000 collides with the zero unmapped marker — NUL stays unmapped. Byte
0xFF carries no source entry and stays unmapped. 254 of the 256 bytes are
mapped and injective (distinct code points, no duplicates), so no
first-match asymmetry arises and the round-trip is byte-exact. Only the
one-to-one `<a u="XXXX" b="XX"/>` assignments are used; the source carries
255 one-to-one assignments and no fallback or substitution elements. The
source declares a single validity state starting at 0x00 and ending at 0xFF
(single-byte). The euro sign U+20AC is NOT present — the source does not
define it (byte 0x80 maps to U+0080). The glibc derivation, the hpux-roma8
alternative and the repository Unicode-3.0 licence check are recorded in the
generated provenance header (icu-data-licence-gate.md).

Included by exactly one translation unit — hproroman8.cpp.