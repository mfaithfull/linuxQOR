# Task 0 — Codec Foundation: Detailed Implementation Plan

Date: 23 Dec 2026
Parent plan: `docs/codecs_plan.md` (A9 — Codepage completeness), §6 Task 0, decisions CP-1…CP-8.
Status: ready to execute. Task 0 is **not delegated**; it fixes the pattern every later family task follows.

---

## 1. Deliverables and acceptance

Task 0 produces five things (`docs/codecs_plan.md` §6). Each has an acceptance check:

| # | Deliverable | Location | Acceptance |
|---|---|---|---|
| D1 | Definitive triage table: every in-scope IANA entry → class (S/U/D/X/N) and module | `docs/codecs_triage.md` (committed) | Every CSV row classified; S/U/D rows carry module (`qor_codec` / `qor_extracodecs`); X/N rows record the CP-1/CP-2 exclusion reason |
| D2 | `Mib` enum extension to the complete in-scope list | `src/qor/essentials/text/codec/codepagebase.h` | Every S/U/D MIB in the triage table has an enum value; no existing value renumbered |
| D3 | Generator skeleton + provenance-header format | `tools/codepage-tables/` | Skeleton runs on real data; provenance header carries source, licence, retrieval date (CP-6 gate) |
| D4 | Exemplar codecs, one per class | `src/qor/essentials/text/codec/codepages/` | ISO-8859-15 (S), UTF-16LE (U), EUC-KR (D), UTF-7 (CP-3); each passes the full per-codec deliverable set (§5 of parent plan) |
| D5 | Round-trip + registry test harness, `LocalString` typedef pattern documented | `test/text/codec/` + `strings.h` block | Harness green for all four exemplars; typedef pattern recorded |

After Task 0 the sequencing is: source spike (WHATWG, one session) → Tasks 1/2/3 (parallelisable) → Task 4 (independent).

---

## 2. Referenced sources

### 2.1 IANA Character Sets registry (downloaded)

- File: `tools/codepage-tables/data/character-sets-1.csv` (committed, 40,898 bytes, retrieved 23 Dec 2026).
- Origin: `https://www.iana.org/assignments/character-sets/character-sets-1.csv`.
- Shape: ~160 rows, MIB 3…2260. Columns: `Preferred MIME Name, Name, MIBenum, Source, Reference, Aliases, Note`. Aliases are newline-separated inside quoted fields (CSV multi-line quoting — the parser must handle embedded newlines).
- This is the skeleton/vocabulary source: MIB numbers, MIME names, names, aliases. It is **not** the encode/decode table source (that is per-family, §4 of parent plan).
- Licence: IANA registry data — record the retrieval and licence basis in every derived table's provenance header (CP-6).

### 2.2 Table sources (for exemplars and later tasks)

| Exemplar / family | Source | Licence gate |
|---|---|---|
| ISO-8859-15 (S exemplar) | ISO 8859-15 table / Unicode public mapping (256 entries) | Check before commit (CP-6) |
| EUC-KR (D exemplar) | KS X 1001 (public standard tables, ~2,874 entries) | Check before commit (CP-6) |
| UTF-16LE / UTF-7 (U exemplars) | Algorithmic, no table. UTF-7 goldens: RFC 2152 examples; UTF-16 goldens: RFC 2781 | n/a |
| Spike (after Task 0, before Task 1) | WHATWG Encoding Standard machine-readable indexes (`encoding-indexes` JSON repo, `https://github.com/whatwg/encoding`) — covers windows-125x/874, ISO-8859-2/4/5/6/7/8/10/13/14/15/16, KOI8-R/U, macintosh, Shift_JIS, GB18030 | Single licence check for ~30 entries |
| Tasks 3/4 (deferred into each task) | CJK: JIS/KS/GB standard tables; IBM: IBM published tables / Unicode EBCDIC mappings; obsolete ISO-IR: RFC 1345 | Per-family, CP-6 hard gate |

### 2.3 In-tree references (the pattern to follow)

