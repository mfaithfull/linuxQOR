# Task 2 Implementation Plan — Unicode transforms (Class U, `qor_codec`)

Date: 24 Dec 2026
Status: **Ready to execute.** Refines the Task 2 row in `docs/codecs_plan.md` §6
for implementation purposes, using the committed triage table
(`docs/codecs_triage.md`) as the definitive scope. Follows the Task 0 / Task 1 /
Task 1b pattern already proven in-tree; the `CodePage<C, Mib>` interface is
unchanged per CP-5.

Two things differ from the parent plan's Task 2 row:

1. **The difference — five Class U codecs already exist.** UTF-7 (MIB 1012,
   Task 0 exemplar), UTF-8 (106), UTF-16 (1015), UTF-16LE (1014, Task 0 exemplar)
   and UTF-32 (1017) are implemented and registered (§1). Task 2 implements the
   **remaining 12** qor_codec Class U Mibs from the triage table — which is a
   larger set than the parent plan's list: the triage additionally assigns
   UNICODE-1-1-UTF-7 (103), ISO-10646-UCS-Basic (1002), ISO-10646-Unicode-Latin1
   (1003), ISO-10646-J-1 (1004) and UNICODE-1-1 (1010) to Task 2 (flagged-row
   decisions, `docs/codecs_triage.md:35-37`).
2. **The wrinkle — algorithmic, not table-driven.** Every Task 2 codec is a
   Unicode transform: the code space (0x0000–0x10FFFF) is far too large for a
   direct mapping table, so each codec is **arithmetic** — range checks,
   surrogate math, base64 serialisation. The triage marks all 12 rows
   "algorithmic (no table)" (`docs/codecs_triage.md:153-189`). **No generated
   tables are produced, the CP-6 licence gate is not triggered, and
   `tools/codepage-tables/` is untouched** (§3).

The `Mib` enum already carries all twelve values (`codepagebase.h`:
`Unicode11UTF7`=103 (implicit in the 4…106 chain, `:116`), `Unicode`=1000 `:120`,
`UCS4`=1001 `:133`, `UnicodeASCII`=1002 `:134`, `UnicodeLatin1`=1003 `:135`,
`UnicodeJapanese`=1004 `:136`, `Unicode11`=1010 `:142`, `UTF16BE`=1013 `:144`,
`CESU8`=1016 `:146`, `UTF32BE`=1018 `:147`, `UTF32LE`=1019 `:148`,
`UTF7IMAP`=1021 `:149`). **No enum change is required** — Task 2 only
implements and registers the codecs (as in Task 1b). No existing value is
renumbered.

---

## 1. Current state — Class U codecs already in tree (the difference)

Verified inventory (`qor_codec.cpp`, `codepages/`):

| MIB | Codec | C type | Files | Registered at |
|---|---|---|---|---|
| 106 | UTF8CodePage | `char8_t` | `codepages/utf8.h/.cpp` | `qor_codec.cpp:22` / `:62` |
| 1012 | UTF7CodePage | `char8_t` | `codepages/utf7.h/.cpp` | `qor_codec.cpp:29` / `:69` |
| 1014 | UTF16LECodePage | `char16_t` | `codepages/utf16le.h/.cpp` | `qor_codec.cpp:27` / `:67` |
| 1015 | UTF16CodePage | `char16_t` | `codepages/utf16.h/.cpp` | `qor_codec.cpp:19` / `:59` |
| 1017 | UTF32CodePage | `char32_t` | `codepages/utf32.h/.cpp` | `qor_codec.cpp:20` / `:60` |

These five are **not touched** by Task 2 (no regression surface). They are the
reference implementations for the new codecs:

- `utf16.cpp` / `utf16le.cpp` — surrogate-aware 16-bit arithmetic
  (replacement 0xFFFD, pair composition/decomposition, `available` checks).
- `utf32.cpp` — 32-bit scalar-value validation.
- `utf8.cpp` — lead-byte range dispatch with in-file `SequenceMask` /
  `SequenceMinimum` constants and overlong/surrogate rejection.
- `utf7.cpp` — RFC 2152 shifted sequences, base64 set B, CP-3 one-code-point
  per sequence, UTF-16BE octet serialisation.

