# Task 1b Implementation Plan — remaining Class S codecs (`qor_codec`)

Date: 23 Dec 2026
Status: **Scope confirmed — TIS-620, PTCP154, VISCII, DEC-MCS in scope (4 codecs);
T.61-7bit/8bit deferred. DEC-MCS licence confirmed acceptable, subject to a
do-not-commit-the-raw-file constraint.**
Supersedes the Task 1b row in `docs/codecs_plan.md` for implementation purposes.
Follows the Task 0 / Task 1 pattern already proven in-tree (exemplar codecs,
generator-driven tables, `CodePage<C, Mib>` interface unchanged per CP-5).

Task 1b is the six Class S codecs that Task 1 (22 of 28) did not cover because
their character mappings are not in the Unicode MAPPINGS or WHATWG
encoding-indexes sources: **TIS-620, VISCII, PTCP154, DEC-MCS, T.61-7bit,
T.61-8bit**. Each needs its own definitive mapping source and a recorded licence
check (CP-6) before any table is generated.

The `Mib` enum already carries all six values
(`codepagebase.h`: `ISO102T617bit`=75, `ISO103T618bit`=76, `DECMCS`=2008,
`VISCII`=2082, `PTCP154`=2103, `TIS620`=2259), so no enum change is required —
Task 1b only implements and registers the codecs.

---

## 1. The six codecs (IANA registry facts)

From `tools/codepage-tables/data/character-sets-1.csv` (IANA Character Sets
registry, CC0 1.0 per the IANA/IETF joint statement of 2021-11-10):

| Codec | MIB | MIME name | Aliases | IANA source / reference |
|---|---|---|---|---|
| T.61-7bit | 75 | *(none preferred)* | `iso-ir-102`, `csISO102T617bit` | ISO-IR; RFC 1345 |
| T.61-8bit | 76 | *(none preferred)* | `T.61`, `iso-ir-103`, `csISO103T618bit` | ISO-IR; RFC 1345 |
| DEC-MCS | 2008 | *(none preferred)* | `dec`, `csDECMCS` | VAX/VMS User's Manual AI-Y517A-TE; RFC 1345 |
| VISCII | 2082 | *(none preferred)* | `csVISCII` | RFC 1456 |
| PTCP154 | 2103 | *(none preferred)* | `csPTCP154`, `PT154`, `CP154`, `Cyrillic-Asian` | IANA charset-reg (A. Uskov) |
| TIS-620 | 2259 | *(none preferred)* | `csTIS620`, `ISO-8859-11` | Thai Industrial Standards Institute (TISI) |

None of the six has a preferred MIME name in the IANA registry; the codec's
`MIMEName` passed to `CodePage(...)` should be the IANA preferred name where one
exists, otherwise the codec's own name (matching the Task 1 convention of
passing the IANA name as both name and MIME name).

---

## 2. Sourcing and licence analysis (the CP-6 gate)

The gate (CP-6): **no derived table is committed without a recorded licence
check.** Task 1 used two permissive sources — Unicode MAPPINGS (Unicode License
v3, OSI-approved, MIT-like) and WHATWG encoding-indexes (CC-BY). Task 1b sources
are assessed below against the same bar, with the user's scope decisions baked in.

### 2.1 TIS-620 (MIB 2259) — ✅ INCLUDE

- **Source:** Unicode Consortium mapping table
  `https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-11.TXT`
  (ISO/IEC 8859-11:2001 → Unicode).
- **Relationship:** ISO/IEC 8859-11 is *identical to TIS 620-2533 plus the 0xA0
  NO-BREAK SPACE*. TIS-620 therefore equals the 8859-11 table with the **0xA0
  entry removed**. Documented by Unicode (the 8859-11.TXT header), the Wikipedia
  article "Thai Industrial Standard 620-2533", and corroborated by third-party
  TIS-620 implementations that cite 8859-11.TXT as their mapping reference and
  drop 0xA0.
- **Licence:** Unicode License v3 (OSI-approved, free and open source, based on
  the MIT licence; expressly covers Data Files). Compatible with BSL-1.0 and the
  CP-6 gate.