| Concern | File |
|---|---|
| `Mib` enum, `AbstractCharacterCodec`, `CodePageBase` | `src/qor/essentials/text/codec/codepagebase.h` |
| `CodePage<C, Mib>` ctor `(name, MIMEName, aliasArray, aliasCount)`, `charset_of<Mib>` trait | `src/qor/essentials/text/codec/codepage.h` |
| Registry (Mib-keyed + name/alias/MIME indexes, `AnyObject` on miss) | `src/qor/essentials/text/codec/codepageregistry.h` / `.cpp` |
| `CodePageRegEntry<C, M>` (register in ctor, unregister in dtor) | `src/qor/essentials/text/codec/codepageregentry.h` |
| Registration site: file-static pages + entries in `ThisModule()` | `src/qor/essentials/text/codec/qor_codec.cpp:13-37` |
| Class S exemplar pattern (byte→cp array + cp→byte map, first-match) | `src/qor/essentials/text/codec/codepages/isolatin2.h` / `.cpp` |
| Class U exemplar pattern (surrogate-aware, `char16_t`) | `src/qor/essentials/text/codec/codepages/utf16.h` / `.cpp` |
| Umbrella header | `src/qor/essentials/text/codec/codepages.h` |
| `LocalString` typedef block ("Add types for additional code page support here") | `src/qor/essentials/text/strings/strings.h:30-36` |
| `encoding_of` defaults (char8_t→UTF8, char16_t→UTF16, char32_t→UTF32, char→ASCII) | `src/qor/essentials/text/abstractstring.h:51-73` |
| Generator pattern + generated-header shape | `tools/ucd-tables/gen_ucd_tables.py` (header emitted at lines 1430-1432) |
| Existing round-trip tests | `test/text/codec/test_iso_roundtrip.cpp`, `test_codepageregistry.cpp` |
| Test registration | `test/CMakeLists.txt:80-88` (sources), `:106-126` (links incl. `qor_codec`) |
| Module CMake | `src/qor/essentials/text/codec/CMakeLists.txt` |
| Folder purpose | `src/qor/essentials/text/codec/purpose.md` |

---

## 3. Current state (verified inventory)