Current registration count: **39** codecs (`qor_codec.cpp:17-55`). After Task 2:
**51**. (`purpose.md:8` still says "About 13 of the ~250 declared Mib pages are
implemented" — stale since Tasks 1/1b; Task 2 refreshes it, §6.)

---

## 2. Scope — the twelve remaining Class U Mibs (committed triage)

From `docs/codecs_triage.md` (rows :153-189) and
`tools/codepage-tables/data/character-sets-1.csv` (rows :426, :467-500):

| MIB | IANA name | Aliases | Source / reference | C type | Structure |
|---|---|---|---|---|---|
| 103 | UNICODE-1-1-UTF-7 | `csUnicode11UTF7` | RFC 1642 | `char8_t` | UTF-7 shifted sequences, CP-3 |
| 1000 | ISO-10646-UCS-2 | `csUnicode` | ISO 10646; "network byte order … 16-bit integer space" | `char16_t` | fixed 16-bit unit, BMP |
| 1001 | ISO-10646-UCS-4 | `csUCS4` | ISO 10646; "full code space … 31-bit numbers" | `char32_t` | fixed 32-bit unit |
| 1002 | ISO-10646-UCS-Basic | `csUnicodeASCII` | ISO 10646 App. A; "ASCII subset … Basic Latin = collection 1" | `char16_t` | fixed 16-bit, ASCII repertoire |
| 1003 | ISO-10646-Unicode-Latin1 | `csUnicodeLatin1`, `ISO-10646` | RFC 1815; "Latin-1 subset … collections 1 and 2" | `char16_t` | fixed 16-bit, Latin-1 repertoire |
| 1004 | ISO-10646-J-1 | `csUnicodeJapanese` | RFC 1815; "ISO 10646 Japanese" | `char16_t` | fixed 16-bit, Japanese profile |
| 1010 | UNICODE-1-1 | `csUnicode11` | RFC 1641 | `char16_t` | fixed 16-bit, Unicode 1.1 BMP |
| 1013 | UTF-16BE | `csUTF16BE` | RFC 2781 | `char16_t` | surrogate-aware, byte-swapped units |
| 1016 | CESU-8 | `csCESU8`, `csCESU-8` | Unicode TR #26 (Toby Phipps) | `char8_t` | UTF-8 of UTF-16 code units |
| 1018 | UTF-32BE | `csUTF32BE` | Unicode TR #19 (Mark Davis) | `char32_t` | fixed 32-bit, byte-swapped units |
| 1019 | UTF-32LE | `csUTF32LE` | Unicode TR #19 (Mark Davis) | `char32_t` | fixed 32-bit, native units |
| 1021 | UTF-7-IMAP | `csUTF7IMAP` | RFC 3501 §5.1.3 | `char8_t` | modified UTF-7, CP-3 |

None of the twelve has a preferred MIME name in the IANA registry; per the
Task 1b convention the codec passes the IANA **name** as both `name` and
`MIMEName` to `CodePage(...)`.

---

## 3. Algorithmic design (the wrinkle)

**No codec in Task 2 produces a table.** The triage classifies all twelve as
"algorithmic (no table)"; the CP-6 licence gate (parent plan §1) is therefore
not triggered and `tools/codepage-tables/` and its generators are untouched.

Why algorithmic is the only sane choice here (parent plan §2, Class U): the
mapped code space is 0x0000–0x10FFFF (1,114,112 scalar values). A direct
byte↔code-point table is impractical for that space — it would be megabytes per
codec and mostly identity. Every Class U codec instead computes its mapping:

- **Fixed-width units (1000/1001/1002/1003/1004/1010/1013/1018/1019):** the
  unit↔code-point map is the identity over the unit's domain, plus surrogate
  arithmetic where the encoding is surrogate-aware. Range checks decide
  domain membership; shifts and masks do the pair composition.
- **CESU-8 (1016):** UTF-8 range dispatch (lead-byte ranges) plus 3-byte
  surrogate-half handling; overlong rejection by minimum-value comparison.
- **UTF-7 family (103/1021):** base64 serialisation of UTF-16BE octets; the
  64-character alphabet is the only constant (a 64-byte string literal, exactly
  as `utf7.cpp:23` already does).

**Constant arrays are permitted** where they mirror in-tree in-file patterns —
hand-written constants in the codec's own translation unit, not generated
tables:

- `utf8.cpp:21-31` `SequenceMask` / `SequenceMinimum` (lead-byte dispatch and
  overlong minimums) — CESU-8 mirrors this shape with its own constants
  (its sequence lengths differ: no 4-byte sequences).
- `utf7.cpp:23` `Base64Alphabet` — the UTF-7 family uses the same literal
  shape (IMAP variant substitutes `,` for `/`).
- `utf16.cpp:11-17` / `utf16le.cpp:11-17` surrogate-range constants — the
  16-bit and 32-bit pages reuse the same constant style.

Each codec's `.cpp` is self-contained (the family pattern: one `.h`/`.cpp` per
codec, no shared algorithm header). Some arithmetic is duplicated between
closely-related codecs (e.g. UCS-4 vs the existing UTF-32; UNICODE-1-1 vs
UCS-2; the three repertoire profiles) — accepted, because `Mib` is a template
key and the family convention is self-contained codecs. Do **not** refactor the
five implemented codecs to share code (regression surface; they are tested).

