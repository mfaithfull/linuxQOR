# UTF7IMAPCodePage contract

UTF-7-IMAP (Mib 1021, IANA name `csUTF7IMAP`): modified UTF-7 per RFC 3501
§5.1.3, the mailbox-name profile of UTF-7 used by IMAP. Same shape as the
in-tree RFC 2152 algorithm (`utf7.cpp`) — stateless, self-delimiting shifted
sequences, one code point per sequence (CP-3), shifted content serialised as
UTF-16BE octets — with the IMAP deltas baked in. The page is over `char8_t`.

Deltas from UTF-7 (RFC 2152):

| Aspect | UTF-7 | UTF-7-IMAP |
|---|---|---|
| Shift character | `+` | `&` |
| Literal shift char | `+-` → `+` | `&-` → `&` |
| Direct set | set D + set O + rule 3 (space/tab/CR/LF) | printable ASCII 0x20–0x25 and 0x27–0x7E **only** |
| Base64 alphabet | `+` `/` | `+` `,` (`,` replaces `/`) |

Tab, LF and CR are **not** direct in UTF-7-IMAP; they shift-encode. `'&'` is
the shift character, so it is not direct.

`Encode`:

- direct-set code points (0x20–0x25, 0x27–0x7E) pass through as one byte;
  `'&'` encodes as `"&-"`;
- every other code point serialises as UTF-16BE octets (astral values as a
  surrogate pair → one 4-octet shifted sequence), base64-encoded between `'&'`
  and `'-'` with the `,` alphabet: U+263A → `&Jjo-`, tab (U+0009) → `&AAk-`;
- invalid scalar values (bare surrogate code points, values above 0x10FFFF)
  return `false` — mirroring the in-tree UTF-7 algorithm and documented as a
  deviation from the transform-family substitution rule (CP-5 writes 0xFFFD);
- `Encode` returns false when `space` is null or fewer bytes than the whole
  sequence need remain (the total is checked up front, as `utf7.cpp:169`). The
  widest sequence is an astral value: `'&'` + 6 base64 units + `'-'` = 8 bytes.

`Decode` (CP-3, one code point per shifted sequence):

- a non-shift byte below 0x80 is returned directly (the direct set is an
  Encode-side rule; Decode passes any non-`&` ASCII byte through); bytes ≥ 0x80
  are ill-formed (sentinel 0xFFFD, consuming one byte);
- `"&-"` yields `'&'`; an `'&'` followed by a character outside set B and not
  `'-'` is ill-formed (sentinel, consuming one byte);
- a shifted run is base64-decoded to UTF-16BE units; a high surrogate paired
  with a following low surrogate composes an astral value, a lone surrogate is
  ill-formed; non-zero leftover bits are ill-formed. The whole run is consumed,
  so RFC 3501's own example `&U,BTFw-` (two code points U+53F0, U+5317 in one
  run) yields only its first code point U+53F0 — a documented limitation,
  asserted in tests. RFC 3501 forbids implicit shifts for mailbox names, but
  the codec keeps the permissive UTF-7 shape (stop at non-set-B, absorb `-`
  when present) — a documented deviation, not a statefulness problem.

With no input (`chars` null or `available` zero) `Decode` returns 0xFFFD and
leaves `available` unchanged.

Registered as Mib::UTF7IMAP with name and MIME name `UTF-7-IMAP` and alias
`csUTF7IMAP`; `UTF7IMAPString` is the `LocalString` typedef for it. The
behavioural twin is UTF7CodePage (Mib 1012); the historical-name sibling is
Unicode11UTF7CodePage (Mib 103).