- **`Mib` enum** (`codepagebase.h:13-123`): `C = 0`, `ASCII = 3`, then **implicit values 4…106** (one per IANA MIB 4…106, including the X/N entries that happen to sit in that range), then `Unicode = 1000`, `UTF16 = 1015`, `UTF32 = 1017`. The enum values **are** the IANA MIB numbers and are used as registry keys — they must never be renumbered.
- **9 registered codecs** (`qor_codec.cpp:17-35`): C (`char`), ASCII (`char`), UTF-16 (`char16_t`, Mib 1015), UTF-32 (`char32_t`, Mib 1017), ISO-8859-1/2/3/4 (`char8_t`, Mibs 4/5/6/7), UTF-8 (`char8_t`, Mib 106).
- **Character-type convention**: single-byte sets use `char8_t`; 16-bit code units use `char16_t`; 32-bit use `char32_t`; C/ASCII use `char`. The `C` type stays a code unit, never an octet (parent plan §8 endianness risk).
- **Registry**: `TheCodePageRegistry()` exported via `qor_pp_module_interface(QOR_CODEC)`, implemented in `codepageregistry.cpp`; `Register/Unregister/GetCodePage/GetCodePageByName/GetCodePageByAlias/GetCodePageByMIME`; a miss returns `AnyObject::EmptyObject()` (this is the optional-link semantics consumers will see for unregistered Mibs, CP-2).
- **Export macros**: classes carry `qor_pp_module_interface_gcc(QOR_CODEC)`; members carry `qor_pp_module_interface(QOR_CODEC)` (see `isolatin2.h:12-21`). `QOR_CODEC` is a PRIVATE compile definition of `qor_codec` only.
- **Test harness**: codec tests live in `test/text/codec/`, are compiled into the single `QORTest` executable via the `add_executable` source list in `test/CMakeLists.txt:80-88`, and link `qor_codec` (`:108` Linux, `:119` Windows). TDD framework: `qor_pp_test_case(name) { … }` with `qor_pp_assert_that(expr).isTrue();` / `.isEqualTo(x);` (`src/qor/tdd/tdd.h`).
- **Build tree**: the only CMake tree is `cmakebuild` (generator Visual Studio 17 2022, platform x64, `CMAKE_BUILD_TYPE=Debug`). `QORTest.exe` lands in `cmakebuild\test\Debug\`.

---

## 4. D1 — Triage table

Produce `docs/codecs_triage.md`, committed next to `docs/codecs_plan.md`. Columns: `MIB | Preferred MIME Name | Name | Aliases | Class | Module | Table source (for later tasks)`. Classify every row of the downloaded CSV; ranges below are a **seed** — verify each row against `tools/codepage-tables/data/character-sets-1.csv` and the §2 rules of the parent plan before committing.

### 4.1 Classification rules (parent plan §2, verbatim intent)

- **S** — stateless single-byte 8-bit: byte ↔ code point table lookup. Fits as-is.
- **U** — Unicode transform, fixed code unit (endianness variants are separate Mibs). UTF-7/UTF-7-IMAP are U **with the CP-3 one-code-point-per-sequence restriction**.
- **D** — self-synchronizing multi-byte (DBCS/variable): lead/trail ranges let a decoder at a character boundary consume the sequence from `available` with no prior state.
- **X** — stateful across the stream (escape/compression): **excluded, do not implement, not deferred** (CP-1). Recorded as a known deliberate gap.
- **N** — not a codec / degenerate (mnemonics, identity, invariant placeholder, graphics/videotex sets): skip.

### 4.2 Seed classification

**Class S — modern (`qor_codec`)**

| MIB | Entry | Note |
|---|---|---|
| 3, 4, 5, 6, 7 | US-ASCII, ISO-8859-1…4 | already implemented |
| 8, 9, 10, 11, 12, 13 | ISO-8859-5…10 | Task 1 |
| 109, 110, 111, 112 | ISO-8859-13, -14, -15, -16 | Task 1 (111 is the S exemplar) |
| 15 | JIS X 0201 | Task 1 |
| 75, 76 | T.61-7bit, T.61-8bit | Task 1 |
| 2008 | DEC-MCS | Task 1 |
| 2027 | macintosh | Task 1 |
| 2082 | VISCII | Task 1 (2083 VIQR: see flagged) |
| 2084, 2088 | KOI8-R, KOI8-U | Task 1 |
| 2103 | PTCP154 | Task 1 |
| 2109, 2250–2258, 2259 | windows-874, windows-1250…1258, TIS-620 | Task 1 |

**Class U — modern (`qor_codec`)**

| MIB | Entry | Note |
|---|---|---|
| 1000 | ISO-10646-UCS-2 (`Unicode` in enum, no codec yet) | Task 2 |
| 1001 | ISO-10646-UCS-4 | Task 2 |
| 1012 | UTF-7 | Task 2 + **exemplar, CP-3** |
| 1013, 1014 | UTF-16BE, UTF-16LE | Task 2 (1014 is the U exemplar) |
| 1015, 1017 | UTF-16, UTF-32 | already implemented |
| 1016 | CESU-8 | Task 2 |
| 1018, 1019 | UTF-32BE, UTF-32LE | Task 2 |
| 1021 | UTF-7-IMAP | Task 2, CP-3 |

**Class D — modern (`qor_codec`)**

| MIB | Entry | Note |
|---|---|---|
| 17, 18 | Shift_JIS, EUC-JP | Task 3 |
| 36, 38 | KS C 5601-1987, EUC-KR | Task 3 (38 is the D exemplar) |
| 57, 2025 | GB 2312-80, GB2312 | Task 3 |
| 98 | JIS X 0212-1990 | Task 3 |
| 113, 114 | GBK, GB18030 | Task 3 |
| 2024 | Windows-31J | Task 3 |
| 2026, 2101 | Big5, Big5-HKSCS | Task 3 |

**Class S — legacy (`qor_extracodecs`, Task 4)**

- IBM EBCDIC/PC/DOS family: 115–117 (OSD EBCDIC), 2009–2016, 2028–2043, 2044–2063, 2064–2078 (EBCDIC-* national sets), 2086, 2087, 2089, 2090, 2091–2100, 2102.
- Obsolete ISO-IR national/graphics sets: 20–26, 28, 30–35, 41–49, 51–56, 58, 60–66, 67–73, 77–80, 83, 86–95, 97, 99–102.
- Publishing/DTP sets: 2000–2007 (Windows 3.x Latin variants, hp-roman8, Adobe-Standard, Ventura-US/International), 2017–2023 (HP-Legal/Pi-font/Math8/DeskTop, Adobe-Symbol, Ventura-Math, Microsoft-Publishing).

**Class U — legacy (`qor_extracodecs`, Task 4)**

- 1005–1009 ISO-Unicode-IBM-1261/1268/1276/1264/1265 (IBM presentation sets, IBM family per CP-2).

**Class X — excluded (CP-1), no codec, no registration**

16 (JIS_Encoding), 37 (ISO-2022-KR), 39 (ISO-2022-JP), 40 (ISO-2022-JP-2), 104 (ISO-2022-CN), 105 (ISO-2022-CN-EXT), 1011 (SCSU), 1020 (BOCU-1), 2085 (HZ-GB-2312), 2105 (KOI7-switched), 2108 (CP51932).

**Class N — skip**: 29 (INVARIANT), 50 (BS_viewdata), 59 (videotex-suppl), 74 (ANSI_X3.110/NAPLPS), 96 (ISO_10367-box), 118 (ISO-11548-1), 2079 (UNKNOWN-8BIT), 2080 (MNEMONIC), 2081 (MNEM).

### 4.3 Flagged rows — implementor decides before committing the table

| MIB | Entry | Question |
|---|---|---|
| 19 | Extended_UNIX_Code_Fixed_Width_for_Japanese | Fixed-width 2-byte (leads 00/A0–FF) — D, likely modern Japanese family; confirm and assign |
| 27 | ISO-10646-UTF-1 | Escape-based code-space switching → X? (already in enum; keep value, no codec) |
| 56 | GB_1988-80 | 7-bit ASCII national variant → S legacy ISO-IR |
| 81/82, 84/85 | ISO-8859-6-E/-I, -8-E/-I | RFC 1556 transfer encodings — confirm S vs 7-bit restriction |
| 95 | ISO_8859-supp (latin1-2-5) | Confirm S vs degenerate |
| 103 | UNICODE-1-1-UTF-7 | UTF-7 structure (RFC 1642) → U with CP-3 shape; module? |
| 1002, 1003, 1004 | ISO-Unicode collections (Basic/Latin1/J-1) | U; module (modern vs legacy)? |
| 1010 | UNICODE-1-1 | 16-bit Unicode (RFC 1641) → U; module? |
| 119 | KZ-1048 | Modern Kazakh standard — not IBM/ISO-IR/DTP; module? |
| 2083 | VIQR | Sequence-per-code-point like UTF-7 (RFC 1456) — confirm stateless + CP-3 shape |
| 2104 | Amiga-1251 | windows-1251 variant — module? |
| 2106, 2107 | BRF, TSCII | Confirm structure (escape-based → X?) |

### 4.4 Counts

The parent plan's ≈60 modern / ≈40 legacy split is approximate; the committed table finalises it. Count S/U/D rows per module when writing the table and record the totals in the table header.

---

## 5. D2 — `Mib` enum extension

File: `src/qor/essentials/text/codec/codepagebase.h`.

1. **Never renumber existing values.** The implicit chain `ISOLatin1 = 4 … UTF8 = 106` and the explicit `Unicode = 1000`, `UTF16 = 1015`, `UTF32 = 1017` are registry keys; shifting them breaks every registered codec and every `Mib` literal in the tree.
2. **Add explicit numeric values for every S/U/D MIB** from the committed triage table that is missing, e.g. `ISOLatin13 = 109, …, ISOLatin16 = 112`, `UTF7 = 1012`, `UTF16BE = 1013`, `UTF16LE = 1014`, `UCS4 = 1001`, `CESU8 = 1016`, `UTF32BE = 1018`, `UTF32LE = 1019`, `Windows31J = 2024`, `GB2312 = 2025`, `Big5 = 2026`, `Big5HKSCS = 2101`, the IBM/ISO-IR/DTP legacy values, etc. Give every new value an explicit `= <MIB>` initialiser so the vocabulary cannot drift from the table.
3. **Exemplar values needed now**: `ISOLatin15 = 111`, `UTF16LE = 1014`, `UTF7 = 1012`. (`EUCKR = 38` already exists.)
4. **X/N**: add no new values (CP-1 excludes them; the handful already present in the 4…106 range stay untouched). Presence in the enum ≠ registration (CP-2) — document this in the enum's contract doc.
5. **Naming**: follow the existing style (e.g. `ISOLatin15`, `UTF16LE`, `UTF7`, `Windows31J`, `KOI8R`, `KOI8U`, `TIS620`, `VISCII`, `PTCP154`, `DECMCS`, `Macintosh`). Keep names ASCII, no hyphens.
6. **Doc**: `codepagebase.h` carries `// doc: docs/src/qor/essentials/text/codec/codepagebase.md` — read it before editing and update it in the same change if the contract (enum is the shared vocabulary; values are MIB numbers; presence ≠ registration) is affected.

