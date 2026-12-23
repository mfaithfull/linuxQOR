# Codepages Implementation Plan (A9 — Codepage completeness)

Date: 23 Dec 2026 (updated 23 Dec 2026)
Status: **Decisions baked in; Task 1 (22/28 Class S codecs) complete; Task 1b (6 codecs) deferred.** Supersedes the A9/B5 rows in
`docs/qor_text_opportunities.md` for planning purposes. Every IANA entry is
classified by encoding *structure*, not analysed one at a time, so the fit
analysis is done before any codec is written.

Source list: IANA Character Sets registry,
`https://www.iana.org/assignments/character-sets/character-sets-1.csv`
(~160 rows, MIB 3 … 2260). The `Mib` enum in
`src/qor/essentials/text/codec/codepagebase.h` is the in-tree vocabulary; it
currently covers MIB 0…106 plus 1000/1015/1017 and **9 implemented codecs**
(`qor_codec.cpp:17-35`: C, ASCII, UTF-16, UTF-32, ISOLatin1, UTF-8, ISOLatin2,
ISO-8859-3, ISO-8859-4).

---

## 1. Decisions (baked in)

These are settled; later sections execute them. They are numbered CP-1…CP-8
and are local to this plan (promote to `docs/agent/DECISIONS.md` if a global
record is wanted).

- **CP-1 — Class X is excluded: do not implement, not deferred.** The stateful
  codecs (ISO-2022 family, HZ, CP50220, KOI7-switched, SCSU, BOCU-1) are **not**
  implemented behind `CodePage<C, Mib>` and are **not** scheduled for a future
  stateful interface. They are recorded here as a known, deliberate gap.
- **CP-2 — Scope breadth: all ≈100 fit-able entries, split by module.** The
  modern sets land in **`qor_codec`**; the ≈40 legacy entries (IBM EBCDIC/PC/DOS
  family + obsolete ISO-IR national/graphics sets + publishing/DTP sets) are
  delegated to a **new `qor_extracodecs` module** that is an **optional link
  dependency** — a consumer must explicitly link `qor_extracodecs` for those
  codecs to be registered and usable.
- **CP-3 — UTF-7 / UTF-7-IMAP are implemented stateless, restricted to
  one-code-point-per-sequence.** RFC 2152 Rule 2 makes shifted sequences
  self-delimiting (a sequence terminates at a non-set-B character or an explicit
  `-`, both in-stream), so no cross-call state is needed. The restriction is
  required because `Decode` yields one `CodePoint` per call while a single
  shifted sequence *can* encode multiple code points (RFC's own `+ZeVnLIqe-`
  encodes three Han characters). The qor encoder emits one code point per
  sequence, so round-trip is exact; decoding a third-party grouping encoder's
  multi-code-point sequences is a documented limitation. **No other codec is
  one-code-point-per-sequence** — they are fixed/variable-width per code point.
- **CP-4 — The `Mib` enum is the shared vocabulary and lives in `qor_codec`.**
  It is extended to cover the complete in-scope IANA MIB list (modern *and*
  legacy), because a single `enum class` cannot be extended across modules and
  is used as the `CodePage<C, Mib>` template key. `qor_codec` implements the
  modern subset; `qor_extracodecs` implements the legacy subset against the same
  vocabulary. A Mib value being present in the enum does **not** imply a codec
  is registered — registration depends on which module is linked (CP-2).
- **CP-5 — The `CodePage<C, Mib>` interface is unchanged.** The virtual
  signatures `Encode(const CodePoint&, C*& space, size_t& available)` and
  `Decode(const C*& chars, size_t& available)` are the contract every codec
  implements. No stateful or streaming interface is added (follows CP-1).
  Unmapped code points return `false` from `Encode` (existing behaviour);
  truncated/invalid input returns the existing sentinel from `Decode`.
- **CP-6 — Tables are generator-produced and committed with provenance.** A
  `tools/codepage-tables/` generator (mirroring `tools/ucd-tables/gen_ucd_tables.py`)
  emits one table per codec; each generated table carries a provenance header
  (source, licence, retrieval date). No table is committed without a licence
  check.
- **CP-7 — Work is divided by family, each family an independently delegable
  and independently testable task** (section 6). Foundation (Task 0) is done
  first and is not delegated; it fixes the pattern every later task follows.
- **CP-8 — Validation is per-codec round-trip plus registry coverage**
  (section 7). Green = `[OK](n/n)` and exit 0, run from the test executable's
  own build directory; ctest is not used.

---

## 2. Triage by encoding structure

Problem 3 (interface fit) is resolved by classifying entries into four classes
plus a skip set. The class is a property of the *encoding structure*, so one
classification covers every entry without per-entry analysis.