- **Unassigned ranges:** TIS-620 leaves 0x80–0x9F, 0xDB–0xDE and 0xFC–0xFF
  unassigned. The IANA-registered TIS-620 supplements C0/C1 controls from
  ISO/IEC 6429; whether 0x80–0x9F maps to U+0080–U+009F (per the 8859-11 table)
  or is left unmapped is a per-codec detail to confirm against the source file
  when generating.
- **Verdict: INCLUDE.** Definitive, machine-readable, permissive source.

### 2.2 PTCP154 (MIB 2103) — ✅ INCLUDE

- **Source:** IANA Character Set Registration page
  `https://www.iana.org/assignments/charset-reg/PTCP154`, which carries the full
  "ISO 10646 equivalency table" in Format A (byte → Unicode, three tab-separated
  columns, entries in Paratype CP154 order).
- **Licence:** IANA Protocol Registries are dedicated to **CC0 1.0 (public
  domain)** by the IANA/IETF joint statement of 2021-11-10
  (`https://www.iana.org/help/licensing-terms`). The charset-reg page is linked
  under `iana.org/assignments/`, so it is covered. CC0 is fully compatible with
  the CP-6 gate.
- **Caveat:** the registration record attributes the table to Alexander Uskov and
  notes it is "based on CP1251 with added asian cyrillic symbols". IANA's CC0
  dedication covers rights IANA owns; a byte→Unicode mapping is factual data
  (generally not copyrightable), and IANA presents the table as registry data.
  Record the Uskov attribution in the provenance header as a courtesy note.
- **Verdict: INCLUDE** (IANA CC0), with the Uskov attribution noted in the
  provenance header.

### 2.3 VISCII (MIB 2082) — ✅ INCLUDE, DERIVE FROM RFC 1456

- **Normative spec:** RFC 1456 (May 1993), "Conventions for Encoding the
  Vietnamese Language: VISCII and VIQR" — defines the VISCII 1.1 8-bit encoding.
  RFC 1456's Table 1 gives the byte → VIQR-mnemonic mapping; the VIQR section of
  the same RFC defines what each mnemonic means (base character + diacritic).
- **Derivation (user decision):** derive the byte→Unicode table **from RFC 1456
  alone**: byte → VIQR mnemonic (Table 1) → Vietnamese character (VIQR spec) →
  Unicode code point (standard). RFC 1456 is an IETF informational RFC with
  unlimited distribution. **The GPLv2 Viet-Std `tabviscii[256]` table
  (`https://vietstd.sourceforge.net/document/unicode.html`) may be used only to
  verify the derived result — no information may be taken from it that is not
  already present in RFC 1456.**
- **Licence:** the committed table is derived solely from RFC 1456 (factual
  byte→Unicode mapping, attribution recorded). The GPLv2 Viet-Std table is
  verification-only and contributes nothing to the committed artefact. Passes
  CP-6.
- **Verdict: INCLUDE.** The derivation is manual (mnemonic → character →
  Unicode) but bounded; the sub-agent must cross-check the result against the
  Viet-Std table without importing from it.

### 2.4 DEC-MCS (MIB 2008) — ✅ INCLUDE (source supplied by user)

- **Source (user-supplied):** Wayback capture of the NMSU `csets` DEC-MCS table —
  `https://web.archive.org/web/20170218235457/https://www.math.nmsu.edu/~mleisher/Software/csets/DECMCS.TXT`.
  Content: "DEC Multinational Character Set (1987) to Unicode", Format A (byte →
  Unicode, three tab-separated columns), John Cowan, 07 July 1999, Unicode
  version 2.1.
- **Coverage:** 0x20–0x7E (printable ASCII) and 0xA0–0xFD (upper half). Not
  listed: 0x00–0x1F (C0 controls), 0x7F (DEL), 0x80–0x9F (C1 controls). Holes in
  the upper half: 0xA4, 0xA6, 0xAC, 0xAD, 0xAE, 0xB4, 0xB8, 0xBE, 0xD0, 0xDE,
  0xF0, 0xFE, 0xFF. Notable differences from ISO 8859-1: 0xD7→U+0152 (Œ),
  0xDD→U+0178 (Ÿ), 0xF7→U+0153 (œ), and 0xA8→U+00A4 (currency sign) with 0xA4
  left as a hole.