---

## 4. Baked-in decisions

### 4.1 Interface invariants (CP-5, existing behaviour)

- `Encode` returns `false` when `space == nullptr` or `available` is too small
  for the whole output (check the total needed up front, as `utf7.cpp:169`
  does). `available` is decremented by the units consumed; `space` advanced.
- Invalid scalar values (bare surrogate code points, values above 0x10FFFF)
  **encode as the replacement character 0xFFFD**, not as a failure — the
  Unicode-transform family behaviour (`utf16.md`, `utf32.cpp:28-31`,
  `utf8.cpp:55-58`).
- Code points **outside the encoding's domain** (astral values for the 16-bit
  pages; non-repertoire values for the profiled pages) return `false` — CP-5
  "unmapped code points" behaviour. This is the distinction from 4.1's first
  bullet: an invalid scalar value is substituted; a valid-but-unrepresentable
  value fails.
- `Decode` returns 0xFFFD for input it cannot map to a scalar value, consumes
  the offending unit(s), and with no input (`chars == nullptr` or
  `available == 0`) returns 0xFFFD leaving `available` unchanged
  (`utf16le.md`).
- `CodePage<C, Mib>` ctor: `(name, MIMEName, aliasArray, aliasCount)`;
  `charset_of<Mib::…>` specialization; `qor_pp_module_interface_gcc(QOR_CODEC)`
  on the class, `qor_pp_module_interface(QOR_CODEC)` on members; `// doc:` line
  after the licence header in both `.h` and `.cpp`.

### 4.2 Endianness / byte-swap convention