---

## 6. D3 — Generator skeleton and provenance format

Build `tools/codepage-tables/` mirroring `tools/ucd-tables/`:

- `tools/codepage-tables/gen_codepage_tables.py` — Python 3, CLI in the style of `gen_ucd_tables.py` (`--source`, `--family`, `--out`; no task-encoding defaults). Inputs: the committed IANA CSV (`tools/codepage-tables/data/character-sets-1.csv`) for MIB/name/alias vocabulary, plus the per-family table source. Output: one generated header per codec under `src/qor/essentials/text/codec/codepages/tables/<codec>.h`. Each generated table header is `#include`d by exactly one translation unit (its codec's `.cpp`), the same inclusion pattern as `codepages/utf8table.h`.
- **Provenance header format** (extends the `gen_ucd_tables.py:1430-1432` shape with the CP-6 licence gate):

  ```cpp
  // GENERATED FILE - DO NOT EDIT.
  // Regenerate with tools/codepage-tables/gen_codepage_tables.py --family <family> --source <source>.
  // Source: <source name, URL/repo, retrieval date>.
  // Licence: <licence> — check recorded <date> (CP-6 gate).
  ```

  No table is committed without a recorded licence check (CP-6 hard gate).
- **Tool doc + index** (repo convention, `memory-bank/techContext.md` "Reusable tooling tree"): write `memory-bank/tools/codepage-tables/tool.md` (`Type: Tool`, `Scripts:` with `File:`/`Usage:`/`LastRun:`/`Output:`) and add an entry to `memory-bank/tools.md` (`UseWhen` / `Scope` / `File:`). Read the index before writing anything new; do not clone an existing tool's shape — refine.
- **New-folder rule**: `codepages/tables/` is a new `src/` folder → it gets a `purpose.md` (rule of 7). Decide and record whether the generation contract lives in `tables/purpose.md` or in the codec module's doc.
- **Skeleton scope for Task 0**: argument parsing, CSV vocabulary read, provenance header emission, one working family source producing one real table (the exemplar tables in §7). The WHATWG spike (after Task 0) generalises the skeleton to the ~30 WHATWG-covered entries; it is **not** part of Task 0.

---

## 7. D4 — Exemplar codecs (one per class)

Each follows the uniform per-codec deliverable set (`docs/codecs_plan.md` §5): `.h` + `.cpp` with `// doc:` line, CMakeLists entry, `CodePageRegEntry` registration in `ThisModule()`, `LocalString` typedef, contract doc, round-trip + registry test. All four land in `qor_codec` (modern); none in `qor_extracodecs`.

### 7.1 ISO-8859-15 — Class S (MIB 111)

- Files: `codepages/isolatin15.h` / `.cpp` (naming follows the `isolatin1/2` family; note `iso8859-3.cpp` uses the hyphen style — pick one, be consistent).
- Class: `ISOLatin15CodePage : public CodePage< char8_t, Mib::ISOLatin15 >`, `qor_pp_module_interface_gcc(QOR_CODEC)` on the class, `qor_pp_module_interface(QOR_CODEC)` on members; `charset_of<Mib::ISOLatin15>` specialization.
- Ctor: `CodePage("ISO-8859-15", "ISO-8859-15", aliases, N)` — aliases from the CSV row (`ISO_8859-15`, `Latin-9`, `csISO885915`).
- Tables: 256-entry byte→code-point array + code-point→byte inverse map, first-match policy documented for any non-injective positions (ISO 8859-15 differs from 8859-1 in 28 positions). Generator-produced from the ISO/Unicode source with licence check (CP-6), or hand-written with the same provenance header.
- `Encode` returns `false` for unmapped code points (CP-5 existing behaviour); `Decode` returns the existing sentinel on invalid input.

### 7.2 UTF-16LE — Class U (MIB 1014)

- Files: `codepages/utf16le.h` / `.cpp`. Class `UTF16LECodePage : public CodePage< char16_t, Mib::UTF16LE >`; `charset_of<Mib::UTF16LE>`.
- Algorithm: surrogate-aware like `utf16.cpp` (replacement char 0xFFFD, surrogate pair composition/decomposition, `available` checks). The `C` type stays the code unit; endianness is handled internally (parent plan §8): on the LE variant the code units are written/read in little-endian order, the BE variant (Task 2) byte-swaps each unit internally.
- Goldens: RFC 2781 examples.
- No table.

### 7.3 EUC-KR — Class D (MIB 38, enum value already present)

- Files: `codepages/euckr.h` / `.cpp`. Class `EUCKRCodePage : public CodePage< char8_t, Mib::EUCKR >`; `charset_of<Mib::EUCKR>`.
- Structure: 1-byte ASCII (0x00–0x7F) + 2-byte sequences (lead 0xA1–0xFE, trail per KS X 1001). `Decode` consumes the whole sequence from `available` via range checks — stateless, no cross-call state (this is what makes D fit, parent plan §2).
- Table: KS X 1001 (~2,874 entries) from a public standard source, licence-checked (CP-6). Generator-produced by the D3 skeleton (first multi-byte table the skeleton must emit — it proves the skeleton handles 2-byte maps, not just 256-entry single-byte maps).
- Truncated input returns the existing sentinel; test it.

### 7.4 UTF-7 — Class U with CP-3 (MIB 1012)

- Files: `codepages/utf7.h` / `.cpp`. Class `UTF7CodePage : public CodePage< char8_t, Mib::UTF7 >`; `charset_of<Mib::UTF7>`.
- Algorithm: RFC 2152 — base64 shifted runs delimited by `+` … `-` (set B), `&-` for literal `&`. **Stateless**: a shifted sequence terminates at a non-set-B character or an explicit `-`, both in-stream (CP-3).
- **CP-3 restriction**: the qor encoder emits one code point per sequence, so round-trip is exact; decoding a grouping encoder's multi-code-point sequences (RFC's own `+ZeVnLIqe-` encodes three Han characters) is a documented limitation, not a statefulness problem. Record it in the contract doc.
- Goldens: RFC 2152 examples (single-code-point sequences); the multi-code-point example is asserted as a documented limitation.
- No table. UTF-7-IMAP (MIB 1021, `&` shift char) is Task 2, same shape.

