# Task 4 Implementation Plan — legacy codecs (`qor_extracodecs`)

Date: 25 Dec 2026
Status: **Ready to execute.** Scope confirmed: **162 legacy Mibs in the committed
triage** (`docs/codecs_triage.md`: 157 Class S + 5 Class U, all `qor_extracodecs`);
**31 DEFER** (no checked source or licence gap), **131 INCLUDE**. Refines the
Task 4 row in `docs/codecs_plan.md` §6 for implementation purposes, using the
committed triage table as the definitive scope. Every mapping source below was
checked this session (existence, byte-level format, licence header text); the
CP-6 licence gate is recorded per source. Follows the Task 0 / 1 / 1b / 2 / 3
pattern already proven in-tree; the `CodePage<C, Mib>` interface is unchanged
per CP-5.

Execution model (standing instruction): **a single sub-agent, one codec at a
time, sequentially** (Task 1b §6 / Task 3 §9 precedent — parallel sub-agents
thrash the cache here). Each codec lands the full deliverable set (§7) and passes
its tests (§8) before the next begins. The module scaffold (§4.1, §7 item 0) is
built first and proves the optional-link pattern with one exemplar codec before
the family work starts.

Three things differ from the parent plan's Task 4 row:

1. **The scope is 162 Mibs, not "≈40."** The parent plan §6 estimated "≈40 legacy
   entries"; the committed triage (`docs/codecs_triage.md:13-23`) finalises it at
   **162** (`qor_extracodecs` S+U = 157 + 5). The plan executes the triage count,
   grouped by family (§2, §5).
2. **A new module, optional link.** Task 4 is the first task that does **not**
   live in `qor_codec`. It creates `src/qor/essentials/text/extracodecs/` (sibling
   of `codec/`), target `qor_extracodecs`, compile definition `QOR_EXTRACODECS`,
   linking `qor_module qor_host qor_reporting qor_codec`. Registrations are
   static initialisers, so a consumer must explicitly link `qor_extracodecs` for
   the legacy codecs to register (CP-2). The `Mib` enum already carries every
   legacy value (`codepagebase.h:129-262`), so **no enum change is required**;
   deferred Mibs stay present-but-unregistered (CP-2/CP-4).
3. **Three source tiers, one licence gate.** Unlike Tasks 1–3 (one source family
   each), Task 4 draws on three checked source tiers with different licences
   (§3): Unicode MAPPINGS (clean, in-tree licence family), **icu-data**
   (Unicode-3.0 repo, glibc/IBM/HP/AIX-derived provenance — verification gate),
   and RFC 1345 (IETF, derivable). Codecs with **no** checked source, or whose
   only source is copyleft/non-open (Wikipedia CC BY-SA, IBM CDRA), are **deferred**
   per the user's scope rule, recorded as known deliberate gaps like Class X (CP-1)
   and T.61 (Task 1b §2.5).

---

## 1. Current state — verified inventory

- **62 codecs registered** in `qor_codec` (`qor_codec.cpp:17-78` instances,
  `:80-141` registrations). Tasks 0/1/1b/2/3 complete. Task 4 adds a **separate**
  module, so `qor_codec`'s count is unchanged; `qor_extracodecs` starts at **0**
  and grows to the INCLUDE count.
- **`qor_extracodecs/` does not exist yet** (no files under
  `src/qor/essentials/text/extracodecs/`). The module is created from scratch
  (§4.1, §7 item 0).
- **`Mib` enum is complete for Task 4** (`codepagebase.h`): the legacy values are
  already present — `ISOTextComm`=14 `:27`, `ISO4UnitedKingdom`=20 `:33` …
  `KSC5636`=102 `:115`, `OSDEBCDICDF0415`=115 `:129` … `OSDEBCDICDF041`=117
  `:131`, `UnicodeIBM1261`=1005 `:137` … `UnicodeIBM1265`=1009 `:141`,
  `Windows30Latin1`=2000 `:150` … `IBM1047`=2102 `:248`. **No enum change.**
- **`LocalString` resolves its codec at runtime**, not compile time:
  `LocalString<C, Mib>` (`strings/localstring.h:26-34`) is backed by
  `EncodedBuffer<C, Mib>`, which resolves the page through `TheCodePageRegistry`
  (`codepageregistry.h:73-77`, Mib-keyed `AnyObject`). Therefore extracodecs
  `LocalString` typedefs can live in `strings.h` (the block at `:86`) **without**
  `qor_text` depending on `qor_extracodecs` — the optional-link design holds
  (a typedef compiles even when the module is not linked; using it without the
  codec registered fails at runtime, which is the CP-2 semantics).
- **Test harness** (`test/text/codec/codepage_harness.h`): `EncodeCodePoint` /
  `DecodeUnits` / `RegistryResolves`; `ScratchUnits = 16`. Every Task 4 codec is
  single-byte (Class S) or fixed 16-bit (Class U), so the widest output is one
  `char8_t` unit or one `char16_t` unit — well within 16. **No harness change.**
- `codec/purpose.md:12` reads "62 of the ~250 declared Mib pages are implemented."
  Task 4 does not change `qor_codec`; the new `extracodecs/purpose.md` records the
  legacy count and the optional-link semantics (§7 item 0).

---

## 2. Scope — the 162 legacy Mibs by family (committed triage)

From `docs/codecs_triage.md` (rows :64, :70-76, :78, :80-85, :91-99, :101-106,
:108, :110-123, :127-130, :133, :136-145, :147, :149-152, :163-165, :173-177,
:190-197, :199-213, :218-268, :276-277, :279-290, :292) and
`tools/codepage-tables/data/character-sets-1.csv`. Class is S (single-byte 8-bit)
or U (Unicode transform); module is `qor_extracodecs` for all. X/N rows are
already excluded/skipped and are **not** in Task 4.

