# Unicode11UTF7CodePage contract

UNICODE-1-1-UTF-7 (Mib 103, IANA name `csUnicode11UTF7`): the historical MIME
name for the UTF-7 transform. RFC 1642 ("Unicode-1-1-UTF-7", 1994) is the
predecessor of RFC 2152; its §"Use of Character Set UTF-7 Within MIME" states
the MIME character-set identifier is UNICODE-1-1-UTF-7. This page reuses the
proven in-tree RFC 2152 algorithm from `utf7.cpp` verbatim — the same shifted
sequences, base64 set B, CP-3 one-code-point-per-sequence, and UTF-16BE octet
serialisation — registered under the historical name (CP-4 vocabulary
completeness). The page is stateless, over `char8_t`.

The algorithm is identical to UTF7CodePage (Mib 1012): `'+'` shift character,
`"+-"` literal for `'+'`, set D + set O + the rule-3 characters (tab, LF, CR,
space) as the direct set, and the RFC 2045 base64 alphabet (`+` `/`).

RFC 1642 vs RFC 2152 set-definition differences are recorded, defaulting to
the in-tree algorithm (plan §9 open item): RFC 1642's set O includes `*`,
which the in-tree codec shift-encodes rather than passing through directly.
No behavioural deviation is introduced; the lineage is documentation only.

`Encode`:

- direct-set code points (< 0x80) pass through as one byte; `'+'` encodes as
  `"+-"`;
- every other code point serialises as UTF-16BE octets (astral values as a
  surrogate pair, each half a separate 16-bit quantity → one 4-octet shifted
  sequence), base64-encoded between `'+'` and `'-'`: U+263A → `+Jjo-`,
  U+00A3 → `+AKM-`, U+0000 → `+AAA-`, U+007E (`~`) → `+AH4-`;
- invalid scalar values (bare surrogate code points, values above 0x10FFFF)
  return `false`. This mirrors the in-tree UTF-7 algorithm and is a documented
  deviation from the transform-family substitution rule (CP-5 writes 0xFFFD);
  the UTF-7 family fails on invalid scalars rather than substituting;
- `Encode` returns false when `space` is null or fewer bytes than the whole
  sequence need remain (the total is checked up front, as `utf7.cpp:169`).

`Decode` (CP-3, one code point per shifted sequence):

- a non-shift byte below 0x80 is returned directly; bytes ≥ 0x80 are ill-formed
  (sentinel 0xFFFD, consuming one byte);
- `"+-"` yields `'+'`; a `'+'` followed by a character outside set B and not
  `'-'` is ill-formed (sentinel, consuming one byte);
- a shifted run is base64-decoded to UTF-16BE units; a high surrogate paired
  with a following low surrogate in the same run composes an astral value, a
  lone surrogate is ill-formed (sentinel); non-zero leftover bits are
  ill-formed. The whole run is consumed, so a multi-code-point grouping
  sequence (RFC 2152's `+ZeVnLIqe-`) yields only its first code point — a
  documented limitation, asserted in tests.

With no input (`chars` null or `available` zero) `Decode` returns 0xFFFD and
leaves `available` unchanged.

Registered as Mib::Unicode11UTF7 with name and MIME name `UNICODE-1-1-UTF-7`
and alias `csUnicode11UTF7`; `Unicode11UTF7String` is the `LocalString` typedef
for it. The behavioural twin is UTF7CodePage (Mib 1012); the modified-IMAP
sibling is UTF7IMAPCodePage (Mib 1021).