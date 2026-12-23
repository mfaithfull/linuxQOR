# euckr.h contract

Generated EUC-KR mapping table for EUCKRCodePage, keyed by KS X 1001
coordinate. Never hand-edited; regenerate with tools/codepage-tables from
`KSX1001.TXT` (Unicode public MAPPINGS source).

EUC-KR code = KS X 1001 coordinate + 0x8080. The coordinate table spans
`euckrKsCoordinateMin` (0x2121) to `euckrKsCoordinateMax` (inclusive),
`euckrKsCoordinateCount` entries; KS high bytes run 0x21–0x7D with gaps at
0x2D/0x2E/0x2F/0x49, low bytes 0x21–0x7E contiguous. The mapping is
injective — every Unicode value appears at most once — and the zero entry
marks an unmapped coordinate (no KS position maps U+0000, so 0 is an
unambiguous marker). Decode resyncs on unmapped or ill-formed sequences
rather than guessing a first match.

Included by exactly one translation unit — euckr.cpp.