# Task 3 Implementation Plan — CJK / multi-byte codecs (Class D, `qor_codec`)

Date: 24 Dec 2026
Status: **Ready to execute.** Scope confirmed: **11 codecs INCLUDE, 2 DEFER**
(MIB 98 JIS X 0212-1990 — structural gap; MIB 2101 Big5-HKSCS — licence gap).
Refines the Task 3 row in `docs/codecs_plan.md` §6 for implementation purposes,
using the committed triage table (`docs/codecs_triage.md`) as the definitive
scope. Every mapping source below was checked this session (existence, format,
licence); the CP-6 licence gate is recorded per source. Follows the Task 0 /
Task 1 / Task 1b / Task 2 pattern already proven in-tree; the `CodePage<C, Mib>`
interface is unchanged per CP-5.

Execution model (standing instruction): **a single sub-agent, one codec at a
time, sequentially** (Task 1b §6 precedent — parallel sub-agents thrash the
cache here). Each codec lands the full deliverable set (§7) and passes its
tests (§8) before the next begins.

Three things differ from the parent plan's Task 3 row:

1. **The scope is 13 Mibs, not 11.** The parent plan §6 lists 11 codecs; the
   committed triage additionally assigns Extended_UNIX_Code_Fixed_Width_for_
   Japanese (MIB 19, flagged-row decision `docs/codecs_triage.md:29`) and VIQR
   (MIB 2083, flagged-row decision `docs/codecs_triage.md:39`) to Task 3.
   EUC-KR (MIB 38) is already implemented and registered (Task 0 exemplar), so
   Task 3 implements the **remaining 12** qor_codec Class D Mibs — of which 11
   are included and 2 of the 13 are deferred (§3).
2. **Two deferrals.** Per the user's scope rule (defer any codec whose mapping
   data cannot be found or whose licence prevents use, recorded as a known
   deliberate gap like Class X / CP-1 and T.61 / Task 1b §2.5): MIB 98 has **no
   standalone byte encoding** (§3.11) and MIB 2101 has **no openly-licensed
   mapping source** (§3.12).
3. **Framing, not just tables.** Several Class D codecs are not direct table
   lookups: EUC-JP and the fixed-width variant are **derived** from JIS tables
   with EUC framing (parent plan §4 sanctions this), GB2312 is derived from
   CP936, and VIQR is hand-derived from RFC 1456 (the committed VISCII
   precedent). The derived framings are pinned by golden vectors before any
   table is committed (§4.4).

The `Mib` enum already carries all thirteen values (`codepagebase.h`:
`ShiftJIS`=17, `EUCPkdFmtJapanese`=18, `EUCFixWidJapanese`=19 — implicit in the
4…106 chain `:30-32`; `KSC56011987`=36 `:49`; `ISO58GB231280`=57 `:70`;
`ISO159JISX02121990`=98 `:111`; `GBK`=113 `:127`; `GB18030`=114 `:128`;
`Windows31J`=2024 `:174`; `GB2312`=2025 `:175`; `Big5`=2026 `:176`;
`VIQR`=2083 `:230`; `Big5HKSCS`=2101 `:247`). **No enum change is required.**
The two deferred Mibs stay present-but-unregistered (CP-2/CP-4: enum presence
does not imply registration).

---

## 1. Current state — the Class D exemplar and the registration count

Verified inventory (`qor_codec.cpp`, `codepages/`):

- **51 codecs registered** (`qor_codec.cpp:17-67` instances, `:69-119`
  registrations). Tasks 0/1/1b/2 complete. After Task 3: **62**.
- **EUC-KR (MIB 38)** is the committed Class D exemplar (Task 0):
  - `codepages/tables/euckr.h` — generated from Unicode KSX1001.TXT
    (committed at `tools/codepage-tables/data/KSX1001.TXT`); coordinate →
    code-point table (`euckrKsCoordinateMin` 0x2121, `euckrKsCoordinateCount`
    0x5C5E); provenance header per CP-6.
  - `codepages/euckr.cpp` — derives the EUC bytes as `coordinate + 0x8080`;
    `ReplacementCodePoint` 0xFFFD; aliases `{"csEUCKR"}`; ctor
    `CodePage("EUC-KR", "EUC-KR", aliases, 1)`.
  - This is the pattern every table-driven D codec follows (§4.1, §5).
- **Test harness**: `test/text/codec/codepage_harness.h` — `EncodeCodePoint` /
  `DecodeUnits` / `RegistryResolves`; `ScratchUnits = 16` (`:22`). The widest
  Task 3 output is a GB18030 4-byte sequence and an EUC-JP 3-byte sequence —
  both well within 16 units. **No harness change needed.**
- `purpose.md:9` currently reads "51 of the ~250 declared Mib pages are
  implemented; MBCS/DBCS codec logic does not exist yet (EUC-KR is a class D
  table codec, not MBCS)." Task 3 refreshes it to 62 and rewrites the MBCS/DBCS
  sentence (§7 item 8).

---

## 2. Scope — the twelve remaining Class D Mibs (committed triage)

From `docs/codecs_triage.md` (rows :67-69, :86, :107, :148, :161-162, :214-216,
:273, :291) and `tools/codepage-tables/data/character-sets-1.csv`:

