# UTF7CodePage contract

UTF-7 (RFC 2152) over `char8_t`: printable ASCII and the rule-3 characters
(tab, LF, CR, space) pass through unchanged; every other code point is
encoded in a `+...-` shifted sequence. `+` itself is written as `+-`, and
the characters outside sets D/O (including `\` and `~`) are shift-encoded,
so every emitted sequence is self-terminating and the page is stateless —
encoding and decoding carry no cross-call state.

`Encode` serialises the code point as UTF-16BE octets, most significant
first (RFC 2152 §3; a surrogate pair contributes each half as a separate
16-bit quantity) and base64-encodes those octets with the RFC 2045 alphabet
minus the `=` pad (set B), wrapped in `+` and `-`. `Encode` returns false
when fewer than the sequence requires of space, or for a code point outside
the legal Unicode range or a lone surrogate.

`Decode` decodes a modifier-delimited run: a run of set-B characters between
`+` and `-`. `+-` decodes to `+`; a lone `+` at end of input, a `+` not
followed by a set-B character, a run that forms no complete 16-bit unit,
non-zero leftover bits, or an unpaired surrogate decodes to the sentinel
0xFFFD with the offending run consumed. Bytes 0x80 and above are ill-formed
and consume one unit. Printable ASCII passes through one unit per byte; with
no input available `Decode` returns the sentinel 0xFFFD and leaves
`available` unchanged.

The page is deliberately minimal (CP-3): one code point per `+...-`
sequence, no `&`-style IMAP folder naming — that variant is registered
separately as Mib::UTF7IMAP and is not implemented here.