- **Licence (CP-6):** the file carries the **old Unicode terms (1991–1999)**:
  "Copyright (c) 1991-1999 Unicode, Inc. All Rights reserved." It grants "the
  right to make copies in any form for internal distribution and to freely use
  the information supplied in the creation of products supporting Unicode," but
  "specifically excludes the right to re-distribute this file directly to third
  parties." **User confirmed (23 Dec 2026): acceptable.** The mapping data may be
  used freely; the derived `tables/decmcs.h` is a new file (a product built from
  the information), so the exclusion does not apply to it.
- **Hard constraint (user):** **do NOT commit a copy of the raw `DECMCS.TXT`
  file anywhere in this workspace** — that would be redistribution, which the
  licence excludes. Only the *derived* table is committed. This deviates from the
  Task 1 pattern, where raw source data files are committed under
  `tools/codepage-tables/data/`; for DEC-MCS the raw file must stay out of the
  repo. The generator obtains the mapping transiently (fetch at generation time)
  and commits only `tables/decmcs.h`.
- **Verdict: INCLUDE** — licence confirmed acceptable, subject to the
  do-not-commit-the-raw-file constraint.

### 2.5 T.61-7bit (MIB 75) and T.61-8bit (MIB 76) — ❌ DEFER (user-confirmed)

These two are **deferred out of the 1b scope** (user decision), recorded as a
known, deliberate gap like CP-1's Class X exclusions.

- **What they are:** the ITU-T T.61 teletex character sets — ISO-IR-102
  (T.61-7bit, "Teletex Primary Set of Graphic Characters") and ISO-IR-103
  (T.61-8bit, "Teletex Supplementary Set"). Each is a **94-character graphic set**
  designed to be designated via escape sequences (ISO-2022 style), **not** a
  standalone single-byte 8-bit encoding.
- **Interface fit:** they do not fit the `CodePage<C, Mib>` single-byte pattern
  cleanly. T.61-7bit is a 7-bit set (graphic characters at 0x20–0x7F); the
  0x80–0xFF range is ill-defined. T.61-8bit is the supplementary set plus C1
  controls. Neither is a total byte→code-point map over 0x00–0xFF.
- **Standard status:** ITU-T T.61 is **Withdrawn**.
- **Mapping source / licence:** the byte→character mapping is given as mnemonics
  in RFC 1345, not Unicode code points. The actual character definitions live in
  the ITU-T T.61 recommendation and the ISO-IR-102/103 PDFs published by
  IPSJ/ITSCJ (Japan), under ITU/IPSJ copyright — **not an open licence**, so a
  derived table would not pass CP-6.
- **Verdict: DEFER.** Revisit only if a permissive machine-readable source
  appears.

---

## 3. Implementation scope for 1b

| Codec | Verdict | Rationale |
|---|---|---|
| TIS-620 | **INCLUDE** | Unicode 8859-11 source, Unicode License v3 |
| PTCP154 | **INCLUDE** | IANA charset-reg table, CC0 (Uskov attribution noted) |
| VISCII | **INCLUDE** | derive byte→Unicode from RFC 1456; GPLv2 Viet-Std table for verification only |
| DEC-MCS | **INCLUDE** | user-supplied NMSU DECMCS.TXT (old Unicode terms; information grant; re-distribution caveat flagged) |
| T.61-7bit | **DEFER** | 94-char set, withdrawn, ITU copyright, mnemonics (user-confirmed) |
| T.61-8bit | **DEFER** | same (user-confirmed) |

Confirmed 1b implementation set: **TIS-620, PTCP154, VISCII, DEC-MCS** (4 codecs
ready). T.61-7bit/8bit are deferred.

---

## 4. Per-codec deliverable pattern (unchanged from Task 0 / Task 1)

Every included codec produces the same uniform set (section 5 of
`docs/codecs_plan.md`), instantiated for `qor_codec` (`QOR_CODEC`):