### 7.5 Registration and wiring (all four)

- `qor_codec.cpp`: add `static qor::…CodePage s…;` + `static qor::CodePageRegEntry< C, qor::Mib::… > reg…(&s…);` following `:17-35`.
- `codepages.h`: add the four `#include "codepages/<name>.h"` lines.
- `src/qor/essentials/text/codec/CMakeLists.txt`: add the four `.cpp` files to `add_library`.
- `strings.h` typedef block (`:35` "Add types for additional code page support here"): `typedef LocalString< char8_t, Mib::ISOLatin15 > ISOLatin15String;`, `typedef LocalString< char16_t, Mib::UTF16LE > UTF16LEString;`, `typedef LocalString< char8_t, Mib::UTF7 > UTF7String;`, `typedef LocalString< char8_t, Mib::EUCKR > EUCKRString;` — the `C` type must match the codec's `C`. (The `encoding_of` override comment at `strings.h:15-25` applies to `SimpleString`/`CodeString` extensions; `LocalString` typedefs pass the Mib explicitly, so no `encoding_of` override is needed — note this in the typedef-pattern doc, D5.)
- Contract docs: `docs/src/qor/essentials/text/codec/codepages/<name>.md` for each; add the `// doc:` line after the license header in every new `.h`/`.cpp` (the pre-commit `doc-link-check` hook blocks commits with MISSING/MISMATCH/DUPLICATE doc lines).
- Update `src/qor/essentials/text/codec/purpose.md` (implemented count 9 → 13; note the exemplars prove the pattern).