| Family | MIBs | Count | Source tier (§3) |
|---|---|---|---|
| **F1 — IBM PC/DOS single-byte** | 2009-2014, 2046-2052, 2054, 2086, 2087 | 16 | Unicode MAPPINGS `VENDORS/MICSFT/PC/` |
| **F2 — IBM EBCDIC (clean MAPPINGS)** | 2028, 2043, 2044, 2063 | 4 | Unicode MAPPINGS `VENDORS/MICSFT/EBCDIC/` + `MISC/CP424` |
| **F3 — IBM EBCDIC / CCSID remainder** | 2029, 2030-2042, 2045, 2053, 2055-2062, 2064-2078, 2090-2100, 2102 | 51 | icu-data (Unicode-3.0, gate) |
| **F4 — OSD EBCDIC (Fujitsu-Siemens)** | 115, 116, 117 | 3 | **none — DEFER** |
| **F5 — IBM presentation / Thai / 858** | 2015, 2016, 2089 | 3 | **none clean — DEFER** (2089 via icu-data `aix-IBM_858`, gate) |
| **F6 — Adobe / DTP publishing** | 2005, 2020 (Adobe); 2000-2004, 2006-2007, 2017-2019, 2021-2023 (HP/Ventura/Microsoft) | 15 | Adobe: Unicode MAPPINGS `VENDORS/ADOBE/`; hp-roman8 (2004): icu-data (gate); rest: **none — DEFER** |
| **F7 — obsolete ISO-IR national / graphics** | 14, 20-26, 28, 30-35, 41-49, 51-56, 58, 60-73, 77-80, 83, 86-95, 97, 99-102 | 65 | RFC 1345 (derivable) + icu-data cross-check; graphics/OCR subset **DEFER** |
| **F8 — ISO-Unicode-IBM collections** | 1005-1009 | 5 | **none confirmed — DEFER** |
| **Total** | | **162** | |

The family split is by **source availability**, not by IANA grouping: F1/F2 are
the IBM MIBs that Unicode MAPPINGS covers cleanly; F3 is the IBM remainder that
only icu-data carries; F6 splits Adobe (covered) from HP/Ventura/Microsoft (not
covered). The per-MIB verdict and source file are resolved at generation time
against the IANA CSV aliases and the source files (§5, §6).

---

## 3. Sourcing and licence analysis (the CP-6 gate)

The gate (CP-6): **no derived table is committed without a recorded licence
check.** Tasks 1–3 used two permissive source families already accepted in-tree —
Unicode MAPPINGS (Unicode Terms / Unicode License v3) and WHATWG encoding-indexes
(CC-BY). Task 4 sources are assessed below against the same bar. All were checked
this session (25 Dec 2026): existence, byte-level format, and licence header text.

### 3.1 Tier 1 — Unicode MAPPINGS (clean, in-tree licence family)

Root `https://www.unicode.org/Public/MAPPINGS/` (directory listing checked;
"governed by the Terms of Use"). Format A (code → Unicode → name), three
tab-separated columns — the same format the committed euckr / windows1250 /
BIG5 tables use. **Licence: Unicode Terms of Use** (free use in products
supporting Unicode, notice retained) — the same licence family as the committed
Task 1/3 tables. **Passes CP-6.**

Checked sub-directories and files:

- `VENDORS/MICSFT/PC/` (checked: 16 files): `CP437.TXT`, `CP737.TXT`, `CP775.TXT`,
  `CP850.TXT`, `CP852.TXT`, `CP855.TXT`, `CP857.TXT`, `CP860.TXT`, `CP861.TXT`,
  `CP862.TXT`, `CP863.TXT`, `CP864.TXT`, `CP865.TXT`, `CP866.TXT`, `CP869.TXT`,
  `CP874.TXT`. These are the DOS/PC single-byte code pages → **family F1**.
- `VENDORS/MICSFT/EBCDIC/` (checked: 4 files): `CP037.TXT`, `CP500.TXT`,
  `CP875.TXT`, `CP1026.TXT` (Format A, e.g. `0x00 0x0000 #NULL`). `CP037`→MIB
  2028, `CP500`→MIB 2044, `CP1026`→MIB 2063; `CP875` has no IANA MIB in scope
  (IBM Greek EBCDIC, not registered) — recorded, not implemented.
- `VENDORS/MISC/CP424.TXT` (checked: Format A, "IBM EBCDIC CP424 (Hebrew)") →
  MIB 2043.
- `VENDORS/ADOBE/` (checked: `stdenc.txt`, `symbol.txt`, `zdingbat.txt`):
  `stdenc.txt` = Adobe Standard Encoding → MIB 2005; `symbol.txt` = Adobe Symbol
  Encoding → MIB 2020. **Format is reversed** (Unicode value → Adobe code, four
  tab-delimited fields, not Format A); some Adobe code points map to **two**
  Unicode values (non-injective — e.g. `0020`/`00A0` both at Adobe `20`). The
  generator inverts the table and records the first-match `Decode` policy.
  **Licence (checked header):** old Unicode terms (1991-2011) — "grants the right
  to freely use the information supplied in this file in the creation of products
  supporting the Unicode Standard, and to make copies of this file in any form for
  internal **or external distribution** as long as this notice remains attached."
  Unlike DEC-MCS (Task 1b §2.4, redistribution *excluded*), this version **grants
  distribution**, so the derived table is committed with the notice retained; the
  raw file may also be committed. **Passes CP-6.** `zdingbat.txt` (Zapf Dingbats)
  has no IANA MIB in scope — recorded, not implemented.

**Verdict for Tier 1 codecs (F1, F2, F6-Adobe): INCLUDE.**

### 3.2 Tier 2 — icu-data (Unicode-3.0 repo, verification gate)