The `C` type stays the **code unit**, never the octet (parent plan §8;
`utf16le.md:8-9`: "endianness is a serialization concern below this
interface"). Within that convention:

- **Native-unit pages** store code units as-is. On the little-endian deployment
  host, native storage *is* little-endian wire order. This covers UTF-16 (1015,
  existing), UTF-16LE (1014, existing), UTF-32 (1017, existing), UTF-32LE
  (1019, new — behaviourally identical to UTF-32), and the five historical
  16-bit registrations (1000/1002/1003/1004/1010).
- **Byte-swap pages** byte-swap each code unit internally: `Encode` stores
  `byteswap(unit)`, `Decode` un-swaps before interpreting. This is the
  convention the committed docs prescribe for the BE variants — Task 0 plan
  §7.2 ("the BE variant (Task 2) byte-swaps each unit internally") and
  `utf16le.md:11-12` ("The BE variant byte-swaps each unit internally
  (Task 2)"). It covers **UTF-16BE (1013)** and **UTF-32BE (1018)**. On the
  little-endian host, their buffers' bytes are the RFC 2781 / TR #19 BE streams.
- The byte-swap is **unconditional** (host-independent at the code-unit level);
  the code-point round-trip is exact on any host. The byte-level wire order of
  a `char16_t`/`char32_t` buffer is inherently host-ordered — that is the
  accepted consequence of keeping `C` a code unit (parent plan §8).
- Goldens pin the convention (test asserts exact unit values):
  - UTF-16BE `Encode(U+12345)` → units `0x08D8`, `0x45DF`
    (byte-swaps of the RFC 2781 pair D808/DF45).
  - UTF-16LE `Encode(U+12345)` → units `0xD808`, `0xDF45` (existing,
    `utf16le.md:10-11` golden).
  - UTF-32BE `Encode(U+12345)` → `0x45230100`; UTF-32LE/UTF-32 → `0x00012345`.

The historical 16-bit entries (RFC 1641 / RFC 1815 document "16 bit big endian
form" / "most significant octet first") are implemented as **native-unit**
pages: the parent plan scopes the byte-swap convention specifically to the
UTF-16BE/LE and UTF-32BE/LE Mibs (§2 Class U fit; §8), and the triage
classifies the historical rows by structure/repertoire, not as endianness
variants. Their big-endian serialization note is recorded in each contract doc
(the same way `utf16le.md` records the LE-stream note), not enforced at the
unit level. Flagged as an open item (§9) — default stands unless execution
finds a consumer that needs the swap.

### 4.3 Domain and validity, per family

| Family | Mibs | Domain | Astral input | Surrogate input | Pair composition |
|---|---|---|---|---|---|
| 16-bit BMP (pre-RFC 2781) | 1000, 1002, 1003, 1004, 1010 | 0x0000–0xFFFF (profile-subset for 1002/1003) | `false` (outside 16-bit domain) | 0xFFFD replacement | **none** — surrogate units decode to 0xFFFD, consuming one unit |
| UTF-16BE | 1013 | full scalar space | surrogate pair (2 swapped units) | 0xFFFD replacement | yes (RFC 2781) |
| UCS-4 | 1001 | full scalar space | `false`? no — n/a (32-bit unit carries any scalar value) | 0xFFFD replacement | none (32-bit unit = one scalar value) |
| UTF-32LE | 1019 | full scalar space | n/a | 0xFFFD replacement | none |
| CESU-8 | 1016 | full scalar space | 6 bytes (high half 3 + low half 3) | 0xFFFD replacement | yes (across two CESU-8 sequences) |
| UTF-7 family | 103, 1021 | full scalar space | one shifted sequence, 4 UTF-16BE octets | 0xFFFD / ill-formed per RFC | yes within one sequence (CP-3: one code point per sequence) |

Notes:

- The 16-bit BMP pages predate surrogate pairs (Unicode 1.1 / ISO 10646
  profiles): they have **no** pair composition. A surrogate unit in input is
  not a scalar value → 0xFFFD. An astral `CodePoint` is a valid scalar value
  that UCS-2/UNICODE-1-1 cannot carry in 16 bits → `false` (CP-5). This is the
  observable difference from UTF-16BE, which carries astral values as pairs.
- UCS-4 (1001) is algorithmically identical to the existing UTF-32 page (1017):
  both are 32-bit fixed scalar-value encodings (UTF-32 is the RFC 2781 name,
  UCS-4 the ISO 10646 name). Separate class, same arithmetic — accepted
  duplication (§3). The IANA "31-bit numbers" note (`character-sets-1.csv:470-471`)
  is a historical artefact of ISO/IEC 10646-1:1993's 31-bit UCS-4 code space;
  the codec implements the modern full scalar space, as UTF-32 does.
- UNICODE-1-1 (1010) is the same transform as UCS-2 (1000): RFC 1641 states
  Unicode 1.1 "is identical with the character repertoire and coding of
  ISO/IEC 10646-1:1993 … Coded Representation Form=UCS-2". Two registry
  registrations of one transform (CP-4 vocabulary), documented as such in both
  contract docs.

### 4.4 Repertoire profiles (1002 / 1003 / 1004)

RFC 1815 profiles the 16-bit form to character collections:

- **UCS-Basic (1002):** Basic Latin, collection 1 — contiguous range
  U+0000–U+007F (IANA note: "ASCII subset of Unicode"). `Encode`: `cp <= 0x7F`
  → unit; else `false`. Algorithmic range check.
- **Unicode-Latin1 (1003):** Basic Latin + Latin-1 Supplement, collections 1–2
  — contiguous range U+0000–U+00FF (RFC 1815: 0020–007E and 00A0–00FF plus C0/C1
  controls). `Encode`: `cp <= 0xFF` → unit; else `false`. Algorithmic range
  check.
- **J-1 (1004):** a **non-contiguous** profile (Basic Latin, Latin-1, Greek,
  Cyrillic, punctuation, Hiragana, Katakana, CJK restricted to JIS X 0208,
  half/fullwidth forms — RFC 1815). Enforcing it needs a membership table, which
  contradicts the triage's "algorithmic (no table)" classification and would
  trigger CP-6. **Decision: implement J-1 as the full BMP transform** (same
  domain rules as UCS-2: astral → `false`, surrogate → 0xFFFD), document the
  RFC 1815 profile in the contract doc, do not enforce repertoire membership.
  Flagged as an open item (§9).
- **Decode asymmetry:** the profile restriction is an `Encode`-side domain
  rule. `Decode` maps any BMP unit to its scalar value (surrogate → 0xFFFD);
  it does not reject out-of-profile units. Document the asymmetry per codec
  (the Class S first-match precedent, parent plan §2).

### 4.5 UTF-7 family (103 / 1021) — CP-3

Both follow the in-tree UTF-7 page's shape (`utf7.cpp`): stateless,
self-delimiting shifted sequences, **one code point per sequence (CP-3)**;
shifted content serialised as UTF-16BE octets, surrogate halves as separate
16-bit quantities (astral → one 4-octet sequence). Multi-code-point sequences
from grouping encoders are a documented limitation, asserted in tests (the
`utf7codecpage.cpp` precedent).

**UNICODE-1-1-UTF-7 (103):** RFC 1642 is the 1994 predecessor of RFC 2152;
registry entry 103 is the historical MIME name for the same UTF-7 transform
(RFC 1642 §"Use of Character Set UTF-7 Within MIME": "The MIME character set
identifier is UNICODE-1-1-UTF-7"). Implement as a separate class with the
proven in-tree RFC 2152 algorithm (`utf7.cpp`); record the RFC 1642 lineage in
the contract doc. Any set-definition differences between RFC 1642 and RFC 2152
(e.g. RFC 1642's set O includes `*`, which the in-tree codec shift-encodes)
are recorded, defaulting to the in-tree algorithm — flagged (§9).

**UTF-7-IMAP (1021):** modified UTF-7 per RFC 3501 §5.1.3 (fetched and
verified this session). Deltas from UTF-7, all baked in:

| Aspect | UTF-7 (RFC 2152) | UTF-7-IMAP (RFC 3501 §5.1.3) |
|---|---|---|
| Shift character | `+` | `&` |
| Literal shift char | `+-` → `+` | `&-` → `&` |
| Direct set | set D + set O + rule 3 (space/tab/CR/LF) | printable ASCII 0x20–0x25 and 0x27–0x7E **only** (tab/LF/CR are *not* direct; they shift-encode) |
| Base64 alphabet | A–Z a–z 0–9 `+` `/` | A–Z a–z 0–9 `+` `,` (`,` replaces `/`) |
| Termination | `-` absorbed; non-set-B terminates | same shape; RFC forbids implicit shifts for mailbox names, but the codec keeps the permissive UTF-7 shape (stop at non-set-B, absorb `-` when present) — documented deviation |

CP-3 applies: the RFC's own example `&U,BTFw-` encodes two code points in one
run; the codec returns the first and consumes the whole run (documented
limitation, same as `+ZeVnLIqe-`). Goldens: `&-` → `&`; `&Jjo-` → U+263A;
`&U,BTFw-` → first code point of the run (exact expected values verified
against RFC 3501 when writing the test).

### 4.6 CESU-8 (1016) — Unicode TR #26

CESU-8 encodes each UTF-16 **code unit** as UTF-8: BMP non-surrogate →
standard 1–3-byte UTF-8; each surrogate **half** → a 3-byte sequence
(high D800–DBFF → `ED A0 80`–`ED AF BF`; low DC00–DFFF → `ED B0 80`–`ED BF BF`).
There are **no 4-byte sequences**.

- `Encode`: ASCII → 1 byte; BMP non-surrogate → 2–3 bytes (standard UTF-8
  arithmetic); astral → 6 bytes (high half then low half, each 3-byte UTF-8 of
  the 16-bit half); surrogate `CodePoint` / > 0x10FFFF → 0xFFFD → `EF BF BD`
  (3 bytes, family substitution rule).
- `Decode`: lead-byte range dispatch — `0x00–0x7F` → 1; `0xC0–0xDF` → 2;
  `0xE0–0xEF` → 3; `0xF0–0xFF` → **invalid in CESU-8** → 0xFFFD, consume one
  byte. 3-byte sequences: validate continuation bytes (`0x80–0xBF`), reject
  overlong (minimum-value comparison, the `utf8.cpp:27-31` shape), then:
  - high half followed by a low-half CESU-8 sequence (`ED B0–BF xx`) → compose
    the pair, consume 6 bytes;
  - lone high half / lone low half → 0xFFFD, consume 3.
- No generated table: the dispatch is hand-written range constants in the
  codec's `.cpp` (§3). Goldens: `U+12345` → `ED A0 88 ED BD 85`; `U+00A9` →
  `C2 A9`; `U+0041` → `41`.

### 4.7 LocalString typedef collision (1000 / 1001)

`strings.h:12-13` already defines `typedef SimpleString< char32_t > UCS4String;`
and `typedef SimpleString< char16_t > UCS2String;` (backed by the UTF-32/UTF-16
pages via `encoding_of`, `abstractstring.h:51-73`). Adding
`LocalString< char16_t, Mib::Unicode > UCS2String` or
`LocalString< char32_t, Mib::UCS4 > UCS4String` to the block at `:31-64` would
be a redefinition in namespace `qor` — a compile error.

**Decision: skip the LocalString typedefs for Mib::Unicode (1000) and
Mib::UCS4 (1001).** The two new pages are registry/vocabulary completeness per
CP-4; consumers needing a codec-backed string for them can write
`LocalString< char16_t, Mib::Unicode >` / `LocalString< char32_t, Mib::UCS4 >`
directly. The other ten codecs get typedefs (§6). Flagged (§9) — if a named
typedef is wanted, pick a non-colliding name at execution time.

---

## 5. Per-codec specifications

Class/file naming follows the repo style (ASCII, no hyphens; class =
`<Mib-name>CodePage`, except UCS-2 whose Mib is `Unicode`):

| Mib | Class | Files | `CodePage(...)` name / MIME | Aliases | Unit convention | Encode domain |
|---|---|---|---|---|---|---|
| `Unicode11UTF7` (103) | `Unicode11UTF7CodePage` | `codepages/unicode11utf7.h/.cpp` | `UNICODE-1-1-UTF-7` | `csUnicode11UTF7` | n/a (8-bit) | full scalar space, CP-3 |
| `Unicode` (1000) | `UCS2CodePage` | `codepages/ucs2.h/.cpp` | `ISO-10646-UCS-2` | `csUnicode` | native | BMP, astral → `false` |
| `UCS4` (1001) | `UCS4CodePage` | `codepages/ucs4.h/.cpp` | `ISO-10646-UCS-4` | `csUCS4` | native | full scalar space |
| `UnicodeASCII` (1002) | `UnicodeASCIICodePage` | `codepages/unicodeascii.h/.cpp` | `ISO-10646-UCS-Basic` | `csUnicodeASCII` | native | ≤ 0x7F, else `false` |
| `UnicodeLatin1` (1003) | `UnicodeLatin1CodePage` | `codepages/unicodelatin1.h/.cpp` | `ISO-10646-Unicode-Latin1` | `csUnicodeLatin1`, `ISO-10646` | native | ≤ 0xFF, else `false` |
| `UnicodeJapanese` (1004) | `UnicodeJapaneseCodePage` | `codepages/unicodejapanese.h/.cpp` | `ISO-10646-J-1` | `csUnicodeJapanese` | native | BMP (profile documented, not enforced) |
| `Unicode11` (1010) | `Unicode11CodePage` | `codepages/unicode11.h/.cpp` | `UNICODE-1-1` | `csUnicode11` | native | BMP, astral → `false` |
| `UTF16BE` (1013) | `UTF16BECodePage` | `codepages/utf16be.h/.cpp` | `UTF-16BE` | `csUTF16BE` | **byte-swapped** | full scalar space, pairs |
| `CESU8` (1016) | `CESU8CodePage` | `codepages/cesu8.h/.cpp` | `CESU-8` | `csCESU8`, `csCESU-8` | n/a (8-bit) | full scalar space, 6-byte astral |
| `UTF32BE` (1018) | `UTF32BECodePage` | `codepages/utf32be.h/.cpp` | `UTF-32BE` | `csUTF32BE` | **byte-swapped** | full scalar space |
| `UTF32LE` (1019) | `UTF32LECodePage` | `codepages/utf32le.h/.cpp` | `UTF-32LE` | `csUTF32LE` | native | full scalar space |
| `UTF7IMAP` (1021) | `UTF7IMAPCodePage` | `codepages/utf7imap.h/.cpp` | `UTF-7-IMAP` | `csUTF7IMAP` | n/a (8-bit) | full scalar space, CP-3 |

Algorithm cores (reuse the in-tree reference implementations, §1):

- **1000/1002/1003/1004/1010** — `utf16.cpp` arithmetic minus pair
  composition: single unit for BMP non-surrogate; 0xFFFD for surrogate input;
  `false` for astral; profile range check for 1002/1003. `Decode`: unit →
  scalar value; surrogate unit → 0xFFFD consuming one unit.
- **1001/1019** — `utf32.cpp` arithmetic (validate scalar value, write/read one
  32-bit unit); 1018 adds the unconditional 32-bit byte-swap.
- **1013** — `utf16.cpp` arithmetic plus the unconditional 16-bit byte-swap on
  every unit written/read (pair composition still applies to the un-swapped
  units before swapping).
- **1016** — §4.6 (range dispatch + 3-byte surrogate halves + pair
  composition).
- **103** — `utf7.cpp` algorithm, RFC 1642 lineage documented.
- **1021** — `utf7.cpp` algorithm with the §4.5 IMAP policy deltas
  (`&` shift, `&-`, `,` alphabet, direct set 0x20–0x25/0x27–0x7E).

---

## 6. Wiring — the uniform deliverable set (parent plan §5)

Per codec, instantiated for `qor_codec` (`QOR_CODEC`):

1. `codepages/<name>.h` + `<name>.cpp` — class per §5, `charset_of<Mib::…>`
   specialization, export macros, `// doc:` line in both files.
2. `src/qor/essentials/text/codec/CMakeLists.txt` — add the `.cpp` to
   `add_library` (append after `codepages/decmcs.cpp`, `:45`).
3. `qor_codec.cpp` — `static qor::…CodePage s…;` +
   `static qor::CodePageRegEntry< C, qor::Mib::… > reg…(&s…);` appended after
   `:55` / `:95` respectively (follow the existing append pattern).
4. `codepages.h` — add `#include "codepages/<name>.h"` (append after `:47`).
5. `src/qor/essentials/text/strings/strings.h` — `LocalString<C, Mib::…>`
   typedefs in the block at `:31-64` (before the "Add types" comment `:65`),
   **ten of twelve** — skip Mib::Unicode and Mib::UCS4 per §4.7:
   `Unicode11UTF7String`, `UnicodeASCIICodePage`→`UnicodeASCIIString`,
   `UnicodeLatin1String`, `UnicodeJapaneseString`, `Unicode11String`,
   `UTF16BEString`, `CESU8String`, `UTF32BEString`, `UTF32LEString`,
   `UTF7IMAPString`. The `C` type must match each codec's `C`
   (`char16_t` for 1013; `char32_t` for 1018/1019; `char8_t` for the rest).
6. Contract docs under
   `docs/src/qor/essentials/text/codec/codepages/<name>.md` (mirrored paths;
   the pre-commit `doc-link-check` hook blocks commits with MISSING/MISMATCH
   doc lines).
7. Tests under `test/text/codec/test_<name>codepage.cpp` registered in
   `test/CMakeLists.txt` (append after `:116`, next to the codec test sources).
8. `src/qor/essentials/text/codec/purpose.md` — refresh the implemented count
   and codec list (currently stale at "About 13", `:8`; 39 → **51** after
   Task 2).
9. **No** `Mib` enum change, **no** generator change, **no** generated tables,
   **no** changes to the five implemented codecs (§1).

---

## 7. Validation (CP-8)

Test harness: `test/text/codec/codepage_harness.h` (Task 0 D5) —
`EncodeCodePoint` / `DecodeUnits` / `RegistryResolves`. Its `ScratchUnits = 16`
(`:22`) already covers the widest Task 2 output (UTF-7-IMAP astral sequence =
8 units; CESU-8 astral = 6 bytes); **no harness change needed**.

Per codec:

- **Exhaustive code-point round-trip** (parent plan §7 rule 1): for every code
  point in the codec's domain, `Encode` then `Decode` returns the original.
  - Full-scalar-space pages (1001, 1013, 1016, 1018, 1019, 103, 1021): sweep
    0x0000–0x10FFFF excluding surrogates — O(1) per point, cheap in-memory.
  - 16-bit BMP pages (1000, 1002, 1003, 1004, 1010): sweep 0x0000–0xFFFF;
    non-surrogate in-domain → round-trip; surrogate → assert `Encode` writes
    0xFFFD (not the surrogate) and `Decode` of that unit yields 0xFFFD; astral
    (1000/1004/1010) → assert `false`; out-of-profile (1002 > 0x7F,
    1003 > 0xFF) → assert `false`.
- **Invalid-input assertions**: surrogate `CodePoint` → 0xFFFD output (family
  substitution); `> 0x10FFFF` → 0xFFFD; CESU-8 `0xF0–0xFF` lead → 0xFFFD
  consuming one byte; truncated surrogate pairs / truncated CESU-8 sequences /
  unterminated UTF-7-IMAP runs → 0xFFFD with the consumed count asserted.
- **Registry coverage**: `RegistryResolves<C>(Mib::…, name, MIME, aliases)` for
  all twelve (name/MIME per §5, aliases per the CSV rows).
- **Golden vectors** from the sources of truth — exact values verified against
  the RFC/TR text when writing each test:
  - UTF-16BE: RFC 2781 §5 (U+12345 → units `0x08D8`, `0x45DF`; U+00A9 →
    `0xA900`).
  - UTF-32BE/LE: TR #19 (U+12345 → `0x45230100` / `0x00012345`).
  - CESU-8: TR #26 (U+12345 → `ED A0 88 ED BD 85`).
  - UTF-7-IMAP: RFC 3501 §5.1.3 (`&-`, `&Jjo-`, `&U,BTFw-`).
  - UNICODE-1-1-UTF-7: RFC 1642 examples (`+Jjo-`, `+AKM-`, `+-`, `+AH4-`).
  - UNICODE-1-1 / UCS-2 / profiles: RFC 1641 / RFC 1815 / ISO 10646 — unit
    goldens (e.g. U+0041 → `0x0041`; U+2262 → `0x2262` per the RFC 1641
    example sequence 0041,2262,0391,002E).
- **Placement / framework**: `test/text/codec/test_<name>codepage.cpp`,
  camelCase cases via `qor_pp_test_case` / `qor_pp_assert_that(...).isTrue()`,
  registered in `test/CMakeLists.txt`. No ctest.
- **Green** = `[OK](n/n)` and exit 0, run from the executable's own build
  directory.

Build and run (Task 0 §9; `cmakebuild` is the only CMake tree):

```powershell
cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug   # after CMakeLists changes
cmake --build cmakebuild --target qor_codec          # one target per command
cmake --build cmakebuild --target QORTest
cd cmakebuild\test\Debug
.\QORTest.exe *> ..\..\..\tmp\codec_test.log         # scratch log, delete when verified
```

TDD discipline (Task 0 §9): research first, one test first, observe RED, then
implement the smallest piece that makes it GREEN; report honestly if RED was
not observed.

---

## 8. Execution order

Sequential, one family at a time (standing instruction: parallel sub-agents
thrash the cache here — Task 1b §6 precedent). Families ordered so the shared
conventions are proven before the codecs that depend on them:

1. **UTF-16BE (1013)** — proves the byte-swap convention (§4.2) against the
   existing UTF-16/UTF-16LE goldens.
2. **UTF-32BE (1018) + UTF-32LE (1019)** — the 32-bit swap/native pair.
3. **UCS-2 (1000) + UNICODE-1-1 (1010)** — the 16-bit BMP core (no pair
   composition), then its registry twin.
4. **UCS-Basic (1002) + Unicode-Latin1 (1003) + J-1 (1004)** — the profiled
   1000 variant (range checks; J-1 documented-not-enforced).
5. **UCS-4 (1001)** — the UTF-32 twin.
6. **CESU-8 (1016)** — standalone 8-bit transform.
7. **UTF-7-IMAP (1021) + UNICODE-1-1-UTF-7 (103)** — the UTF-7 family, CP-3.

Each step lands the full §6 deliverable set and passes its §7 tests before the
next begins. Registration count and `purpose.md` update at the end.

---

## 9. Risks and open items

- **Byte-swap scope for the historical 16-bit entries (§4.2):** RFC 1641 /
  RFC 1815 document big-endian serialization, but the committed plan scopes the
  swap convention to UTF-16BE/LE and UTF-32BE/LE. Default: native-unit pages
  with the BE note documented. Confirm at execution whether any consumer needs
  the swap for 1000/1002/1003/1004/1010.
- **J-1 repertoire not enforced (§4.4):** enforcing the RFC 1815 profile needs
  a JIS X 0208 membership table (CP-6 gate, contradicts "algorithmic"). Default:
  full BMP transform, profile documented. Revisit only if a permissive
  machine-readable source appears.
- **RFC 1642 vs RFC 2152 set definitions (§4.5):** e.g. RFC 1642's set O
  includes `*`, which the in-tree codec shift-encodes. Default: follow the
  proven in-tree RFC 2152 algorithm for 103; record the difference in the
  contract doc.
- **UCS-2 / UCS-4 LocalString typedefs skipped (§4.7):** names collide with the
  `SimpleString` typedefs at `strings.h:12-13`. Default: skip; revisit if a
  non-colliding name is wanted.
- **Decode asymmetry on profiled pages (§4.4):** out-of-profile units decode to
  their scalar value (Encode-side restriction only). Document per codec.
- **CESU-8 4-byte leads:** `0xF0–0xFF` are invalid (no 4-byte sequences);
  consume one byte, return 0xFFFD. Test truncated/invalid leads.
- **UTF-7-IMAP implicit termination:** RFC 3501 forbids implicit shifts for
  mailbox names; the codec keeps the permissive UTF-7 shape. Documented
  deviation, not a statefulness problem (CP-3).
- **Host endianness of BE pages:** byte-level wire order of a code-unit buffer
  is host-ordered; the code-unit round-trip is host-independent. Accepted
  consequence of `C` staying a code unit (parent plan §8).
- **`purpose.md` staleness:** the implemented-count line predates Tasks 1/1b;
  Task 2 refreshes it to 51.
- **No regression surface:** the five implemented Class U codecs and the
  harness are untouched; existing tests must stay green.