| Class | Structure | Fits `CodePage<C, Mib>`? | Representative members |
|---|---|---|---|
| **S** | Stateless single-byte 8-bit (byte ↔ code point) | Yes, as-is | ISO-8859-2/4/5/6/7/8/9/10/13/14/15/16, windows-874, windows-1250…1258, KOI8-R (2084), KOI8-U (2088), TIS-620 (2259), macintosh (2027), PTCP154 (2103), VISCII (2082), DEC-MCS (2008), T.61-7bit (75), T.61-8bit (76), JIS X 0201 (15) |
| **U** | Unicode transform, fixed code unit | Yes | UCS-2 (1000), UCS-4 (1001), UTF-16BE (1013), UTF-16LE (1014), UTF-32BE (1018), UTF-32LE (1019), CESU-8 (1016), UTF-7 (1012)*, UTF-7-IMAP (1021)* |
| **D** | Self-synchronizing multi-byte (DBCS / variable) | Yes | Shift_JIS (17), Windows-31J (2024), EUC-JP (18), EUC-KR (38), KS C 5601-1987 (36), GB 2312-80 (57) / GB2312 (2025), GBK (113), GB18030 (114), Big5 (2026), Big5-HKSCS (2101), JIS X 0212-1990 (98) |
| **X** | Stateful across the stream (escape / compression) | **No — excluded (CP-1)** | ISO-2022-JP (39), ISO-2022-JP-2 (40), ISO-2022-KR (37), ISO-2022-CN (104), ISO-2022-CN-EXT (105), JIS_Encoding (16), HZ-GB-2312 (2085), CP50220 (2260), KOI7-switched (2105), SCSU (1011), BOCU-1 (1020) |
| **N** | Not a codec / degenerate | Skip | MNEMONIC (2080), MNEM (2081), UNKNOWN-8BIT (2079), INVARIANT (29), NAPLPS/ANSI_X3.110 (74), videotex-suppl (59), BS_viewdata (50), ISO_10367-box (96), ISO-11548-1 (118) |

\* UTF-7 / UTF-7-IMAP are Class U **with the CP-3 restriction**; they are stateless
but one-code-point-per-sequence.

**Fit reasoning, per class:**

- **S** is a total or partial byte→code-point map; `Encode`/`Decode` are table
  lookups. Some single-byte sets are non-injective (several bytes map to one code
  point); `Decode` uses first-match and the asymmetry is documented, not an error.
- **U** is fixed-unit; endianness variants are separate Mibs. UTF-16BE/LE and
  UTF-32BE/LE behind `char16_t`/`char32_t` do the byte swap internally. CESU-8
  decodes surrogate pairs encoded as UTF-8. UTF-7 is stateless but carries CP-3.
- **D** is self-synchronizing: lead/trail byte ranges are disjoint enough that a
  decoder at a character boundary can consume the whole sequence from `available`
  without prior state — the same shape as the existing DBCS-free codecs but
  variable-width. GB18030's 1/2/4-byte sequences decode statelessly via range
  checks against `available`. This is why D fits while X does not.
- **X** carries designation or compression state that persists across calls and
  is **not derivable from the current byte** (ISO-2022 G0/G1/G2/G3 designation;
  SCSU/BOCU-1 compression state). `Decode(const C*& chars, size_t& available)`
  has nowhere to put that state, and registry instances are shared singletons, so
  per-instance state would be both wrong and racy. Excluded per CP-1.
- **N** are not character encodings (mnemonics, identity, invariant placeholder,
  graphics/videotex code sets). Skipped.

The definitive per-entry class and module assignment is produced by Task 0
(section 6) as a committed table; the counts above are approximate.

---

## 3. Module topology

### `qor_codec` (exists — modern codecs)

`src/qor/essentials/text/codec/`, target `qor_codec`, compile definition
`QOR_CODEC`, links `qor_module qor_host qor_reporting`. Owns the `Mib` vocabulary
(CP-4), the `CodePage`/`CodePageBase`/`AbstractCharacterCodec` interfaces, the
registry (`TheCodePageRegistry`, Mib-keyed with name/alias/MIME indexes), and the
modern codecs. Registration is via file-static `CodePageRegEntry<C, Mib>` objects
in `ThisModule()` (`qor_codec.cpp:27-35`).

### `qor_extracodecs` (new — legacy codecs, optional link)

- Location: `src/qor/essentials/text/extracodecs/` (sibling of `codec/`).
- Target `qor_extracodecs`, compile definition `QOR_EXTRACODECS`, links
  `qor_module qor_host qor_reporting qor_codec` (needs `Mib`, `CodePage`,
  `CodePoint`, `CodePageRegEntry`, `TheCodePageRegistry` from `qor_codec`).