1. `codepages/<name>.h` + `<name>.cpp` — class `…CodePage : public CodePage<char8_t, Mib::…>`,
   `charset_of<Mib::…>` specialization, `qor_pp_module_interface(QOR_CODEC)`,
   `// doc:` line to the mirrored contract doc.
2. CMakeLists entry in `src/qor/essentials/text/codec/CMakeLists.txt`.
3. `CodePageRegEntry<char8_t, Mib::…>` registration in `qor_codec.cpp`'s
   `ThisModule()` (file-static instance + reg entry).
4. Named `LocalString<char8_t, Mib::…>` typedef in
   `src/qor/essentials/text/strings/strings.h` (the "Add types for additional
   code page support here" block).
5. `#include "codepages/<name>.h"` in `codepages.h`.
6. Contract doc under `docs/src/qor/essentials/text/codec/codepages/<name>.md`.
7. Round-trip + registry test under `test/text/codec/test_<name>codepage.cpp`,
   registered in the owning test CMakeLists.
8. Generated table under `codepages/tables/<name>.h` with a provenance header
   (source, licence, retrieval date) per CP-6.

All four included codecs are Class S single-byte over `char8_t`, so
`Encode`/`Decode` are table lookups exactly like the Task 1 windows-874 /
KOI8-R exemplars (`codepages/windows874.cpp`): a `byteToCodePoint` table for
`Decode` and a `codePointToChar` map built from it for `Encode`, one unit per
code point, `false` from `Encode` for unmapped code points, sentinel `0xFFFD`
from `Decode` with no input.

---

## 5. Generator extension (`tools/codepage-tables/`)

Task 1's generators (`gen_task1_family_a.py`, `gen_task1_family_bc.py`,
`gen_codepage_tables.py`) parse WHATWG index files and Unicode MAPPINGS. Task 1b
needs a new generator (e.g. `gen_task1b_codecs.py`) handling the different source
formats:

- **TIS-620:** parse the Unicode 8859-11 Format-A table, drop the 0xA0 entry,
  emit `tables/tis620.h` (`tis620ByteToCodePoint`, `std::array<uint32_t, 0x100>`).
  Provenance: Unicode 8859-11.TXT source + Unicode License v3 + retrieval date.
- **PTCP154:** parse the IANA charset-reg Format-A equivalency table,
  emit `tables/ptcp154.h` (`ptcp154ByteToCodePoint`). Provenance: IANA
  charset-reg/PTCP154 source + CC0 1.0 + retrieval date + Uskov attribution note.
- **VISCII:** the table is **hand-derived from RFC 1456** (byte → VIQR mnemonic →
  Vietnamese character → Unicode), not parsed from a machine-readable index. The
  generator emits `tables/viscii.h` from the derived mapping; the provenance
  header records RFC 1456 as the source and notes the Viet-Std table was used for
  verification only. Cross-check the derived table against the Viet-Std
  `tabviscii[256]` values without importing from them.
- **DEC-MCS:** fetch the user-supplied NMSU DECMCS.TXT **transiently at generation
  time** (do NOT commit the raw file — see the §2.4 hard constraint), parse its
  Format-A table, fill the C0 controls (0x00–0x1F → U+0000–U+001F), DEL
  (0x7F → U+007F) and the C1 range (0x80–0x9F) per the standard convention, leave
  the upper-half holes unmapped, emit `tables/decmcs.h` (`decmcsByteToCodePoint`).
  Provenance: NMSU DECMCS.TXT source URL (Wayback capture) + old Unicode terms
  (information grant) + retrieval date + a note that the raw file is deliberately
  not committed (redistribution excluded by the licence).

Each generated table carries the same provenance-header shape already used by
Task 1 (`// Source: …, retrieved <date>.` / `// Licence: … - check recorded
<date> (CP-6 gate).`). The generator emits the table, header, cpp, test and doc
in one pass, mirroring `gen_task1_family_bc.py`.

---

## 6. Delegation strategy (sequential, one sub-agent per codec)

