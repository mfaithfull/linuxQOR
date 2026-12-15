# UTF-8 lead byte table contract

`codepoint_decoded_length` is the constexpr table that answers, for every one
of the 256 possible lead bytes, how long a UTF-8 sequence starting with it
is. It is the shared authority for sequence length: the UTF-8 codec's Decode
and the UTF-8 iterators' advance both index it directly.

The values partition the byte range:

- 1-4: a valid UTF-8 sequence of that length.
- 0: a continuation byte (0x80-0xBF) — never a valid lead; consumers treat it
  as malformed.
- 5-6: legacy overlong leads (0xF8-0xFD); the codec consumes and rejects
  them, the iterators step over them.
- 7: 0xFE and 0xFF — invalid leads; consumers treat them as malformed.

The table encodes lead-byte length only; it says nothing about whether the
continuation bytes of a sequence are well-formed. Validity of the rest of a
sequence is the codec's check, and iterators advance by the declared length
without verifying continuations.

0xC0 and 0xC1 are listed as two-byte leads even though they can only start
overlong sequences; the codec rejects them through its per-length minimum
check rather than through the table.

The table is constexpr at namespace scope, so each translation unit that
includes it gets its own internal-linkage copy; there is no shared object and
no way to extend it without editing the table.