---

## 8. D5 — Test harness and typedef pattern

### 8.1 Harness

Location: `test/text/codec/` (mirrors `src/`), file names `test_<thing>.cpp`, camelCase case names. Built into `QORTest` by adding the file to the `add_executable` source list in `test/CMakeLists.txt` (next to `:80-88`). No ctest.

Provide a shared, header-only harness (e.g. `test/text/codec/codepage_harness.h`) instead of per-codec copy-paste, implementing the parent plan §7 rules:

1. **Code-point round-trip**: for every code point in the codec's mapped domain, `Encode` then `Decode` returns the original.
2. **Byte round-trip**: for every byte value in the domain, `Decode` then `Encode` returns the original **where the map is injective**; for non-injective sets assert the first-match asymmetry, not round-trip.
3. **Registry coverage**: every in-scope Mib resolves via `GetCodePage(Mib)`, `GetCodePageByName`, `GetCodePageByMIME`, `GetCodePageByAlias` (pattern: `test_codepageregistry.cpp:112-127`).
4. **Golden vectors**: a few known-good strings per codec from the source of truth (RFC 2152 for UTF-7; RFC 2781 for UTF-16; WHATWG/standard tables for single-byte and CJK).
5. **Sentinel/truncation**: truncated or invalid input returns the existing sentinel (assert, per CP-5).