| MIB | IANA name | Preferred MIME | Aliases | Class | Verdict |
|---|---|---|---|---|---|
| 17 | Shift_JIS | Shift_JIS | `MS_Kanji`, `csShiftJIS` | D | **INCLUDE** (§3.1) |
| 18 | Extended_UNIX_Code_Packed_Format_for_Japanese | EUC-JP | `csEUCPkdFmtJapanese`, `EUC-JP` | D | **INCLUDE** (§3.3) |
| 19 | Extended_UNIX_Code_Fixed_Width_for_Japanese | *(none)* | `csEUCFixWidJapanese` | D | **INCLUDE** (§3.4) |
| 36 | KS_C_5601-1987 | *(none)* | `iso-ir-149`, `KS_C_5601-1989`, `KSC_5601`, `korean`, `csKSC56011987` | D | **INCLUDE** — twin of 38 (§3.5) |
| 57 | GB_2312-80 | *(none)* | `iso-ir-58`, `chinese`, `csISO58GB231280` | D | **INCLUDE** (§3.6) |
| 98 | JIS_X0212-1990 | *(none)* | `x0212`, `iso-ir-159`, `csISO159JISX02121990` | D | **DEFER** (§3.11) |
| 113 | GBK | *(none)* | `CP936`, `MS936`, `windows-936`, `csGBK` | D | **INCLUDE** (§3.7) |
| 114 | GB18030 | *(none)* | `csGB18030` | D | **INCLUDE** (§3.8) |
| 2024 | Windows-31J | *(none)* | `csWindows31J` | D | **INCLUDE** (§3.2) |
| 2025 | GB2312 | GB2312 | `csGB2312` | D | **INCLUDE** — twin of 57 (§3.6) |
| 2026 | Big5 | Big5 | `csBig5` | D | **INCLUDE** (§3.9) |
| 2083 | VIQR | *(none)* | `csVIQR` | D | **INCLUDE** (§3.10) |
| 2101 | Big5-HKSCS | *(none)* | `csBig5HKSCS` | D | **DEFER** (§3.12) |

None of the MIBs without a preferred MIME name passes the IANA **name** as both
`name` and `MIMEName` to `CodePage(...)` (Task 1b §1 convention). Where a
preferred MIME name exists (17, 18, 2025, 2026), it is passed as both. The full
IANA alias list from the CSV is registered per codec; aliases that duplicate the
name/MIME are dropped.

---

## 3. Sourcing and licence analysis (the CP-6 gate)

The gate (CP-6): **no derived table is committed without a recorded licence
check.** Task 1/1b used two permissive source families — Unicode MAPPINGS
(Unicode License v3 / old Unicode terms with notice-retained distribution, both
already accepted in-tree) and WHATWG encoding indexes (CC-BY, already accepted).
Task 3 sources are assessed below against the same bar. All were checked this
session: existence, byte-level format, and licence header text.

### 3.1 Shift_JIS (MIB 17) — ✅ INCLUDE

- **Source:** Unicode Consortium mapping table
  `https://www.unicode.org/Public/MAPPINGS/OBSOLETE/EASTASIA/JIS/SHIFTJIS.TXT`
  (checked: exists, ~164 KB, Format A — Shift-JIS code → Unicode → name, table
  v2.0 2015-12-02).
- **Licence:** Unicode Terms of Use (free use in products supporting Unicode,
  notice retained) — the same licence family as the committed KSX1001.TXT and
  the Task 1 MAPPINGS tables. Passes CP-6.
