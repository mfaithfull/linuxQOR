# Task 1 Implementation Plan: Class S Single-Byte Codecs

Date: 23 Dec 2026
Status: Ready to execute.
Depends on: Task 0 (complete — Mib enum extended, exemplar codecs, generator skeleton, test harness).
Module: `qor_codec` (existing). All codecs use `char8_t` as `C`.
Pattern: Generator-driven, table-backed. Each codec follows the exemplar set in `codepages/isolatin15.{h,cpp}`.

---

## 1. Scope

All Class S (stateless single-byte 8-bit) codecs not yet implemented.
Already done in Task 0: ISO-8859-1, 2, 3, 4, 15.
Remaining: ~28 codecs grouped by family/source.

---

## 2. The pattern (from exemplar)

Every codec produces the same uniform set of files:

| # | File | Purpose |
|---|---|---|
| 1 | `codepages/tables/<name>.h` | Generated `constexpr std::array<uint32_t, 0x100>` byte→code-point table, with provenance header (source, licence, retrieval date). |
| 2 | `codepages/<name>.h` | Class declaration: `class <Name>CodePage : public CodePage<char8_t, Mib::<ENUM>>`, `charset_of` specialization. |
| 3 | `codepages/<name>.cpp` | Constructor (name, MIME, aliases), `Encode` (map lookup, write one byte), `Decode` (table lookup, return code point). |
| 4 | `codepages.h` | Add `#include "codepages/<name>.h"`. |
| 5 | `CMakeLists.txt` | Add `codepages/<name>.cpp` to the source list. |
| 6 | `qor_codec.cpp` | File-static `CodePage<C, Mib>` instance + `CodePageRegEntry<C, Mib>` registration in `ThisModule()`. |
| 7 | `strings.h` | `typedef LocalString<char8_t, Mib::<ENUM>> <Name>String;` in the "Add types" block. |
| 8 | `docs/src/qor/essentials/text/codec/codepages/<name>.md` | Contract doc. |
| 9 | `test/text/codec/test_<name>codepage.cpp` | Round-trip + registry + golden tests. |
| 10 | `test/CMakeLists.txt` | Add test file to the source list. |

**Implementation details (from exemplar):**

- **Header:** `#include "../codepage.h"`. Class inherits `CodePage<char8_t, Mib::XXX>`. Decorated with `qor_pp_module_interface(QOR_CODEC)` / `qor_pp_module_interface_gcc(QOR_CODEC)`. Deleted copy-assign. `charset_of<Mib::XXX>` specialization typedefs the class.
- **Source:** Include `tables/<name>.h` for the byte→code-point array. Build a `std::map<uint32_t, char8_t>` for code-point→byte (inverted) in an anonymous namespace. `Encode` looks up the code point in the map; returns `false` if not found. `Decode` indexes the table by `static_cast<uint8_t>(*chars)`. Sentinel on null/empty input: `CodePoint(0xFFFD)`.
- **Constructor:** `CodePage("IANA-name", "IANA-MIME-name", aliases, count)`. Aliases from the IANA registry.
- **Table:** `constexpr std::array<uint32_t, 0x100>` with `// <character name>` comments. Provenance header per CP-6.
- **Test:** Use `codepage_harness.h` helpers (`EncodeCodePoint`, `DecodeUnits`, `RegistryResolves`). Test cases: registry covers Mib/name/MIME/aliases; every byte decodes and re-encodes; mapped code points round-trip; unmapped code points rejected; null/empty decode returns sentinel; golden vectors from the source of truth.

---

## 3. Codecs in scope

Grouped by source family. Each codec is one delegation unit.

### Family A — ISO-8859 (Unicode MAPPINGS / ISO-IR)

Source: `https://www.unicode.org/Public/MAPPINGS/ISO8859/` (one `.TXT` per variant).
Licence: Unicode, Inc. terms of use (same as the exemplar).

| # | IANA name | Mib enum | Aliases |
|---|---|---|---|
| 1 | ISO-8859-5 (Cyrillic/Latin) | `ISOLatinCyrillic` | `iso-ir-14`, `csISO88595`, `latin5`, `l5` |
| 2 | ISO-8859-6 (Arabic) | `ISOLatinArabic` | `iso-ir-89`, `csISO88596`, `latin6`, `l6` |
| 3 | ISO-8859-7 (Greek) | `ISOLatinGreek` | `iso-ir-126`, `csISO88597`, `latin7`, `l7`, `elot` |
| 4 | ISO-8859-8 (Hebrew/Visual) | `ISOLatinHebrew` | `iso-ir-127`, `csISO88598`, `hebrew` |
| 5 | ISO-8859-9 (Turkish) | `ISOLatin5` | `iso-ir-148`, `csISO88599`, `latin9`, `l9` |
| 6 | ISO-8859-10 (Latin/6) | `ISOLatin6` | `iso-ir-157`, `csISO885910`, `latin6`, `l6` |
| 7 | ISO-8859-13 (Baltic Rim) | `ISOLatin13` | `iso-ir-179`, `csISO885913`, `latin7` |
| 8 | ISO-8859-14 (Celtic) | `ISOLatin14` | `iso-ir-199`, `csISO885914`, `latin8` |
| 9 | ISO-8859-16 (Latin/8) | `ISOLatin16` | `iso-ir-226`, `csISO885916`, `latin10` |