Per-codec test files (`test_isolatin15codepage.cpp`, `test_utf16codecpage.cpp`, `test_euckrcodepage.cpp`, `test_utf7codecpage.cpp`) use the harness. Assertions chain a proposition: `qor_pp_assert_that(expr).isTrue();`. Assert on observable API state, not internals.

### 8.2 Typedef pattern doc

Record the `LocalString` typedef pattern (D5) — where the block lives (`strings.h:30-36`), the `C`-type-must-match-the-codec rule, and why no `encoding_of` override is needed for explicit-Mib `LocalString` typedefs — in the codec module's doc tree (e.g. `docs/src/qor/essentials/text/codec/codepages.md` or a dedicated note), so Tasks 1–4 follow it without re-deriving.

---

## 9. Build commands and verification

All from the repo root; `cmakebuild` is the only CMake tree (never configure `build/`).

```powershell
# 1. Regenerate after any CMakeLists.txt change (codec CMakeLists + test CMakeLists both change in Task 0)
cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug

# 2. Build one target per command (two simultaneous builds race on generated artifacts)
cmake --build cmakebuild --target qor_codec
cmake --build cmakebuild --target QORTest

# 3. Run from the executable's own build directory; capture stdout AND stderr
cd cmakebuild\test\Debug
.\QORTest.exe *> ..\..\..\tmp\codec_test.log   # scratch log in tmp/ (gitignored), delete when verified
# Green = "[OK](n/n)" in output AND shell exit code 0. Grep the log for FAIL / OK( / case names.
```

Verification gates for Task 0:

- `qor_codec` builds clean (export macros resolve; `QOR_CODEC` is PRIVATE to the target).
- `QORTest` builds and runs green `[OK](n/n)` exit 0, including the four exemplar round-trip/registry cases and the existing codec tests (no regression).
- The generator skeleton runs and emits at least one committed table with a complete provenance header (source, licence, retrieval date).
- Every new/edited `src/` file carries its `// doc:` line (pre-commit `doc-link-check` hook).
- `docs/codecs_triage.md` committed; `Mib` enum values match the table's MIB column; no existing enum value renumbered.
- TDD discipline: research first, one test first, observe RED, then implement the smallest piece that makes it GREEN; report honestly if RED was not observed.

---

## 10. Out of scope for Task 0

- The `qor_extracodecs` module (Task 4): location `src/qor/essentials/text/extracodecs/`, target `qor_extracodecs`, compile definition `QOR_EXTRACODECS`, links `qor_module qor_host qor_reporting qor_codec`, own `ThisModule()` + file-static `CodePageRegEntry` objects, optional-link semantics (CP-2), needs its own `purpose.md`.
- The WHATWG source spike (one session, after Task 0, before Task 1).
- Tasks 1–4 codec families.

## 11. Open items to confirm while executing

1. Flagged triage rows (§4.3) — decide each before committing `docs/codecs_triage.md`.
2. Whether `codepages/tables/` gets its own `purpose.md` or the generation contract folds into the codec module doc (§6).
3. Exemplar table sources and licence checks (ISO 8859-15, KS X 1001) — CP-6 gate before committing any table.
4. Whether X-class Mibs missing from the enum (SCSU, BOCU-1, HZ, KOI7-switched, CP51932) should be added as vocabulary-only values — default in this plan: **do not add** (CP-1 excludes them; the enum covers the S/U/D work vocabulary).