Source: `https://github.com/unicode-org/icu-data`, `charset/data/ucm/` (.ucm) and
`charset/data/xml/` (UTR #22 XML). The ICU charset charts
(`https://icu.unicode.org/charts/charset/`) state the tables are "a subset of
IBM's CDRA conversion table repository," provided in .ucm and UTR #22 XML.

- **Licence (checked):** repo `LICENSE` = **Unicode License V3**
  (`SPDX-License-Identifier: Unicode-3.0`, "Copyright © 2016-2024 Unicode, Inc."),
  and the README states "the contents of this repository are governed by the
  Unicode Terms of Use and are released under LICENSE." The repo is published by
  `unicode-org`. **Unicode-3.0 is the same licence family as the committed
  Unicode MAPPINGS tables — passes CP-6 at the repo level.**
- **Provenance caveat (recorded, not a blocker):** individual files are
  glibc-/IBM-/HP-/AIX-derived (`glibc-IBM037-2.1.2.ucm`, `glibc-EBCDIC_AT_DE-…`,
  `hpux-cp1140-…`, `aix-IBM_858-…`). The Task 3 plan rejected *haible.de* tables
  as "glibc LGPL, incompatible with the BSL-1.0 gate" — that rejection was for a
  third-party mirror of LGPL *library* code. icu-data is a **Unicode Consortium
  repo explicitly released under Unicode-3.0**, and a byte→code-point mapping is
  factual data (not copyrightable expression), so the repo licence governs. The
  CP-6 provenance header for each icu-data table records the source file, the
  Unicode-3.0 licence, the retrieval date, **and** the glibc/IBM/HP/AIX derivation
  as a courtesy note. A **per-family licence verification** is run before any
  icu-data table is committed (§10); if verification fails for a family, that
  family defers.
- **Coverage (checked via the `charset/data/ucm` listing):**
  - IBM EBCDIC / PC / CCSID: `glibc-IBM037/038/273-297/420-424/437/500/850-871/
    874/875/880/891/903-918/1004/1026/1046/1047/1124/1129/1132-1164/256/856/
    866NAV/922/943`, `glibc-EBCDIC_AT_DE/_AT_DE_A/_CA_FR/_DK_NO/_DK_NO_A/_ES/
    _ES_A/_ES_S/_FI_SE/_FI_SE_A/_FR/_IS_FRISS/_IT/_PT/_UK/_US`,
    `hpux-cp1140-…-cp1149` (the euro EBCDIC CCSIDs), `aix-IBM_858` (→MIB 2089).
    → **family F3** and **F5-2089**.
  - ISO-IR national sets: `glibc-BS_4730`, `glibc-ASMO_449`, `glibc-CSA_Z243.4_
    1985_1/_2`, `glibc-CSN_369103`, `glibc-DIN_66003`, `glibc-DS_2089`,
    `glibc-ECMA_CYRILLIC`, `glibc-ES2`, `glibc-GREEK7/_GREEK7_OLD/_GREEK_CCITT`,
    `glibc-GOST_19768_74`, `glibc-IEC_P27_1`, `glibc-INIS/_INIS_8/_INIS_CYRILLIC`,
    `glibc-ISO_6937`, `glibc-JUS_I.B1.002`, `glibc-KSC5636`, `glibc-LATIN_GREEK/
    _LATIN_GREEK_1`, `glibc-MSZ_7795.3`, `glibc-NATS_DANO/_NATS_SEFI`,
    `glibc-NF_Z_62_010/_NF_Z_62_010_1973`, `glibc-NS_4551_1/_NS_4551_2`,
    `glibc-PT2`, `glibc-SEN_850200_B/_SEN_850200_C`, `glibc-HP_ROMAN8`,
    `hpux-roma8`. → cross-check for **family F7** and **F6-roman8**.
  - **Known problems (repo readme, checked):** the .ucm/.xml files have known
    issues for **stateful and MBCS** encodings ("mappings … may not be correct for
    the non ibm-*.ucm files"; "the XML format cannot express a stateful character
    set mapping"). Every Task 4 codec is **single-byte or fixed 16-bit**, outside
    the stated problem area, so the caveat does not bite — but the sub-agent
    verifies each table's injectivity and round-trip (§8) rather than trusting the
    file.

**Verdict for Tier 2 codecs (F3, F5-2089): INCLUDE subject to the per-family
licence verification gate (§10); DEFER a family if verification fails.**

### 3.3 Tier 3 — RFC 1345 (IETF, derivable)

Source: RFC 1345, "Character Mnemonics & Character Sets" (Keld Simonsen, June
1992), `https://www.rfc-editor.org/rfc/rfc1345` (checked: full text retrieved).
Structure (checked):

- **§3 Character Mnemonic Table:** mnemonic → ISO 2DIS 10646 code (hex) → long
  descriptive name (e.g. `Pd 00a3 POUND SIGN`).
- **§5 CHARSET TABLES:** per `&charset <name>` block with `&code N` and rows of
  mnemonics — the mnemonic at position *i* is the character at code *N+i* (e.g.
  `&charset BS_4730` / `&code 0` puts `Pd` at 0x23, `DO` at 0x24).
- **Derivation:** join §5 (byte position → mnemonic) with §3 (mnemonic → Unicode
  code point) to yield byte → code point. `??` entries are unmapped; the 0x80-0xFF
  range of the 7-bit sets is left unmapped (Encode returns false, CP-5).

**Licence:** IETF RFC, "Distribution of this memo is unlimited" (BCP 78/79). The
derived table is a factual byte→code-point mapping; attribution is recorded in the
provenance header. **Passes CP-6** (the RFC 1456 / VISCII precedent, Task 1b §2.3
/ Task 3 §3.10).

**Coverage (checked):** RFC 1345 covers "all ISO 646 conforming coded character
sets in the ISO character set registry managed by ECMA according to ISO 2375" and
"almost all graphic coded character sets in the ECMA registry," **excluding**
registry numbers 31, 38, 39, 53, 59, 68, 71, 72, 129, 137. It also covers many
vendor sets (PC codepages, EBCDICs, HP/DEC/Apple). The §3 mnemonic table is "a
selection of characters," so some §5 mnemonics may have no §3 entry — those bytes
are left unmapped and documented, not guessed.

**Verdict for Tier 3 (F7 national variants): INCLUDE via derivation.** The
graphics/OCR/katakana glyph subset of F7 is deferred on **semantic-fitness**
grounds (§3.4), not licence.

### 3.4 F7 graphics / OCR / katakana subset — DEFER (semantic fitness)

A subset of the 65 ISO-IR Mibs are **glyph / font / OCR sets designated via
escape sequences**, not standalone semantic byte→code-point encodings:
JIS_C6220-1969-jp (41, katakana), JIS_C6226-1978 (49), JIS_C6226-1983 (63,
x0208), JIS_C6229-1984 OCR-A/B/B-add/hand/hand-add/kana (67-72). These map bytes
to **glyph shapes** (block elements, OCR font cells), not to semantic Unicode code
points; a standalone `CodePage<char8_t, Mib>` for them would have to invent a
semantic mapping the registry does not define — the same structural concern that
deferred T.61 (Task 1b §2.5) and JIS X 0212 (Task 3 §3.11). RFC 1345 carries them
(licence is fine), but the mapping is not a faithful byte→code-point encoding.
**DEFER** as a known deliberate gap; revisit only if a semantic standalone
definition appears in an open source. The N-class rows (50, 59, 74, 96) and X-class
rows stay excluded/skipped per the triage and are not revisited.

### 3.5 F6 HP / Ventura / Microsoft DTP — DEFER (no checked source)

The twelve non-Adobe DTP Mibs — ISO-8859-1-Windows-3.0/3.1-Latin-1 (2000, 2001),
ISO-8859-2-Windows-Latin-2 (2002), ISO-8859-9-Windows-Latin-5 (2003), hp-roman8
(2004), Ventura-US (2006), Ventura-International (2007), HP-Legal (2017),
HP-Pi-font (2018), HP-Math8 (2019), HP-DeskTop (2021), Ventura-Math (2022),
Microsoft-Publishing (2023) — have **no checked open source**:

- Unicode MAPPINGS carries **none** of these (the ADOBE/ dir has only stdenc /
  symbol / zdingbat; there is no HP/ or VENTURA/ dir — checked).
- icu-data carries **hp-roman8 only** (`glibc-HP_ROMAN8`, `hpux-roma8`); the
  Ventura / HP-Legal / HP-Pi / HP-Math8 / HP-DeskTop / Microsoft-Publishing /
  Windows-3.x-Latin sets are **absent** (checked the ucm listing).
- The vendor publications (Adobe PostScript spec, HP DTP docs, Ventura docs,
  Microsoft publishing) are **not openly licensed** — the same bar that excluded
  the IBM CDRA tables and the HK SAR Government tables (Task 3 §3.12).
- **hp-roman8 (2004)** is the one exception: icu-data carries it (Unicode-3.0,
  gate). It is **INCLUDEd via Tier 2** with the verification gate, moving it out of
  the defer set; the other twelve **DEFER**.

The triage's source note for these ("HP/Adobe/Ventura published tables") names
vendor documents that are not open; no candidate passes CP-6 except roman8 via
icu-data. **DEFER the twelve; INCLUDE roman8 via Tier 2.**

### 3.6 F4 OSD EBCDIC (Fujitsu-Siemens) — DEFER (no source)

MIB 115 (OSD_EBCDIC_DF04_15), 116 (OSD_EBCDIC_DF03_IRV), 117 (OSD_EBCDIC_DF04_1)
are Fujitsu-Siemens mainframe EBCDIC encodings (IANA CSV `:455-460`, checked:
"Please see: https://www.iana.org/assignments/charset-reg/OSD-EBCDIC-…"). The
charset-reg pages are **registration records only, no mapping table** (the PTCP154
precedent, Task 1b §2.2, is the exception, not the rule). Unicode MAPPINGS, icu-data
and RFC 1345 carry **none** of the three (checked). **DEFER** as a known
deliberate gap; revisit only if a Fujitsu-Siemens mapping appears in an open source.

### 3.7 F8 ISO-Unicode-IBM collections — DEFER (semantics unconfirmed)

MIB 1005-1009 (ISO-Unicode-IBM-1261/-1268/-1276/-1264/-1265; "IBM Latin-2, -3,
-5, Extended Presentation Set, GCSGID: 1261…" — IANA CSV `:479-483`, checked). The
triage marks these "U, algorithmic (no table)," but the registry describes them as
**IBM Extended Presentation Sets** (GCSGID graphics-character-set identifiers),
not a stated algorithm. No checked source defines a byte→code-point map for them:
Unicode MAPPINGS carries none; icu-data's `ibm-1004…ibm-1018_P100-1995` files are
IBM code pages / presentation sets whose GCSGID correspondence to 1261/1264/1265/
1268/1276 is **not confirmed**; RFC 1345 carries none. The "algorithmic" claim is
unverified. **DEFER** (sufficient data cannot be confirmed) as a known deliberate
gap; revisit only if the presentation-set semantics are confirmed against an open
source.

### Scope summary

| Verdict | Count | Families / MIBs |
|---|---|---|
| INCLUDE — Tier 1 (Unicode MAPPINGS) | 22 | F1 (16), F2 (4), F6-Adobe (2) |
| INCLUDE — Tier 2 (icu-data, gate) | 53 | F3 (51), F5-2089 (1), F6-hp-roman8 (1) |
| INCLUDE — Tier 3 (RFC 1345 derivation) | 56 | F7 national variants (65 minus the 9 graphics/OCR deferred) |
| **INCLUDE total** | **131** | |
| DEFER — no source / licence gap / semantic fitness | 31 | F4 (3), F5-2015/2016 (2), F6-HP/Ventura/MS (12), F7 graphics/OCR/katakana (9, §3.4), F8 (5) |
| **DEFER total** | **31** | |

(Counts are exact: 131 + 31 = 162, partitioned in §2 with no MIB double-assigned —
2089 belongs to F5 only. The sub-agent resolves the exact MIB→source-file mapping
per codec at generation time and records any per-codec surprise as a defer.)

Registration count after Task 4: `qor_codec` stays **62**; `qor_extracodecs`
grows **0 → 131**.

---

## 4. Baked-in decisions

### 4.1 Module scaffold (new, not delegated — built first)

`src/qor/essentials/text/extracodecs/` (sibling of `codec/`), created before any
codec:

- `purpose.md` (rule of 7 / new-folder rule): records the module's purpose, the
  optional-link semantics (CP-2), the legacy count, and the deferred gaps.
- `CMakeLists.txt`: `set(target qor_extracodecs)`; `add_library(${target} SHARED
  qor_extracodecs.cpp codepages.h codepages/…)`; `include
  "${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake"` and `flags.cmake`;
  `target_compile_definitions(${target} PRIVATE QOR_EXTRACODECS
  qor_pp_ver_major=… qor_pp_ver_minor=… qor_pp_ver_patch=…)`; `target_link_libraries(${target}
  qor_module qor_host qor_reporting qor_codec)` (mirrors `codec/CMakeLists.txt`,
  adding `qor_codec` for `Mib` / `CodePage` / `CodePageRegEntry` /
  `TheCodePageRegistry` / `CodePoint`).
- `qor_extracodecs.cpp`: `qor::Module& ThisModule(void)` with a file-static
  `qor::Module QORModule("Querysoft Open Runtime: Extra Codecs Module", …)` and,
  per codec, a file-static instance + `static qor::CodePageRegEntry< C, qor::Mib::… >
  reg…(&s…);` (mirrors `qor_codec.cpp:13-143`).
- `codepages.h`: aggregator of `#include "codepages/<name>.h"` (mirrors
  `codec/codepages.h`), included by `qor_extracodecs.cpp`.
- `codepages/<name>.h` / `<name>.cpp` + `codepages/tables/<name>.h` per codec.
- **Top-level wiring:** add `add_subdirectory` / the target to the enclosing
  `src/qor/essentials/text/CMakeLists.txt` (or wherever `codec/` is added) so
  `qor_extracodecs` is built; add `qor_extracodecs` to the **test executable's**
  link list so the registrations run in `QORTest`.
- **Optional-link semantics (CP-2):** registrations are static initialisers in a
  shared library, so they run when `qor_extracodecs` is linked/loaded. A consumer
  that links it gets the legacy codecs registered; a consumer that does not sees
  those Mib values present in the enum but unregistered (`GetCodePage(Mib)`
  returns an empty `AnyObject`). Documented in `purpose.md` and the registry
  contract doc. The "registered when linked" case is asserted by the registry
  coverage test (§8); the "empty when not linked" case is a consumer concern,
  documented, not unit-tested (it would need a second executable).

### 4.2 Interface invariants (CP-5, existing behaviour)

- `Encode` returns `false` when `space == nullptr` or `available` is too small;
  `available` decremented by units consumed; `space` advanced.
- Code points **outside the codec's domain** (unmapped) return `false` — CP-5.
  For the 7-bit ISO-IR sets, bytes 0x80-0xFF are unmapped (Encode false); for
  non-injective sets (Adobe), first-match `Decode` is documented.
- `Decode` returns the sentinel **0xFFFD** for input it cannot map, consuming the
  offending bytes; with no input (`chars == nullptr` or `available == 0`) returns
  0xFFFD leaving `available` unchanged (the euckr / windows874 behaviour).
- **No state.** Every Task 4 codec is single-byte (Class S) or fixed 16-bit
  (Class U) — no cross-call state, no framing. This is why they fit while Class X
  does not (CP-1).
- `CodePage<C, Mib>` ctor `(name, MIMEName, aliasArray, aliasCount)`;
  `charset_of<Mib::…>` specialization; `qor_pp_module_interface_gcc(QOR_EXTRACODECS)`
  on the class, `qor_pp_module_interface(QOR_EXTRACODECS)` on members; `// doc:`
  line after the licence header in both `.h` and `.cpp`.
- **Class U (F8 excluded; none in scope are Class U except the deferred F8):**
  the 5 Class U Mibs (1005-1009) are all deferred (§3.7), so **no Class U codec is
  implemented in Task 4**. Every implemented codec is `char8_t` single-byte. (If a
  future task confirms F8 semantics, it would be a `char16_t` transform like UCS-2.)

### 4.3 Twin / alias policy

- None of the Task 4 Mibs is a twin of an existing `qor_codec` codec (the legacy
  sets are distinct registrations). Windows-31J/GB2312/Big5/etc. twins were Task 3.
  Within Task 4, MIB 2012 (PC8-Danish-Norwegian) and MIB 2052 (IBM865) share
  `CP865.TXT`, and MIB 2014 (PC8-Turkish) and MIB 2047 (IBM857) share
  `CP857.TXT` — two separate registrations over one table, each with its own
  Mib/name/aliases (§5 F1).
- Each codec registers its own Mib / name / MIME / aliases from the IANA CSV;
  aliases duplicating the name/MIME are dropped. None of the legacy Mibs has a
  preferred MIME name in the CSV, so the IANA **name** is passed as both `name`
  and `MIMEName` (Task 1b §1 convention).

### 4.4 Derivation policy (Tier 3 / RFC 1345)

- The RFC 1345 derivation (§3.3) is generated by the Task 4 generator (§6): parse
  §5 charset tables (byte position → mnemonic) and §3 (mnemonic → Unicode), join,
  emit `tables/<name>.h`. `??` / unmapped bytes are left unmapped (Encode false);
  the 0x80-0xFF range of 7-bit sets is unmapped.
- Derivations import **only** from RFC 1345 (factual mapping, attribution
  recorded). icu-data's glibc national-set files are a **cross-check**, not a
  source for the RFC-derived tables (avoid mixing licence provenance).
- Raw source files are committed under `tools/codepage-tables/data/` per the
  Task 1 pattern **where the licence permits redistribution**: Unicode MAPPINGS
  (yes), RFC 1345 (yes — unlimited distribution), icu-data (yes — Unicode-3.0).
  The Wikipedia "Code page" articles (CC BY-SA) are **not** used or committed
  (copyleft, §10).

### 4.5 LocalString typedefs

Per included codec, a `LocalString< char8_t, Mib::… >` typedef in
`src/qor/essentials/text/strings/strings.h` at the block before the "Add types
for additional code page support here" comment (`:86`). No collision expected —
the only `SimpleString` collisions are `UCS2String`/`UCS4String` (`strings.h:12-13`),
untouched. Typedefs compile without `qor_extracodecs` linked (§1, §4.1).

### 4.6 Harness

`ScratchUnits = 16` covers single-byte and fixed 16-bit outputs. **No harness
change.**

---

## 5. Per-family codec specifications

Class/file naming follows the repo style (ASCII, no hyphens; class =
`<name>CodePage`). All implemented codecs are `char8_t` single-byte (Class S).
The MIB→source-file mapping is resolved at generation time against the IANA CSV
aliases; the table below groups MIBs by source tier. Where a family spans multiple
source files, the sub-agent picks the file matching the MIB's IANA aliases.

### F1 — IBM PC/DOS (Tier 1, Unicode MAPPINGS `VENDORS/MICSFT/PC/`)

| MIB | IANA name | Source file | Verdict |
|---|---|---|---|
| 2009 | IBM850 | CP850.TXT | INCLUDE |
| 2010 | IBM852 | CP852.TXT | INCLUDE |
| 2011 | IBM437 | CP437.TXT | INCLUDE |
| 2012 | PC8-Danish-Norwegian | CP865.TXT | INCLUDE |
| 2013 | IBM862 | CP862.TXT | INCLUDE |
| 2014 | PC8-Turkish | CP857.TXT | INCLUDE |
| 2046 | IBM855 | CP855.TXT | INCLUDE |
| 2047 | IBM857 | CP857.TXT | INCLUDE |
| 2048 | IBM860 | CP860.TXT | INCLUDE |
| 2049 | IBM861 | CP861.TXT | INCLUDE |
| 2050 | IBM863 | CP863.TXT | INCLUDE |
| 2051 | IBM864 | CP864.TXT | INCLUDE |
| 2052 | IBM865 | CP865.TXT | INCLUDE |
| 2054 | IBM869 | CP869.TXT | INCLUDE |
| 2086 | IBM866 | CP866.TXT | INCLUDE |
| 2087 | IBM775 | CP775.TXT | INCLUDE |

(CP737.TXT / CP874.TXT have no unassigned IANA MIB in scope — CP874 is windows-874
(MIB 2109), already implemented in Task 1; CP737 is unregistered. Recorded, not
implemented.) Algorithm core: the Task 1 single-byte table-lookup shape
(`byteToCodePoint` `std::array<uint32_t, 0x100>` + reverse map for Encode), as
`codepages/windows874.cpp`.

### F2 — IBM EBCDIC clean (Tier 1, Unicode MAPPINGS)

| MIB | IANA name | Source file | Verdict |
|---|---|---|---|
| 2028 | IBM037 | `VENDORS/MICSFT/EBCDIC/CP037.TXT` | INCLUDE |
| 2043 | IBM424 | `VENDORS/MISC/CP424.TXT` | INCLUDE |
| 2044 | IBM500 | `VENDORS/MICSFT/EBCDIC/CP500.TXT` | INCLUDE |
| 2063 | IBM1026 | `VENDORS/MICSFT/EBCDIC/CP1026.TXT` | INCLUDE |

(CP875.TXT — IBM Greek EBCDIC — has no IANA MIB in scope; recorded, not
implemented.) Same single-byte shape as F1.

### F3 — IBM EBCDIC / CCSID remainder (Tier 2, icu-data, gate)

51 MIBs: 2029 (IBM038), 2030-2042 (IBM273/274/275/277/278/280/281/284/285/290/
297/420/423), 2045 (IBM851), 2053 (IBM868), 2055-2062 (IBM870/871/880/891/903/
904/905/918), 2064-2078 (EBCDIC-AT-DE/-AT-DE-A/-CA-FR/-DK-NO/-DK-NO-A/-FI-SE/
-FI-SE-A/-FR/-IT/-PT/-ES/-ES-A/-ES-S/-UK/-US), 2090-2100 (IBM00924/01140-01149),
2102 (IBM1047). Source: icu-data `charset/data/ucm` (or `xml`) files matched by
CCSID/name (`glibc-IBM*`, `glibc-EBCDIC_*`, `hpux-cp1140-1149`). **INCLUDE
subject to the per-family licence verification gate (§10).** Same single-byte
shape; the icu-data file's byte→Unicode pairs populate `byteToCodePoint`.

### F5 — IBM presentation / Thai / 858

| MIB | IANA name | Source | Verdict |
|---|---|---|---|
| 2015 | IBM-Symbols (CPGID 259) | none clean | **DEFER** |
| 2016 | IBM-Thai (CPGID 838) | none clean (not windows-874) | **DEFER** |
| 2089 | IBM00858 (CP858, PC-Multilingual-850+euro) | icu-data `aix-IBM_858` (gate) | **INCLUDE** (Tier 2) |

### F6 — Adobe / DTP publishing

| MIB | IANA name | Source | Verdict |
|---|---|---|---|
| 2005 | Adobe-Standard-Encoding | `VENDORS/ADOBE/stdenc.txt` (reversed format, non-injective) | INCLUDE |
| 2020 | Adobe-Symbol-Encoding | `VENDORS/ADOBE/symbol.txt` (reversed format) | INCLUDE |
| 2004 | hp-roman8 | icu-data `glibc-HP_ROMAN8` / `hpux-roma8` (gate) | INCLUDE (Tier 2) |
| 2000-2003, 2006-2007, 2017-2019, 2021-2023 | Windows-3.x-Latin / Ventura / HP-Legal / HP-Pi / HP-Math8 / HP-DeskTop / Ventura-Math / Microsoft-Publishing | none open | **DEFER** (12) |

Adobe codecs invert the stdenc/symbol table (Unicode→Adobe code → Adobe→Unicode),
record the first-match `Decode` policy for the non-injective entries, and commit
the raw file (distribution granted, §3.1).

### F7 — obsolete ISO-IR national / graphics (Tier 3, RFC 1345 derivation)

65 MIBs. **INCLUDE the national variants** via RFC 1345 derivation (§3.3):
14 (ISO_6937-2-add), 20 (BS_4730), 21 (SEN_8859… SEN_850200_C), 22 (IT), 23 (ES),
24 (DIN_66003), 25 (NS_4551-1), 26 (NF_Z_62-010), 28 (ISO_646.basic:1983),
30 (ISO_646.irv:1983), 31 (NATS-SEFI), 32 (NATS-SEFI-ADD), 33 (NATS-DANO),
34 (NATS-DANO-ADD), 35 (SEN_850200_B), 42 (JIS_C6220-1969-ro), 43 (PT),
44 (greek7-old), 45 (latin-greek), 46 (NF_Z_62-010_(1973)), 47 (Latin-greek-1),
48 (ISO_5427), 51 (INIS), 52 (INIS-8), 53 (INIS-cyrillic), 54 (ISO_5427:1981),
55 (ISO_5428:1980), 56 (GB_1988-80), 58 (NS_4551-2), 60 (PT2), 61 (ES2),
62 (MSZ_7795.3), 64 (greek7), 65 (ASMO_449), 66 (iso-ir-90), 73 (ISO_2033-1983),
77 (ECMA-cyrillic),
78 (CSA_Z243.4-1985-1), 79 (CSA_Z243.4-1985-2), 80 (CSA_Z243.4-1985-gr),
83 (T.101-G2), 86 (CSN_369103), 87 (JUS_I.B1.002), 88 (IEC_P27-1),
89 (JUS_I.B1.003-serb), 90 (JUS_I.B1.003-mac), 91 (greek-ccitt),
92 (NC_NC00-10:81), 93 (ISO_6937-2-25), 94 (GOST_19768-74), 95 (ISO_8859-supp),
97 (latin-lap), 99 (DS_2089), 100 (us-dk), 101 (dk-us), 102 (KSC5636).
**DEFER the graphics/OCR/katakana subset** (§3.4): 41 (JIS_C6220-1969-jp),
49 (JIS_C6226-1978), 63 (JIS_C6226-1983), 67-72 (JIS_C6229-1984 OCR-A/B/B-add/
hand/hand-add/kana) — 9 Mibs, semantic-fitness gap. The sub-agent verifies each
RFC 1345 §5 block yields a faithful byte→code-point map; any block whose §3 join
is too gappy is deferred rather than guessed.

### F8 — ISO-Unicode-IBM collections

| MIB | IANA name | Verdict |
|---|---|---|
| 1005-1009 | ISO-Unicode-IBM-1261/-1268/-1276/-1264/-1265 | **DEFER** (§3.7, semantics unconfirmed) |

---

## 6. Generator extension (`tools/codepage-tables/`)

A new generator (e.g. `gen_task4_codecs.py`, or one per source tier mirroring the
Task 1 family split) parses the checked sources and emits one table header per
codec under `src/qor/essentials/text/extracodecs/codepages/tables/`:

- **Tier 1 Unicode MAPPINGS (Format A):** parse the hex code column → code point;
  fill `byteToCodePoint` (`std::array<uint32_t, 0x100>`). For the **reversed**
  Adobe stdenc/symbol format, invert (Unicode→Adobe → Adobe→Unicode), recording
  the first-match policy for multi-value entries.
- **Tier 2 icu-data (.ucm / UTR #22 XML):** parse the byte→Unicode pairs from the
  matched file; fill `byteToCodePoint`. Prefer the `.xml` (UTR #22) format where
  present (more structured than .ucm). Provenance header records the icu-data file
  path, Unicode-3.0 licence, retrieval date, and the glibc/IBM/HP/AIX derivation
  note.
- **Tier 3 RFC 1345 (derivation):** parse §5 `&charset` blocks (byte position →
  mnemonic) and §3 (mnemonic → Unicode hex), join, emit `byteToCodePoint`; leave
  `??` / unmapped bytes unmapped. Provenance header records RFC 1345 + IETF
  unlimited distribution + retrieval date.

Each generated table carries the provenance-header shape already used in-tree:
`// Source: <URL>, retrieved <date>.` / `// Licence: <text> - check recorded
<date> (CP-6 gate).` (the euckr / windows1250 / decmcs precedent). The generator
emits table, codec `.cpp`, test and doc in one pass where practical, mirroring
`gen_task1_family_bc.py`. Raw sources are committed under
`tools/codepage-tables/data/` per §4.4 (Unicode MAPPINGS, RFC 1345, icu-data all
permit redistribution; the DEC-MCS do-not-commit-raw-file constraint does **not**
apply here — no Task 4 source excludes redistribution).

---

## 7. Wiring — the uniform deliverable set (parent plan §5), instantiated for `qor_extracodecs`

Per codec, instantiated for `QOR_EXTRACODECS`:

0. **Module scaffold first (§4.1):** `extracodecs/purpose.md`, `CMakeLists.txt`,
   `qor_extracodecs.cpp`, `codepages.h`; top-level `add_subdirectory`; test exe
   links `qor_extracodecs`. One **exemplar codec** (suggest IBM437, MIB 2011 —
   Tier 1, simplest) proves the pattern + the optional-link registry test before
   the family work starts.
1. `codepages/<name>.h` + `<name>.cpp` — class per §5, `charset_of<Mib::…>`
   specialization, `qor_pp_module_interface_gcc(QOR_EXTRACODECS)` on the class,
   `qor_pp_module_interface(QOR_EXTRACODECS)` on members, `// doc:` line in both
   files; generated table under `codepages/tables/<name>.h` with the CP-6
   provenance header.
2. `src/qor/essentials/text/extracodecs/CMakeLists.txt` — add the `.cpp` to
   `add_library`.
3. `qor_extracodecs.cpp` — `static qor::…CodePage s…;` +
   `static qor::CodePageRegEntry< char8_t, qor::Mib::… > reg…(&s…);` appended in
   `ThisModule()`.
4. `codepages.h` — add `#include "codepages/<name>.h"`.
5. `src/qor/essentials/text/strings/strings.h` — `LocalString< char8_t,
   Mib::… >` typedef in the block before the "Add types for additional code page
   support here" comment (`:86`).
6. Contract docs under `docs/src/qor/essentials/text/extracodecs/codepages/<name>.md`
   (mirrored paths; the pre-commit `doc-link-check` hook blocks commits with
   MISSING/MISMATCH doc lines).
7. Tests under `test/text/extracodecs/test_<name>codepage.cpp` registered in
   `test/CMakeLists.txt` (no ctest).
8. `extracodecs/purpose.md` — refresh the implemented count and the deferred-gap
   list at the end of each family.
9. **No** `Mib` enum change, **no** harness change, **no** changes to the 62
   committed `qor_codec` codecs (regression surface).

---

## 8. Validation (CP-8)

Per codec, per `docs/codecs_plan.md` §7, using `codepage_harness.h`:

- **Round-trip:** for every code point in the codec's mapped domain, `Encode`
  then `Decode` returns the original. For every byte value in the domain, `Decode`
  then `Encode` returns the original **where the map is injective**; for
  non-injective sets (Adobe) the first-match asymmetry is asserted, not required
  to round-trip. Exhaustive sweeps over 0x00-0xFF are cheap (256 entries).
- **Invalid / unmapped input:** bytes outside the mapped domain (0x80-0xFF for the
  7-bit ISO-IR sets; holes in the IBM tables) return 0xFFFD from `Decode` with the
  consumed count asserted; `Encode` of unmapped code points returns `false`.
- **Registry coverage:** `RegistryResolves< char8_t >(Mib::…, name, MIME,
  aliases)` for every included codec (name/MIME/aliases from the IANA CSV). For
  `qor_extracodecs`, assert the optional-link semantics: registered when the test
  executable links `qor_extracodecs` (the test exe does), empty `AnyObject` when a
  Mib is deferred (present in the enum, unregistered).
- **Golden vectors:** a few known-good strings per codec from the source of truth
  — a Western/Cyrillic/Greek/Arabic string for the IBM code pages (CP037/CP424/
  CP500/CP850…), a national-character string for the RFC 1345 sets, an Adobe
  glyph string for stdenc/symbol. Exact values verified against the source when
  writing each test.
- **Placement / framework:** `test/text/extracodecs/test_<name>codepage.cpp`,
  camelCase cases via `qor_pp_test_case` / `qor_pp_assert_that(...).isTrue()`,
  registered in `test/CMakeLists.txt`. No ctest.
- **Green** = `[OK](n/n)` and exit 0, run from the executable's own build
  directory.

Build and run (Task 0 §9; `cmakebuild` is the only CMake tree):

```powershell
cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug   # after CMakeLists changes
cmake --build cmakebuild --target qor_extracodecs   # one target per command
cmake --build cmakebuild --target QORTest
cd cmakebuild\test\Debug
.\QORTest.exe *> ..\..\..\tmp\extracodecs_test.log  # scratch log, delete when verified
```

TDD discipline (Task 0 §9): research first, one test first, observe RED, then
implement the smallest piece that makes it GREEN; report honestly if RED was not
observed.

---

## 9. Execution order (single sub-agent, one codec at a time)

Sequential — **never fan out parallel sub-agents** (standing instruction; Task 1b
§6 / Task 3 §9). Families ordered so the shared single-byte convention and the
optional-link pattern are proven before the larger families:

1. **Module scaffold + exemplar (IBM437, MIB 2011)** — purpose.md, CMakeLists,
   ThisModule, codepages.h, one Tier 1 codec, the optional-link registry test.
   Proves the pattern end-to-end.
2. **F1 — IBM PC/DOS (16 codecs)** — Tier 1, Unicode MAPPINGS `PC/`. One codec at
   a time; each is the windows874 single-byte shape.
3. **F2 — IBM EBCDIC clean (4 codecs)** — CP037/CP424/CP500/CP1026.
4. **F6-Adobe (2 codecs)** — stdenc/symbol, reversed format, non-injective.
5. **F3 — IBM EBCDIC / CCSID remainder (51 codecs)** — Tier 2, icu-data, with the
   per-family licence verification gate before the family's first table commits.
6. **F5-2089 + F6-roman8 (2 codecs)** — Tier 2, icu-data (aix-IBM_858, HP_ROMAN8).
7. **F7 — ISO-IR national variants (56 codecs)** — Tier 3, RFC 1345 derivation;
   the graphics/OCR subset (9) is deferred, no code written.
8. **Deferrals recorded** — F4 (3), F5-2015/2016 (2), F6-HP/Ventura/MS (12),
    F7 graphics/OCR (9), F8 (5) are recorded in this plan and in the triage as
   known gaps; no code is written for them.

Each step lands the full §7 deliverable set and passes its §8 tests before the
next begins. Registration count and `purpose.md` update at the end of each family.
The 31 deferrals are recorded as known gaps (the same treatment as Class X / CP-1
and T.61 / Task 1b §2.5).

---

## 10. Risks and open items

- **icu-data licence verification gate (F3, F5-2089, F6-roman8):** the repo is
  Unicode-3.0 (checked), but individual files are glibc/IBM/HP/AIX-derived. The
  CP-6 provenance header records the derivation; a **per-family licence
  verification** is run before the family's first table commits. If verification
  fails for a family, that family defers (the Mibs stay present-but-unregistered).
  This is the main open item — resolve before committing any icu-data table.
- **RFC 1345 derivation gaps (§3.3):** the §3 mnemonic table is "a selection";
  some §5 mnemonics may have no §3 entry. Those bytes are left unmapped and
  documented, not guessed. Any §5 block whose join is too gappy is deferred rather
  than guessed.
- **Adobe non-injectivity (§3.1, F6):** stdenc/symbol map some Adobe code points
  to two Unicode values; first-match `Decode` is asserted, not required to
  round-trip. The reversed format is inverted by the generator.
- **7-bit ISO-IR sets (§4.2):** bytes 0x80-0xFF are unmapped (Encode false,
  Decode 0xFFFD); documented per codec, not an error.
- **Wikipedia "Code page" articles (CC BY-SA):** **not used** — copyleft,
  incompatible with the BSL-1.0 repo (the Task 3 haible.de / glibc-LGPL reasoning).
  Recorded as a rejected source, not a defer candidate.
- **IBM CDRA / vendor publications:** not openly licensed; not used (the bar that
  excluded the HK SAR Government tables, Task 3 §3.12).
- **F8 semantics (§3.7):** the "algorithmic" triage claim is unverified; the
  presentation-set (GCSGID) semantics are not confirmed against an open source.
  Deferred; revisit only if confirmed.
- **F7 graphics/OCR subset (§3.4):** deferred on semantic-fitness grounds (glyph
  sets, not standalone semantic encodings) — the T.61 / JIS X 0212 precedent.
  Recorded as a visible decision, not a silent drop; the triage's S classification
  is overridden here for this subset, flagged so it is a visible decision.
- **Optional-link semantics (CP-2):** documented in `purpose.md` and the registry
  contract doc; "registered when linked" asserted by the test (the test exe links
  `qor_extracodecs`); "empty when not linked" is a consumer concern, documented.
- **`purpose.md` staleness:** `codec/purpose.md` (62) is unchanged; the new
  `extracodecs/purpose.md` records the legacy count and gaps.
- **No regression surface:** the 62 committed `qor_codec` codecs are untouched;
  existing tests must stay green.
- **Sequential delegation:** never fan out parallel sub-agents for these codecs.
- **Definitive counts:** 131 INCLUDE / 31 DEFER = 162, partitioned exactly in §2
  (no MIB double-assigned; 2089 belongs to F5 only). The sub-agent still resolves
  the exact MIB→source-file mapping per codec at generation time and records any
  per-codec surprise as a defer (parent plan §8).