- **Structure:** lead 0x81–0x9F / 0xE0–0xFC, trail 0x40–0x7E / 0x80–0xFC
  (0x7F never a trail). Self-synchronising at a boundary ✓. Note the DBCS
  quirk: trail bytes below 0x80 include 0x5C (`\`) and 0x7E (`~`) — the lead
  disambiguates; documented in the contract doc, not an error.
- **Caveat (source's own header):** the mappings are "*possible* mappings" and
  may not match every product. Used as-is — the same caveat the committed
  euckr table carries. Recorded in the provenance header.
- **Gap vs Windows-31J:** checked — SHIFTJIS.TXT carries **no** 0xED/0xEF
  extension leads, so it does not cover the Windows-31J extensions. That is
  MIB 2024's job (§3.2). The two codecs are separate tables, not a superset
  relationship at the source level.
- **Verdict: INCLUDE.**

### 3.2 Windows-31J (MIB 2024) — ✅ INCLUDE

- **Source:** Unicode Consortium mapping table
  `https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/WINDOWS/CP932.TXT`
  (checked: exists, ~288 KB, Format A). CP932 is Microsoft's Shift-JIS-family
  code page: Shift-JIS base + NEC/IBM extensions (0xED–0xEE leads, 0xFA–0xFC
  user-defined, etc.).
- **Licence:** Unicode Terms of Use. Passes CP-6.
- **Structure:** same lead/trail shape as Shift_JIS plus the extension ranges;
  the Shift_JIS codec machinery (§5) is reused with the extended table.
- **Verdict: INCLUDE.**

### 3.3 EUC-JP (MIB 18) — ✅ INCLUDE (derived from the JIS tables)

- **Sources (all checked):**
  - `…/EASTASIA/JIS/JIS0208.TXT` — 6879 data lines, **three** hex columns:
    Shift-JIS code, JIS X 0208 coordinate, Unicode (e.g. `0x8140 0x2121 0x3000
    # IDEOGRAPHIC SPACE`). The generator parses **column 2 (coordinate) →
    column 3 (Unicode)** — the encoding-independent mapping.
  - `…/EASTASIA/JIS/JIS0212.TXT` — 6067 data lines, two columns (coordinate →
    Unicode); coordinates span 0x222F–0x6D63, **all coordinate bytes within
    0x21–0x7E** (checked — this is what makes the A0–FF EUC framing work).
  - `…/EASTASIA/JIS/JIS0201.TXT` — half-width katakana / JIS X 0201 (checked:
    exists, ~7 KB, Format A).
- **Licence:** Unicode Terms of Use. Passes CP-6.
- **Framing (de facto EUC-JP, corroborated by four independent references
  checked this session — sljfaq.org, unifoundry.com, WDIC, and Linux
  `fs/nls/nls_euc-jp.c`):**

  | Code set | Bytes | Sequence |
  |---|---|---|
  | ASCII (JIS X 0201 roman) | 1 | 0x00–0x7F, plain ASCII (no JIS X 0201 roman substitution) |
  | JIS X 0208 | 2 | coordinate + 0x8080 → lead/trail 0xA1–0xFE |
  | Half-width katakana (JIS X 0201) | 2 | 0x8E (SS2) + raw JIS X 0201 katakana byte 0xA1–0xDF |
  | JIS X 0212 | 3 | 0x8F (SS3) + coordinate + 0x8080 for both bytes |

  Self-synchronising ✓: lead bytes 0x00–0x7F / 0x8E / 0x8F / 0xA1–0xFE are
  disjoint, and each multi-byte form is locally delimited. 0x8E/0x8F are
  *local* single-shift prefixes here, not persistent designations — that is
  exactly why EUC-JP is Class D while ISO-2022-JP (MIB 39) is Class X.
- **Golden vector (checked):** 河 (JIS X 0208 row 32, cell 4F) ⇒ `B2 CF`
  (sljfaq.org example). Goldens for kana (`ｶ` ⇒ `8E B6`) and X 0212 are taken
  from the same reference when writing the test.
- **Parent plan §4 explicitly sanctions this derivation** ("EUC-JP/EUC-KR
  derived from the JIS/KS tables with EUC framing").
- **Verdict: INCLUDE.**

### 3.4 Extended_UNIX_Code_Fixed_Width_for_Japanese (MIB 19) — ✅ INCLUDE (derived)

- **Byte definition (checked):** the IANA registry itself defines this Mib's
  byte layout (`character-sets-1.csv:111-123`): each character is **2 octets** —
  - ASCII: 1st byte 0x00, 2nd byte 0x20–0x7E.
  - Half-width katakana: 1st byte 0x00, 2nd byte 0xA0–0xFF.
  - JIS X 0208: restricted to A0–FF in both bytes (coordinate + 0x8080).
  - JIS X 0212: 1st byte A0–FF, 2nd byte 21–7E.
- **Mapping sources:** the same JIS tables as §3.3 (Unicode Terms of Use). The
  CSV byte definition is IANA registry data (CC0 per the IANA/IETF joint
  statement). Passes CP-6.
- **Framing check (against JIS0212.TXT's verified coordinate range):** with
  coordinates 0x222F–0x6D63, "1st byte A0–FF" = coord_hi + 0x80 (0xA2–0xED ✓)
  and "2nd byte 21–7E" = coord_lo raw (0x2F–0x63 ⊂ 0x21–0x7E ✓). Self-
  synchronising ✓: lead 0x00 vs 0xA0–0xFF disjoint; per lead, trails disjoint
  (20–7E vs A0–FF for lead 0x00; 21–7E vs A0–FF for lead A0–FF) — matching the
  triage's flagged decision ("fixed 2-byte units, lead 00/A0–FF, trail
  disjoint", `docs/codecs_triage.md:29`).
- **Open item (§10):** the X 0212 sub-framing (coord_lo raw vs offset) is
  pinned at generation time against the CSV definition, which is the only
  byte-level definition of this Mib; golden vectors assert the chosen framing.
- **Verdict: INCLUDE.**

### 3.5 KS_C_5601-1987 (MIB 36) — ✅ INCLUDE (registry twin of EUC-KR)

- **Decision: implement as a twin of the committed EUC-KR codec** — same
  KSX1001.TXT table, same coordinate + 0x8080 framing, distinct class /
  name / MIME / aliases (`KS_C_5601-1987`; aliases `iso-ir-149`,
  `KS_C_5601-1989`, `KSC_5601`, `korean`, `csKSC56011987`).
- **Rationale (all checked this session):**
  - The registry reference for MIB 36 is **ISO-IR** (escape-based;
    `character-sets-1.csv:189-194`). The 7-bit double-byte form — Unicode
    `…/EASTASIA/KSC/OLD5601.TXT` (checked: Korean, 8224 entries, Format A
    coordinate → Unicode, e.g. `0x402B 0x39EA # HANGUL SYLLABLE IEUNG WI
    MIEUM`) — has lead/trail bytes in 0x21–0x7E, which **overlap ASCII** and
    are not a standalone byte encoding.
  - WHATWG `encodings.json` labels EUC-KR with `ks_c_5601-1987` and
    `iso-ir-149` (checked) — the Encoding Standard treats them as one encoding.
  - The committed KSX1001.TXT **is itself the KS C 5601-1987-derived
    repertoire**: its header (checked, `tools/codepage-tables/data/KSX1001.TXT:27-32`)
    states it is the UHC table generated from KSC5601.TXT, "the mapping between
    KS X 1001(KS C 5601-1987 …)", column 1 "KS X 1001(KS C 5601-1987 excluding
    additional Hangul syllables defined for Johab …)".
  - Twin precedent: Task 2's UCS-2 (1000) / UNICODE-1-1 (1010) — one transform,
    two registrations; and Task 3's own GB2312/GB_2312-80 twin (§3.6), whose
    registry note says "See GB 2312-80".
- **Licence:** the committed KSX1001.TXT (Unicode Terms) ✓. OLD5601.TXT
  (Unicode Terms, checked: notice-retained distribution permitted) is available
  as a cross-check reference; it is **not** committed (the twin uses the
  committed table).
- **Flagged (§10):** the 1987-vs-1992 repertoire difference is small (1992
  added syllables); the committed table is 1987-derived, so the twin is at
  least as faithful to MIB 36 as a strict-1992 implementation would be. Default
  stands unless the user wants a strict distinction.
- **Verdict: INCLUDE.**

### 3.6 GB_2312-80 (MIB 57) + GB2312 (MIB 2025) — ✅ INCLUDE (twin pair, derived from CP936)

- **Source:** Unicode Consortium mapping table
  `…/VENDORS/MICSFT/WINDOWS/CP936.TXT` (checked: exists, ~798 KB, Format A).
  Corroboration: the IANA charset-reg/GBK page (last updated 2002-05-23,
  checked) carries no table of its own and points to Microsoft `936.txt` —
  CP936.TXT *is* that mapping.
- **Derivation:** GB 2312-80 is the CP936 subset with **lead 0xA1–0xF7, trail
  0xA1–0xFE** (the GB 2312 "level" region). Expected size 7445 characters
  (6763 hanzi + 682 non-hanzi symbols) — verified at generation time; any
  divergence between the CP936 region and the GB2312 count is documented in the
  contract doc, not silently accepted.
- **Twin:** the registry itself ties the two (MIB 2025's note "See GB 2312-80";
  WHATWG labels GBK with `gb2312` and `gb_2312-80` — checked). Two classes
  share **one** generated table (`tables/gb2312.h`); each registers its own Mib
  / name / MIME / aliases (Task 2 twin precedent).
- **Licence:** Unicode Terms of Use. Passes CP-6.
- **Verdict: INCLUDE (both).**

### 3.7 GBK (MIB 113) — ✅ INCLUDE

- **Source:** the same CP936.TXT (§3.6). The triage row (`docs/codecs_triage.md:161`)
  aliases GBK = CP936 = MS936 = windows-936.
- **Licence:** Unicode Terms of Use. Passes CP-6.
- **Structure:** full CP936 table — lead 0x81–0xFE, trail 0x40–0x7E / 0x80–0xFE
  (0x7F excluded; the second trail range is 0x80–0xFE per the CP936 source data,
  corrected during execution); superset of the §3.6 GB2312 region. Own table
  (`tables/gbk.h`), own codec.
- **Verdict: INCLUDE.**

### 3.8 GB18030 (MIB 114) — ✅ INCLUDE

- **Sources (checked):** the WHATWG Encoding Standard repository root carries
  `index-gb18030.txt` and `index-gb18030-ranges.txt` (the repo has **no**
  `encoding-indexes/` subdirectory — the index files live at the root; a
  `tree/main/encoding-indexes` fetch 404s).
- **Licence:** WHATWG CC-BY — the same licence as the committed windows1250
  table. Passes CP-6.
- **Structure:** 1/2/4-byte variable width. 1-byte = ASCII; 2-byte = the GBK
  compatible region; 4-byte sequences map to the astral planes (U+10000+) via
  the ranges file's compact encoding. `Decode` is stateless: lead-byte range
  dispatch + `available` length checks (parent plan §2 Class D fit).
- **Risk (parent plan §8):** 4-byte truncated input must return the sentinel —
  asserted in tests (§8).
- **Verdict: INCLUDE.**

### 3.9 Big5 (MIB 2026) — ✅ INCLUDE

- **Source:** Unicode Consortium mapping table
  `…/EASTASIA/OTHER/BIG5.TXT` (checked: exists, ~309 KB, Format A).
  Alternative checked: `…/VENDORS/MICSFT/WINDOWS/CP950.TXT` (~497 KB) — the
  Windows variant including the user-defined area. **Decision: BIG5.TXT** for
  the registry Big5 (the standard set); CP950 is recorded in the contract doc
  as the documented variant, not implemented.
- **Licence:** Unicode Terms of Use. Passes CP-6.
- **Structure:** lead 0xA1–0xF9, trail 0x40–0x7E / 0xA1–0xFE (0x7F excluded).
  Self-synchronising ✓. Generally injective — asserted, first-match policy
  documented if any hole appears.
- **Verdict: INCLUDE.**

### 3.10 VIQR (MIB 2083) — ✅ INCLUDE (hand-derived from RFC 1456)

- **Source:** RFC 1456 (May 1993), "Conventions for Encoding the Vietnamese
  Language: VISCII and VIQR" — the registry reference
  (`character-sets-1.csv:736`, checked). The same RFC backs the committed
  VISCII codec (MIB 2082, Task 1b §2.3).
- **Derivation (Task 1b precedent, user-decided there):** derive the
  code-point → VIQR ASCII-sequence mapping **from RFC 1456 alone** (base
  character + diacritic mnemonics per RFC 1456 Table 2 (shape `^`/`+`/`(`, tone
  `'`/grave/`?`/`~`/`.`, d-bar `dd`/`DD`; the plan originally guessed `*`/`-`,
  which RFC 1456 does not define — corrected during execution); the
  GPLv2 Viet-Std `tabviscii[256]` table is **verification-only** — no
  information may be taken from it that is not already in RFC 1456 (the exact
  constraint recorded for VISCII, `qor_codec_plan_1b.md:98-104`).
- **Structure:** stateless, self-delimiting ASCII sequences, **one code point
  per sequence** (CP-3 shape; triage row `docs/codecs_triage.md:39`). A
  sequence terminates at the first byte that cannot continue it. `Encode`:
  code point → ASCII sequence; `Decode`: sequence → code point.
- **Licence:** IETF RFC (unlimited distribution); the derived table passes CP-6
  per the VISCII precedent (factual mapping, attribution recorded; the GPLv2
  verification table contributes nothing to the committed artefact).
- **Verdict: INCLUDE.**

### 3.11 JIS_X0212-1990 (MIB 98) — ❌ DEFER (structural gap)

- **What it is:** the JIS X 0212-1990 supplementary kanji set, registered via
  ISO-IR-159 — an escape-designated "double 7-bit byte set"
  (`character-sets-1.csv:414-417`, checked).
- **Why deferred:** **no standalone byte encoding exists.** The set's byte
  values (lead/trail 0x21–0x7E) overlap ASCII and are unambiguous only inside
  escape-based designations — ISO-2022-JP (MIB 39, Class X, excluded per CP-1)
  and EUC-JP's SS3 prefix (covered by MIB 18's 0x8F framing, §3.3). A standalone
  MIB 98 codec would have to **invent** a framing the registry does not define.
  `JIS0212.TXT` gives coordinate → Unicode but no byte encoding.
- **This overrides the triage's D/qor_codec classification**
  (`docs/codecs_triage.md:148`): the D classification assumed a
  self-synchronising multi-byte structure, but the registry's own description
  (escape-designated 7-bit set) does not yield one. Recorded as a known,
  deliberate gap — the same treatment as Class X (CP-1) and T.61 (Task 1b §2.5).
- **Revisit only if** a byte-level standalone definition appears in an open
  source.
- **Verdict: DEFER.**

### 3.12 Big5-HKSCS (MIB 2101) — ❌ DEFER (licence gap)

- **What it is:** Big5 plus the HKSCS supplement (Hong Kong Supplementary
  Character Set, published by the HK SAR Government since 1999).
- **Source search (all checked this session):**
  - IANA charset-reg/Big5-HKSCS page — a **registration application only, no
    mapping table**; it points to the HK SAR Government PDF (`e_hkscs.pdf`).
    Government publication, no open licence stated.
  - **Unicode publishes no HKSCS mapping** — `…/EASTASIA/OTHER/` carries only
    BIG5.TXT and CNS11643.TXT (checked).
  - Official HK Government tables (`info.gov.hk` / `ogcio.gov.hk`:
    `hkscs-2004-big5-iso.txt`, `big5-iso.txt`, `big5cmp.txt`) — HK SAR
    Government terms, **not openly licensed**.
  - Third-party candidates: `moztw.org/docs/big5/table/hkscs1999.txt` (2002,
    "License: Public Domain" banner — a third-party claim over HK Government
    data, not authoritative); `haible.de` conversion tables (libiconv/glibc
    derived — glibc is **LGPL**, incompatible with the BSL-1.0 gate);
    corretto/OpenJDK `Big5_HKSCS.map` (**GPLv2+CPE**, "for testing only").
- **No candidate passes the CP-6 hard gate.** Recorded as a known, deliberate
  gap. Revisit only if an openly-licensed machine-readable mapping appears.
- **Note:** Big5 itself (MIB 2026) is unaffected — it does not depend on HKSCS.
- **Verdict: DEFER.**

### Scope summary

| Verdict | Count | MIBs |
|---|---|---|
| INCLUDE | 11 | 17, 18, 19, 36, 57, 113, 114, 2024, 2025, 2026, 2083 |
| DEFER | 2 | 98 (structural), 2101 (licence) |

Registration count after Task 3: **51 → 62**.

---

## 4. Baked-in decisions

### 4.1 Interface invariants (CP-5, existing behaviour)

- `Encode` returns `false` when `space == nullptr` or `available` is too small
  for the whole output (check the total needed up front). `available` is
  decremented by the bytes consumed; `space` advanced.
- Code points **outside the codec's domain** (unmapped) return `false` — CP-5.
- `Decode` returns the sentinel **0xFFFD** for input it cannot map (invalid
  lead/trail, truncated sequence, no input), consuming the offending bytes;
  with no input (`chars == nullptr` or `available == 0`) returns 0xFFFD leaving
  `available` unchanged (the euckr/utf16le behaviour).
- **No state.** Every Task 3 codec is self-synchronising (Class D): the decoder
  consumes a whole sequence from the current byte + `available`, with no
  cross-call state. This is the property that separates D from X (CP-1).
- `CodePage<C, Mib>` ctor `(name, MIMEName, aliasArray, aliasCount)`;
  `charset_of<Mib::…>` specialization; `qor_pp_module_interface_gcc(QOR_CODEC)`
  on the class, `qor_pp_module_interface(QOR_CODEC)` on members; `// doc:` line
  after the licence header in both `.h` and `.cpp`.

### 4.2 DBCS decode framing

- **Table-driven 2-byte codecs** (Shift_JIS, Windows-31J, GBK, Big5): lead-byte
  range dispatch → trail validation → table lookup. A lead byte with no valid
  trail (or a trail outside the codec's trail ranges) → 0xFFFD, consume the
  bytes present.
- **Framed codecs** (EUC-JP, EUCFixWidJapanese): lead dispatch over 0x00–0x7F /
  0x8E / 0x8F / 0xA0–0xFE (or 0xA1–0xFE), then consume 1/2/3 bytes per the
  framing table (§3.3, §3.4) with `available` checks.
- **Variable-width GB18030**: 1/2/4-byte dispatch by lead range; the 4-byte
  form requires `available >= 4` (parent plan §8 — truncated 4-byte input
  returns the sentinel, asserted in tests).
- **VIQR**: ASCII-sequence decode — consume the base byte, then any diacritic
  continuation bytes, stop at the first byte that cannot continue; one code
  point per sequence (CP-3 shape).

### 4.3 Twin policy

- MIB 36 (KS_C_5601-1987) is a twin of MIB 38 (EUC-KR): separate class, **same
  committed `tables/euckr.h`**, same framing, distinct registration. No new
  table is generated for 36.
- MIB 57 (GB_2312-80) and MIB 2025 (GB2312) are twins: separate classes sharing
  **one** generated `tables/gb2312.h`.
- Each twin resolves independently in the registry (Mib, name, MIME, aliases) —
  `RegistryResolves` is asserted per Mib (§8). Precedent: Task 2 §4.3
  (UCS-2 / UNICODE-1-1).

### 4.4 Derivation policy

- Derived codecs (EUC-JP, EUCFixWidJapanese, GB2312, VIQR) are generated/derived
  from the verified open sources of §3, with the framing **pinned by golden
  vectors before the table is committed**. The derivation and the chosen framing
  are documented in each contract doc.
- Derivations import **only** from the open source named in §3. The GPLv2
  Viet-Std table (VIQR) is verification-only (Task 1b precedent). CP950 is a
  documented alternative for Big5, not a source.
- Raw source files are committed under `tools/codepage-tables/data/` per the
  Task 1 pattern — all Task 3 sources (Unicode MAPPINGS, WHATWG indexes, RFC
  1456) permit redistribution with notice, unlike DEC-MCS (whose raw file is
  banned, Task 1b §2.4). OLD5601.TXT is **not** committed (cross-check only;
  the twin uses the committed KSX1001.TXT).

### 4.5 LocalString typedefs

Eleven new `LocalString< char8_t, Mib::… >` typedefs (§7 item 5). No collision
expected — the only known `SimpleString` collisions are `UCS2String`/`UCS4String`
(`strings.h:12-13`), which Task 3 does not touch.

### 4.6 Harness

`ScratchUnits = 16` covers the widest Task 3 output (GB18030 4 bytes, EUC-JP
3 bytes). **No harness change.**

---

## 5. Per-codec specifications

Class/file naming follows the repo style (ASCII, no hyphens; class =
`<name>CodePage`). All codecs are `char8_t` (byte codecs).

| Mib | Class | Files | `CodePage(...)` name / MIME | Aliases | Table | Framing |
|---|---|---|---|---|---|---|
| `ShiftJIS` (17) | `ShiftJISCodePage` | `codepages/shiftjis.h/.cpp`, `tables/shiftjis.h` | `Shift_JIS` | `MS_Kanji`, `csShiftJIS` | SHIFTJIS.TXT | lead 0x81–0x9F/0xE0–0xFC, trail 0x40–0x7E/0x80–0xFC |
| `Windows31J` (2024) | `Windows31JCodePage` | `codepages/windows31j.h/.cpp`, `tables/windows31j.h` | `Windows-31J` | `csWindows31J` | CP932.TXT | Shift-JIS shape + extensions |
| `EUCPkdFmtJapanese` (18) | `EUCJPCodePage` | `codepages/eucjp.h/.cpp`, `tables/eucjp.h` | `EUC-JP` | `csEUCPkdFmtJapanese` | derived: JIS0208/0212/0201 | §3.3 table (0x8E/0x8F prefixes) |
| `EUCFixWidJapanese` (19) | `EUCFixWidJapaneseCodePage` | `codepages/eucfixwidjapanese.h/.cpp`, `tables/eucfixwidjapanese.h` | `Extended_UNIX_Code_Fixed_Width_for_Japanese` | `csEUCFixWidJapanese` | derived: same JIS tables | §3.4 (fixed 2-byte, lead 0x00/0xA0–0xFF) |
| `KSC56011987` (36) | `KSC56011987CodePage` | `codepages/ksc56011987.h/.cpp` (**reuses `tables/euckr.h`**) | `KS_C_5601-1987` | `iso-ir-149`, `KS_C_5601-1989`, `KSC_5601`, `korean`, `csKSC56011987` | euckr (twin) | coordinate + 0x8080 |
| `ISO58GB231280` (57) | `GB231280CodePage` | `codepages/gb231280.h/.cpp`, `tables/gb2312.h` | `GB_2312-80` | `iso-ir-58`, `chinese`, `csISO58GB231280` | derived: CP936 A1–F7/A1–FE | lead 0xA1–0xF7, trail 0xA1–0xFE |
| `GB2312` (2025) | `GB2312CodePage` | `codepages/gb2312.h/.cpp` (**shares `tables/gb2312.h`**) | `GB2312` | `csGB2312` | gb2312 (twin) | same |
| `GBK` (113) | `GBKCodePage` | `codepages/gbk.h/.cpp`, `tables/gbk.h` | `GBK` | `CP936`, `MS936`, `windows-936`, `csGBK` | CP936.TXT | lead 0x81–0xFE, trail 0x40–0x7E/0x80–0xFE |
| `GB18030` (114) | `GB18030CodePage` | `codepages/gb18030.h/.cpp`, `tables/gb18030.h` | `GB18030` | `csGB18030` | WHATWG gb18030 + ranges | 1/2/4-byte dispatch |
| `Big5` (2026) | `Big5CodePage` | `codepages/big5.h/.cpp`, `tables/big5.h` | `Big5` | `csBig5` | BIG5.TXT | lead 0xA1–0xF9, trail 0x40–0x7E/0xA1–0xFE |
| `VIQR` (2083) | `VIQRCodePage` | `codepages/viqr.h/.cpp`, `tables/viqr.h` | `VIQR` | `csVIQR` | derived: RFC 1456 | ASCII sequences, CP-3 shape |

Algorithm cores:

- **Table-driven 2-byte (17, 2024, 113, 2026):** `byteToCodePoint` lookup keyed
  on the 2-byte code (the euckr shape, generalized to non-contiguous lead/trail
  ranges), plus a reverse map for `Encode`.
- **Framed (18, 19):** coordinate tables (the euckr shape) + framing arithmetic
  per §3.3/§3.4; 18 additionally carries the 0x8E/0x8F prefix forms.
- **Variable-width (114):** lead-range dispatch + the WHATWG 2-byte table +
  the ranges-file 4-byte decode; `Encode` searches the reverse map (1/2/4-byte
  candidates).
- **Sequence (2083):** the derived code-point → ASCII-sequence map (the VISCII
  shape, inverted); `Decode` walks the self-delimiting sequence.
- **Twins (36, 57, 2025):** reuse the sibling's table; own class + registration.

Do **not** refactor the committed EUC-KR codec to share code with the MIB 36
twin (regression surface; it is tested) — the twin is a separate class reading
the same table header.

---

## 6. Generator extension (`tools/codepage-tables/`)

A new generator (e.g. `gen_task3_codecs.py`, or one per family mirroring the
Task 1 family split) parses the verified sources and emits one table header per
codec under `codepages/tables/`:

- **SHIFTJIS.TXT / CP932.TXT / CP936.TXT / BIG5.TXT:** Format A (code → Unicode)
  — parse the hex code column → code point; fill lead/trail range tables.
- **JIS0208.TXT:** three columns — parse **column 2 (coordinate) → column 3
  (Unicode)** (column 1 is the Shift-JIS code, ignored for framing).
- **JIS0212.TXT:** two columns (coordinate → Unicode).
- **JIS0201.TXT:** Format A (byte → Unicode) for the half-width katakana block.
- **WHATWG `index-gb18030.txt` / `index-gb18030-ranges.txt`:** the WHATWG index
  format (2-byte mappings + compact 4-byte ranges).
- **Derived tables** (eucjp, eucfixwidjapanese, gb2312, viqr): emitted from the
  parsed/derived mapping with the framing constants baked in.

Each generated table carries the provenance-header shape already used in-tree:
`// Source: <URL>, retrieved <date>.` / `// Licence: <text> - check recorded
<date> (CP-6 gate).` (the euckr / windows1250 precedent). The generator emits
table, codec `.cpp`, test and doc in one pass where practical, mirroring
`gen_task1_family_bc.py`. Raw sources are committed under `tools/codepage-tables/data/`
(§4.4); OLD5601.TXT is not committed.

---

## 7. Wiring — the uniform deliverable set (parent plan §5)

Per codec, instantiated for `qor_codec` (`QOR_CODEC`):

1. `codepages/<name>.h` + `<name>.cpp` — class per §5, `charset_of<Mib::…>`
   specialization, export macros, `// doc:` line in both files; generated table
   under `codepages/tables/<name>.h` with the CP-6 provenance header.
2. `src/qor/essentials/text/codec/CMakeLists.txt` — add the `.cpp` to
   `add_library` (append after `codepages/utf7imap.cpp`, `:57`).
3. `qor_codec.cpp` — `static qor::…CodePage s…;` +
   `static qor::CodePageRegEntry< char8_t, qor::Mib::… > reg…(&s…);` appended
   after `:67` / `:119` respectively (all `char8_t`).
4. `codepages.h` — add `#include "codepages/<name>.h"` (append after
   `utf7imap.h`, `:59`).
5. `src/qor/essentials/text/strings/strings.h` — eleven `LocalString< char8_t,
   Mib::… >` typedefs in the block before the "Add types for additional code
   page support here" comment (`:75`): `ShiftJISString`, `Windows31JString`,
   `EUCJPString`, `EUCFixWidJapaneseString`, `KSC56011987String`,
   `GB231280String`, `GB2312String`, `GBKString`, `GB18030String`,
   `Big5String`, `VIQRString`.
6. Contract docs under `docs/src/qor/essentials/text/codec/codepages/<name>.md`
   (mirrored paths; the pre-commit `doc-link-check` hook blocks commits with
   MISSING/MISMATCH doc lines).
7. Tests under `test/text/codec/test_<name>codepage.cpp` registered in
   `test/CMakeLists.txt` (append after `test_utf7imapcodepage.cpp`, `:128`,
   before `test_codepoint.cpp`, `:129`).
8. `src/qor/essentials/text/codec/purpose.md` — refresh the implemented count
   (`:9`: 51 → **62**) and rewrite the "MBCS/DBCS codec logic does not exist
   yet" sentence (Task 3 introduces DBCS codec logic).
9. **No** `Mib` enum change, **no** harness change, **no** changes to the
   committed EUC-KR codec or the other 50 registered codecs (regression
   surface).

---

## 8. Validation (CP-8)

Per codec, per `docs/codecs_plan.md` §7, using `codepage_harness.h`:

- **Round-trip:** for every code point in the codec's mapped domain, `Encode`
  then `Decode` returns the original. For every byte sequence in the domain,
  `Decode` then `Encode` returns the original where the map is injective; for
  non-injective sets the first-match asymmetry is asserted, not required to
  round-trip. Exhaustive sweeps over the domain (e.g. all 2-byte codes in the
  lead/trail ranges, all GB18030 4-byte range entries) are cheap in-memory.
- **Invalid / truncated input:** invalid lead, trail outside range, and
  truncated multi-byte sequences (EUC-JP 2/3-byte, GB18030 4-byte, VIQR
  unterminated) return 0xFFFD with the consumed count asserted. No-input case
  returns 0xFFFD leaving `available` unchanged.
- **Registry coverage:** `RegistryResolves< char8_t >(Mib::…, name, MIME,
  aliases)` for all eleven (including both twins resolving independently).
- **Golden vectors** from the sources of truth — exact values verified against
  the source when writing each test:
  - EUC-JP: 河 ⇒ `B2 CF` (§3.3, checked); ｶ ⇒ `8E B6`.
  - Shift_JIS / Windows-31J / GBK / Big5 / GB2312 / GB18030: a few named
    characters taken from the generated table rows (the source's own name
    column).
  - VIQR: RFC 1456 examples.
  - KS_C_5601-1987: the EUC-KR goldens from the committed
    `test_euckrcodepage.cpp` (twin — same bytes, different registration).
- **Placement / framework:** `test/text/codec/test_<name>codepage.cpp`,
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

## 9. Execution order (single sub-agent, one codec at a time)

Sequential — **never fan out parallel sub-agents** (standing instruction;
Task 1b §6). Families ordered so the shared DBCS conventions are proven before
the codecs that depend on them:

1. **Shift_JIS (17)** — proves the table-driven 2-byte DBCS pattern with
   non-contiguous lead/trail ranges (the hardest 2-byte shape).
2. **Windows-31J (2024)** — reuses the Shift_JIS machinery with the CP932
   extension table.
3. **EUC-JP (18)** — derivation + framing (0x8E/0x8F prefixes), golden-pinned.
4. **EUCFixWidJapanese (19)** — the fixed-width variant on the same JIS tables.
5. **KS_C_5601-1987 (36)** — the EUC-KR twin (cheap; proves the twin policy).
6. **Big5 (2026)** — BIG5.TXT, 2-byte table-driven.
7. **GB_2312-80 (57) + GB2312 (2025)** — the CP936-derived subset, twin pair,
   count-verified (7445).
8. **GBK (113)** — the full CP936 table.
9. **GB18030 (114)** — WHATWG ranges, 1/2/4-byte variable width.
10. **VIQR (2083)** — RFC 1456 derivation, CP-3 sequence shape.

Each step lands the full §7 deliverable set and passes its §8 tests before the
next begins. Registration count and `purpose.md` update at the end. The two
deferrals (98, 2101) are recorded in this plan and in the triage as known gaps;
no code is written for them.

---

## 10. Risks and open items

- **MIB 36 twin approximation (§3.5):** the 1987-vs-1992 Korean repertoire
  difference is small and the committed table is 1987-derived (UHC). Default:
  twin of EUC-KR. Revisit only if the user wants a strict 1992 or strict-1987
  distinction; a strict-1987 build would need OLD5601.TXT (available, Unicode
  Terms) with the EUC framing — not committed by default.
- **MIB 19 X 0212 sub-framing (§3.4):** "1st byte A0–FF, 2nd byte 21–7E" is
  pinned at generation time against the CSV definition (coord_hi + 0x80 /
  coord_lo raw fits the verified coordinate range); golden vectors assert it.
- **MIB 18 katakana / X 0212 forms (§3.3):** the 0x8E/0x8F prefixed forms are
  the de facto convention (four references checked); Encode must map
  U+FF61–U+FF9F (half-width punctuation + katakana) to `8E` + raw byte and
  X 0212 code points to `8F` + coord+0x8080. The JIS X 0201 punctuation block
  (U+FF61–FF65) is included per JIS0201.TXT.
- **SHIFTJIS.TXT "possible mappings" caveat (§3.1):** used as-is (the committed
  euckr table carries the same caveat); recorded in the provenance header.
- **GB2312 derivation count (§3.6):** the CP936 A1–F7/A1–FE region must match
  the GB2312 count (7445); any divergence is documented, not silently accepted.
- **GB18030 4-byte truncated input (parent plan §8):** returns the sentinel —
  asserted in tests.
- **Shift-JIS trail bytes below 0x80 (§3.1):** 0x5C/0x7E as trails are a
  documented DBCS quirk; the lead disambiguates. Not an error.
- **VIQR derivation fidelity (§3.10):** RFC 1456 authoritative; the GPLv2
  Viet-Std table is verification-only (VISCII precedent). Divergence resolved
  in favour of RFC 1456.
- **Big5 injectivity (§3.9):** asserted; first-match policy documented if any
  hole appears.
- **Deferrals (98, 2101):** recorded as known gaps (structural / licence), the
  same treatment as Class X (CP-1) and T.61 (Task 1b §2.5). The MIB 98 deferral
  **overrides the triage's D classification** — flagged here so it is a visible
  decision, not a silent drop.
- **`purpose.md` staleness (§7 item 8):** refreshed to 62 with the MBCS/DBCS
  sentence rewritten.
- **No regression surface:** the committed EUC-KR codec and the other 50
  registered codecs are untouched; existing tests must stay green.
- **Sequential delegation:** never fan out parallel sub-agents for these codecs.