Per the standing instruction, **parallel sub-agents thrash the cache here**, so
the work is delegated **one codec at a time, sequentially**. The shared generator
and the Task 0 triage table are the contract that keeps delegated work
consistent (CP-7).

Order (scope confirmed):

1. **TIS-620** — one sub-agent: source table, generator entry, codec files,
   registration, LocalString typedef, contract doc, test. Verify round-trip.
2. **PTCP154** — one sub-agent: same deliverable set. Verify round-trip.
3. **VISCII** — one sub-agent: hand-derive the byte→Unicode table from RFC 1456,
   cross-check against the Viet-Std table (verification only), then the standard
   deliverable set. Verify round-trip.
4. **DEC-MCS** — one sub-agent: parse the supplied DECMCS.TXT, fill C0/DEL/C1,
   record the licence check (old Unicode terms + caveat), then the standard
   deliverable set. Verify round-trip.

Each sub-agent is given: the codec's IANA facts (section 1), its source and
licence (section 2), the deliverable pattern (section 4), the generator approach
(section 5), and the validation contract (section 7). The sub-agent must not
commit a table without recording the licence check in the provenance header. For
VISCII, the sub-agent must derive solely from RFC 1456 and use the GPLv2 Viet-Std
table only to check its work. For DEC-MCS, the sub-agent must record the old
Unicode terms and the re-distribution caveat in the provenance header.

---

## 7. Validation (CP-8)

Per-codec, per `docs/codecs_plan.md` section 7:

- **Round-trip:** for every byte in the mapped domain, `Decode` then `Encode`
  returns the original where the map is injective; for non-injective sets the
  first-match asymmetry is asserted, not required to round-trip. TIS-620,
  PTCP154, VISCII and DEC-MCS are injective over their mapped ranges, so full
  byte round-trip is expected.
- **Registry coverage:** every in-scope Mib resolves via `GetCodePage(Mib)`,
  `GetCodePageByName`, `GetCodePageByMIME` and `GetCodePageByAlias` (the
  `codepage_harness::RegistryResolves` helper).
- **Golden vectors:** a few known-good strings per codec from the source of truth
  (a Thai string for TIS-620, a Cyrillic string for PTCP154, a Vietnamese string
  for VISCII, a Western-European string for DEC-MCS).
- **Test placement:** `test/text/codec/test_<name>codepage.cpp`, camelCase cases,
  registered in the owning test CMakeLists (no ctest). Green = `[OK](n/n)` and
  exit 0, run from the executable's own build directory.

---

## 8. Risks and open items

- **DEC-MCS raw-file constraint (settled):** licence confirmed acceptable
  (23 Dec 2026). The mapping data is free to use, but **the raw `DECMCS.TXT` must
  never be committed** in this workspace — committing it would be redistribution,
  which the old Unicode terms exclude. Only the derived `tables/decmcs.h` is
  committed; the generator fetches the source transiently. Enforce this in the
  generator and in code review (no `tools/codepage-tables/data/decmcs*.txt`).
- **DEC-MCS C1 range:** the source omits 0x80–0x9F; confirm the C1 control
  handling (map to U+0080–U+009F, reserved positions unmapped) when generating.
- **VISCII derivation fidelity:** the hand-derived table must match RFC 1456;
  the Viet-Std cross-check is a safety net, not a source. Any divergence between
  the derived table and the Viet-Std values must be resolved in favour of RFC
  1456.
- **TIS-620 0x80–0x9F / 0xDB–0xDE / 0xFC–0xFF:** confirm against the 8859-11.TXT
  source whether the C1 range is mapped or left unmapped when generating.
- **PTCP154 Uskov attribution:** record in the provenance header; factual mapping,
  CC0 registry.
- **Non-injective sets:** document the first-match `Decode` policy per codec
  (none of the included codecs is expected to be non-injective, but assert it).
- **`Mib` enum:** already complete for all six; no enum change needed.
- **T.61 deferral:** recorded as a deliberate gap; revisit only if a permissive
  machine-readable source appears.
- **Sequential delegation:** never fan out parallel sub-agents for these codecs.