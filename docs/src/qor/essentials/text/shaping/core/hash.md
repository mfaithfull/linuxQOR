# core/hash contract

The module's byte-hash and compare helpers, extracted verbatim from
qor_textshaping.h (plan Step C) and decomposed into a declarations-only header
plus its TU (plan Step D). Murmur fingerprints the shape-config identity and
config-cache entries; the FNV byte hash and the byte compare support config
compression and cache lookup. Every symbol is file-internal, not part of the
exported interface (plan Step F).

- `kbts__murmur_state`: the murmur hasher's running state — the 32-bit
  accumulator and the count of bytes absorbed.
- `kbts__MurmurBegin`: seeds the state with the given 32-bit seed and zeroes the
  byte count.
- `kbts__MurmurAbsorb`: folds one 32-bit word into the hash (murmur3-style mix:
  multiply by 0xCC9E2D51, rotate-xor, multiply by 0x1B873593, then the h-mix with
  5 and 0xE6546B64), counting four bytes.
- `kbts__MurmurFinalize`: produces the final 32-bit digest from the state and
  byte count (fmix: xor-shifts and the 0x85EBCA6B / 0xC2B2AE35 multiplies).
- `kbts__HashBytes`: FNV-1a 32-bit hash over a byte buffer (seed 0x811C9DC5,
  prime 0x01000193, with a final xor-fold); used for the block index in config
  compression.
- `kbts__BytesEqual`: compares two byte buffers over a length, returning 1 when
  every byte matches and 0 otherwise; used for config/cache comparison.

The header (hash.h) is declarations-only: it keeps the `kbts__murmur_state` typedef
(the murmur state the shapers carry by value) and declares the five helpers plainly;
the definitions live in hash.cpp with the `static` markers dropped per the Step D
de-staticising convention. The block carries no static data tables and no allocation
sites (pure integer and byte arithmetic).

The TU takes only the prerequisites its declarations and body reach, in aggregate
order: definitions.h (the `kbts_u32`/`kbts_u8`/`kbts_b32`/`kbts_un` type macros) and
core/macros.h (the `KBTS__FOR` loop macro), plus hash.h itself. api.h,
engine/pipeline.h, core/types.h, ucd/tables.h, segment/classification.h and every
font/ and engine/ header are not needed (the bodies reference no pipeline, config,
font, UCD or classification symbols — the script_shaper.cpp precedent). It is included
at its extraction point in qor_textshaping.h and must keep compiling.