Note: Verify the Mib enum names against `codepagebase.h` before implementing. The enum may use slightly different names for some of these. The sub agent must read the enum and use the correct name.

### Family B — Windows (WHATWG Encoding Standard / encoding-indexes JSON)

Source: WHATWG Encoding Standard tables, machine-readable via the `encoding-indexes` JSON repo.
Licence: WHATWG / CC-BY (check per source).

| # | IANA name | Mib enum | Aliases |
|---|---|---|---|
| 10 | windows-1250 | `Windows1250` | `cp1250`, `MS_CE_LATIN` |
| 11 | windows-1251 | `Windows1251` | `cp1251`, `MS_CYRILLIC` |
| 12 | windows-1252 | `Windows1252` | `cp1252`, `MS_ANSI` |
| 13 | windows-1253 | `Windows1253` | `cp1253`, `MS_GREEK` |
| 14 | windows-1254 | `Windows1254` | `cp1254`, `MS_TURKISH` |
| 15 | windows-1255 | `Windows1255` | `cp1255`, `MS_HEBREW` |
| 16 | windows-1256 | `Windows1256` | `cp1256`, `MS_ARABIC` |
| 17 | windows-1257 | `Windows1257` | `cp1257`, `MS_BALTIC_RIM` |
| 18 | windows-1258 | `Windows1258` | `cp1258`, `MS_VIETNAMESE` |
| 19 | windows-874 | `Windows874` | `cp874`, `MS_THAI` |

### Family C — Other single-byte (various sources)

| # | IANA name | Mib enum | Aliases | Source |
|---|---|---|---|---|
| 20 | KOI8-R | `KOI8R` | `csKOI8R`, `koi8-r` | WHATWG / RFC 1489 |
| 21 | KOI8-U | `KOI8U` | `csKOI8U`, `koi8-u` | WHATWG |
| 22 | TIS-620 | `TIS620` | `iso-ir-166`, `TIS620`, `TIS_620` | Thai Industrial Standard |
| 23 | Macintosh | `Macintosh` | `mac`, `macintosh`, `x-mac-roman` | WHATWG / Apple |
| 24 | VISCII | `VISCII` | `VISCII`, `viscii`, `csVISCII` | Vietnamese standard |
| 25 | PTCP154 | `PTCP154` | `gost6437-74`, `GOST19768-74`, `PTCP154` | Russian GOST |
| 26 | DEC-MCS | `DECMCS` | `DEC`, `MCS`, `DEC-MCS` | DEC Multi-Character Set |
| 27 | T.61-7bit | `ISO102T617bit` | `iso-ir-98`, `T.61-7bit`, `telegraph` | ITU-T T.61 (7-bit) |
| 28 | T.61-8bit | `ISO103T618bit` | `iso-ir-103`, `T.61-8bit`, `telegraph` | ITU-T T.61 (8-bit) |

---

## 4. Delegation plan

**One sub agent per codec, sequential.** Each sub agent receives:
- The codec's IANA name, Mib enum value, aliases, and source URL.
- The exemplar files to follow (`isolatin15.h`, `isolatin15.cpp`, `tables/isolatin15.h`, `test_isolatin15codepage.cpp`).
- The per-codec checklist (section 5).
- Instruction to read `codepagebase.h` to confirm the Mib enum name before writing any file.

**Execution order:** Family A first (all from the same source, same pattern as the exemplar), then Family B (all from WHATWG), then Family C (various). Within each family, order by Mib enum value.

**Why one at a time:** Parallel sub agents cause cache thrashing on this machine. Sequential execution avoids this.

---

## 5. Per-codec checklist

Each sub agent must complete all of the following:

### 5.1 Table generation
- [ ] Identify the source for this codec (Unicode MAPPINGS, WHATWG encoding-indexes, or other).
- [ ] Produce a `constexpr std::array<uint32_t, 0x100>` byte→code-point table.
- [ ] Add the provenance header (source URL, licence text, retrieval date, "GENERATED FILE - DO NOT EDIT").
- [ ] Place in `src/qor/essentials/text/codec/codepages/tables/<name>.h`.
- [ ] Verify every byte 0x00–0xFF is covered. Unmapped bytes (if any) map to `0xFFFD` or a documented sentinel.

