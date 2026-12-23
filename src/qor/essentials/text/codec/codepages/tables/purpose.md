Generated code page mapping tables for qor_codec.

Each header here is emitted by tools/codepage-tables/gen_codepage_tables.py
and is included by exactly one translation unit — the codec that consumes it —
so the table data links into that module instead of being inlined everywhere.
Headers are never hand-edited: regenerate them from the recorded family and
source arguments.

Provenance is the contract: every table carries its source (name, URL,
retrieval date) and its recorded licence check (CP-6 hard gate) in a header
comment. No table is committed without a licence check. The zero entry of the
EUC-KR coordinate table marks an unmapped KS position; the generator refuses
any source that maps U+0000 so the marker stays unambiguous.

The WHATWG single-byte spike and the later CJK/IBM families extend the same
generator; this folder is the seam they all emit through.