- Own `ThisModule()` plus file-static `CodePageRegEntry<C, Mib>` objects that
  register the legacy codecs into the shared registry.
- **Optional-link semantics (CP-2):** the registrations are static initialisers in
  a shared library, so they run when `qor_extracodecs` is linked/loaded. A
  consumer that links it gets the legacy codecs registered; a consumer that does
  not sees those Mib values present in the enum but unregistered
  (`GetCodePage(Mib)` returns an empty `AnyObject`). This is exactly the
  "explicitly required by consumers" behaviour requested. Document it in the
  module's `purpose.md` and in the registry contract doc.
- Requires `purpose.md` (rule of 7 / new-folder rule).

---

## 4. Table sourcing (Problem 2)

Follow the repo's existing generator pattern (`tools/ucd-tables/gen_ucd_tables.py`
→ committed generated tables). Build `tools/codepage-tables/` with a per-family
source and a generator emitting one table header per codec under
`src/qor/essentials/text/codec/codepages/tables/` (generated, committed, with a
provenance header: source, licence, retrieval date).

- **One source up front (spike, one session):** the WHATWG Encoding Standard
  tables (machine-readable via the `encoding-indexes` JSON repo) authoritatively
  cover windows-125x/874, ISO-8859-2/4/5/6/7/8/10/13/14/15/16, KOI8-R/U,
  macintosh, Shift_JIS and GB18030 — roughly 30 of the highest-value modern
  entries from a single licence check. Do this **before** Task 1 so the generator
  and provenance format are proven on real data.
- **Per-family sourcing deferred into each task** (not done up front):
  - **CJK (Task 3):** JIS X 0208/0213 from Japan's official distribution / the
    `jiscnvert` tables; KS X 1001 from Korean sources; GB2312/GBK/Big5/Big5-HKSCS
    from public standard tables; EUC-JP/EUC-KR derived from the JIS/KS tables with
    EUC framing. Each CJK codec gets its own definitive source and licence check.
  - **IBM legacy (Task 4):** IBM published code-page tables / Unicode EBCDIC
    mappings / the Wikipedia "Code page" articles.
  - **Obsolete ISO-IR (Task 4):** the ISO-IR registry / RFC 1345.
- **Licence gate:** no derived table is committed without a licence check recorded
  in the provenance header. This is a hard gate (CP-6).

---

## 5. Per-codec deliverable

Every codec task produces the same uniform set:

1. `codepages/<name>.h` + `<name>.cpp` (class `…CodePage : public CodePage<C, Mib>`,
   `charset_of<Mib>` specialization, `qor_pp_module_interface(QOR_CODEC)` or
   `QOR_EXTRACODECS`), with a `// doc:` line to the mirrored contract doc.
2. CMakeLists entry in the owning module.
3. `CodePageRegEntry<C, Mib>` registration in the owning module's `ThisModule()`.
4. Named `LocalString<…>` typedef in `src/qor/essentials/text/strings/strings.h`
   (the "Add types for additional code page support here" block, `strings.h:35`).
5. Contract doc under `docs/src/qor/essentials/text/codec/codepages/<name>.md`.
6. Round-trip + registry test (section 7).

---

## 6. Work division (Problem 1)

Divide by family. Each family is independently delegable and independently
testable. Foundation first, not delegated.

- **Task 0 — Foundation (do first, not delegated).** Produces:
  - The definitive triage table: every in-scope IANA entry → class (S/U/D) and
    module (`qor_codec` / `qor_extracodecs`), with MIB, MIME name and aliases.
    This fixes the ≈60 modern / ≈40 legacy split and the Class X / N exclusions.
  - `Mib` enum extension in `codepagebase.h` to the complete in-scope IANA list
    (CP-4).
  - `tools/codepage-tables/` generator skeleton + provenance-header format.
  - Exemplar codecs proving the pattern, one per class: a Class S single-byte
    (suggest ISO-8859-15), a Class U endianness variant (suggest UTF-16LE), a
    Class D DBCS (suggest EUC-KR), and UTF-7 with the CP-3 restriction.
  - Round-trip + registry test harness (section 7) and the `LocalString` typedef
    pattern documented.
- **Task 1 — `qor_codec`, modern single-byte (Class S) — 22 of 28 complete.**
  Implemented: ISO-8859-5/6/7/8/9/10/13/14/16 (Family A, Unicode MAPPINGS),
  windows-1250…1258/874 (Family B, WHATWG encoding-indexes), KOI8-R/U and
  macintosh (Family C, WHATWG). Generator-driven, near-mechanical, highest
  practical value.