### 5.2 Header (`codepages/<name>.h`)
- [ ] Copyright + SPDX + `// doc:` line.
- [ ] Include `../codepage.h`.
- [ ] Class `<Name>CodePage : public CodePage<char8_t, Mib::<ENUM>>` with `qor_pp_module_interface(QOR_CODEC)` decorators.
- [ ] Constructor, deleted copy-assign, destructor.
- [ ] `Encode` and `Decode` overrides.
- [ ] `charset_of<Mib::<ENUM>>` specialization.

### 5.3 Implementation (`codepages/<name>.cpp`)
- [ ] Copyright + SPDX + `// doc:` line.
- [ ] Include `src/configuration/configuration.h`, `<cstdint>`, `<map>`, the header, and the table.
- [ ] Anonymous namespace: aliases array, inverted `std::map<uint32_t, char8_t>` for code-point→byte.
- [ ] Constructor: `CodePage("IANA-name", "IANA-MIME-name", aliases, count)`.
- [ ] `Encode`: lookup in the map; return `false` if not found; write one byte on success.
- [ ] `Decode`: null/empty check → sentinel `CodePoint(0xFFFD)`; table lookup by `static_cast<uint8_t>(*chars)`.

### 5.4 Registration
- [ ] Add `#include "codepages/<name>.h"` to `codepages.h`.
- [ ] Add `codepages/<name>.cpp` to `CMakeLists.txt`.
- [ ] Add file-static instance + `CodePageRegEntry<char8_t, Mib::<ENUM>>` in `qor_codec.cpp`.
- [ ] Add `typedef LocalString<char8_t, Mib::<ENUM>> <Name>String;` in `strings.h`.

### 5.5 Contract doc
- [ ] Create `docs/src/qor/essentials/text/codec/codepages/<name>.md`.
- [ ] Document: IANA name, Mib enum, MIME name, aliases, character repertoire, source, licence, non-injectivity notes (if any).

### 5.6 Test (`test/text/codec/test_<name>codepage.cpp`)
- [ ] Copyright + SPDX.
- [ ] Include the codec header and `codepage_harness.h`.
- [ ] Test case: registry covers Mib/name/MIME/aliases.
- [ ] Test case: every byte 0x00–0xFF decodes and re-encodes (assert `ok`, `units.size() == 1`, byte match).
- [ ] Test case: mapped code points round-trip through Encode.
- [ ] Test case: unmapped code points return `false` from Encode.
- [ ] Test case: null/empty Decode returns `CodePoint(0xFFFD)`.
- [ ] Test case: 2–3 golden vectors from the source of truth.
- [ ] Add test file to `test/CMakeLists.txt`.

### 5.7 Build and run
- [ ] Build the `qor_codec` target.
- [ ] Build the `QORTest` target.
- [ ] Run the test executable from its build directory.
- [ ] Confirm `[OK](n/n)` and exit 0.

---

## 6. Integration after all codecs

After all 28 codecs are implemented and tested:

1. **Full build:** `cmake --build` the entire project. Confirm no compilation errors.
2. **Full test suite:** Run `QORTest` from its build directory. Confirm all codec tests pass.
3. **Registry coverage audit:** Verify every in-scope Mib resolves via `GetCodePage`, `GetCodePageByName`, `GetCodePageByMIME`, `GetCodePageByAlias`.
4. **Update `docs/codecs_plan.md`:** Mark Task 1 as complete. Update any counts or status notes.
5. **Update `memory-bank/now.md`:** Check off the Task 1 items.

---

## 7. Risks and notes

- **Non-injective single-byte sets:** Some sets map multiple bytes to one code point. The `Decode` table uses first-match (the table index is the byte value, so the lookup is deterministic). The `Encode` map is code-point→byte; if multiple bytes map to the same code point, the map keeps the last-inserted (or first, depending on construction order). Document the asymmetry in the contract doc.
- **Non-total maps:** Codecs that don't cover all 256 bytes (e.g., T.61-7bit which uses only 7 bits) — bytes outside the defined range map to a sentinel or are documented as unmapped. `Encode` returns `false` for unmapped code points.
- **Mib enum name verification:** The sub agent must read `codepagebase.h` and confirm the exact Mib enum name before writing any file. The names in section 3 are approximate; the enum is the source of truth.
- **Source licence:** Each family has a different source. The sub agent must record the licence in the table's provenance header (CP-6 gate).
- **T.61-7bit and T.61-8bit:** These are 7-bit and 8-bit variants of the same telegraph character set. The 7-bit variant only uses bytes 0x00–0x7F; the 8-bit variant uses the full 0x00–0xFF range. Verify the table covers the correct range.