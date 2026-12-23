# EUCKRCodePage contract

EUC-KR (KS X 1001) over `char8_t`, class D (self-synchronising multi-byte):
1-byte ASCII (0x00–0x7F) plus 2-byte sequences (lead 0x81–0xFE, trail per
the KS X 1001 table). `Decode` consumes the whole sequence from `available`
via range checks — stateless, no cross-call state; that is what makes class D
fit the unchanged `CodePage` interface.

The mapping table is generated (tools/codepage-tables; the generated header
carries the Unicode public MAPPINGS source and its recorded licence check).
EUC-KR code = KS X 1001 coordinate + 0x8080. The mapping is injective, so no
first-match asymmetry arises; unmapped KS positions inside the coordinate
range decode to the sentinel and resynchronise at the trail byte.

`Encode` returns false for a code point the page does not map (CP-5); ASCII
code points encode as one byte, and a mapped code point needs two units of
space. `Decode` returns the sentinel 0xFFFD for truncated input (a lead byte
with nothing after it), invalid leads, and unmapped or ill-formed sequences,
consuming one unit to resynchronise; with no input available it returns
0xFFFD and leaves `available` unchanged.