- **Task 1b — `qor_codec`, remaining Class S codecs — 6 codecs, deferred.**
  TIS-620, VISCII, PTCP154, DEC-MCS, T.61-7bit, T.61-8bit. These require
  separate character mapping sources not covered by Unicode MAPPINGS or
  WHATWG encoding-indexes. Sourcing: Thai Industrial Standard (TIS-620),
  Vietnamese standard (VISCII), Russian GOST (PTCP154), DEC Multi-Character
  Set (DEC-MCS), ITU-T T.61 (7-bit and 8-bit variants). Each needs its own
  licence check (CP-6) before table generation. Deferred as a separate task
  because the sourcing effort is non-trivial and the remaining codecs are
  lower-priority than the completed 22.
- **Task 2 — `qor_codec`, Unicode transforms (Class U).** UTF-7 + UTF-7-IMAP
  (CP-3), UCS-2/UCS-4, UTF-16BE/LE, UTF-32BE/LE, CESU-8.
- **Task 3 — `qor_codec`, CJK DBCS (Class D).** Shift_JIS, Windows-31J, EUC-JP,
  EUC-KR, KS C 5601-1987, GB2312, GBK, GB18030, Big5, Big5-HKSCS, JIS X 0212.
  The hard part; run after the pattern is proven. Per-codec table sourcing.
- **Task 4 — `qor_extracodecs`, legacy (Class S/U/D legacy).** IBM EBCDIC/PC/DOS
  family + obsolete ISO-IR national/graphics sets + publishing/DTP sets. New
  module, optional link. Deferrable and schedulable independently of Tasks 1–3.

Sequencing: Task 0 → source spike → Tasks 1/2/3 (parallelisable across families
once Task 0 fixes the pattern) → Task 4 (independent). Task 1b (remaining 6
Class S codecs) is deferred and can be scheduled independently once sourcing
effort is allocated. Delegation boundary = one family per delegated task; the
shared generator and the triage table are the contract that keeps delegated work
consistent.

---

## 7. Validation

- **Per-codec round-trip:** for every code point in the codec's mapped domain,
  `Encode` then `Decode` returns the original. For every byte value in the domain,
  `Decode` then `Encode` returns the original **where the map is injective**; for
  non-injective sets the asymmetry (first-match) is asserted, not required to
  round-trip.
- **Registry coverage:** every in-scope Mib resolves via `GetCodePage(Mib)`,
  `GetCodePageByName`, `GetCodePageByMIME` and `GetCodePageByAlias`. For
  `qor_extracodecs`, assert the optional-link semantics: registered when the
  module is linked, empty `AnyObject` when it is not.
- **Golden vectors:** a few known-good strings per codec taken from the source of
  truth (RFC 2152 examples for UTF-7; JIS/KS/GB standard examples for CJK;
  WHATWG/IBM tables for single-byte).
- **Test placement:** `test/text/codec/` mirroring `src/`, file names
  `test_<thing>.cpp`, camelCase cases, registered in the owning test CMakeLists
  (no ctest). Green = `[OK](n/n)` and exit 0, run from the executable's own build
  directory.

---

## 8. Risks and open items

- **Licence/provenance of derived tables** (especially CJK and IBM) — hard gate
  CP-6; resolve before committing any table.
- **Non-injective single-byte sets** — `Decode` first-match policy must be
  documented per codec, not silently assumed.
- **UTF-7 multi-code-point sequences** (CP-3) — qor encoder emits one per
  sequence; decoding a grouping encoder's multi-code-point sequences is a
  documented limitation, not a statefulness problem.
- **GB18030 4-byte sequences** — rely on `available` length checks; test truncated
  input returns the sentinel.
- **Endianness behind `char16_t`/`char32_t`** — UTF-16BE/LE and UTF-32BE/LE swap
  bytes internally; the `C` type stays the code unit, not the octet.
- **`Mib` enum bloat** — all in-scope IANA values live in one enum in `qor_codec`;
  accepted as a typed key (CP-4). Presence in the enum ≠ registration (CP-2).
- **Non-total maps** — single-byte and DBCS sets that do not cover all of Unicode
  return `false` from `Encode` for unmapped code points (existing behaviour, CP-5).
- **Definitive counts** — the ≈60/≈40 split and the exact Class X/N membership are
  finalised by the Task 0 triage table; the numbers in this plan are approximate.
- **Task 1b sourcing** — the remaining 6 Class S codecs (TIS-620, VISCII, PTCP154,
  DEC-MCS, T.61-7bit, T.61-8bit) require character mapping sources not covered by
  Unicode MAPPINGS or WHATWG encoding-indexes. Each needs its own licence check
  (CP-6) before table generation. Deferred as a separate task due to the non-trivial
  sourcing effort.