# Codecs triage table (A9 — Task 0, D1)

Date: 23 Dec 2026

Definitive per-entry classification of every row of the IANA Character Sets registry
(`tools/codepage-tables/data/character-sets-1.csv`, retrieved 23 Dec 2026). Class is a
property of the encoding structure (parent plan `docs/codecs_plan.md` §2); the module is
`qor_codec` (modern) or `qor_extracodecs` (legacy, optional link, CP-2). X rows are
excluded per CP-1 (stateful, not deferred); N rows are skipped (degenerate).

## Totals

| Class | qor_codec | qor_extracodecs | total |
|---|---|---|---|
| S | 38 | 157 | 195 |
| U | 17 | 5 | 22 |
| D | 14 | 0 | 14 |
| X (excluded, CP-1) | — | — | 14 |
| N (skipped) | — | — | 13 |
| **All rows** | | | **258** |

The plan's ≈60 modern / ≈40 legacy split is approximate; this table finalises it.
Modern (qor_codec) S+U+D = 69; legacy (qor_extracodecs) S+U = 162.

## Flagged-row decisions (plan §4.3)

| MIB | Entry | Decision |
|---|---|---|
| 19 | Extended_UNIX_Code_Fixed_Width_for_Japanese | **D, qor_codec** — fixed 2-byte units (lead 00/A0–FF, trail disjoint), self-synchronising at a boundary; modern Japanese family (Task 3). |
| 27 | ISO-10646-UTF-1 | **X** — escape-based code-space switching; enum value kept, no codec (CP-1). |
| 56 | GB_1988-80 | **S, qor_extracodecs** — 7-bit ASCII national variant; obsolete ISO-IR (Task 4). |
| 81/82 | ISO-8859-6-E/-I | **N** — RFC 1556 bidi presentation modes (implicit/explicit) over the ISO-8859-6 byte set; not a separate byte↔code-point map. Enum values untouched. |
| 84/85 | ISO-8859-8-E/-I | **N** — same as 81/82, over ISO-8859-8. Enum values untouched. |
| 95 | ISO_8859-supp (latin1-2-5) | **S, qor_extracodecs** — single-byte 8-bit Latin-1/2/5 supplement; obsolete ISO-IR (Task 4). |
| 103 | UNICODE-1-1-UTF-7 | **U, qor_codec** — RFC 1642 UTF-7 structure; CP-3 one-code-point-per-sequence shape (Task 2). |
| 1002/1003/1004 | ISO-Unicode collections | **U, qor_codec** — fixed 16-bit Unicode collections (Basic/Latin1/J-1); algorithmic (Task 2). |
| 1010 | UNICODE-1-1 | **U, qor_codec** — RFC 1641 16-bit Unicode; algorithmic (Task 2). |
| 119 | KZ-1048 | **S, qor_codec** — modern Kazakh single-byte standard; not IBM/ISO-IR/DTP (Task 1). |
| 2083 | VIQR | **D, qor_codec** — RFC 1456 Vietnamese; stateless self-delimiting diacritic sequences, one code point per sequence (CP-3 shape); modern (Task 1/3). |
| 2104 | Amiga-1251 | **S, qor_codec** — windows-1251 variant; modern (Task 1). |
| 2106 | BRF | **X** — Braille Ready Format, escape/formatting-based de-facto standard (Duxbury); stateful, excluded per CP-1; not added to the enum. |
| 2107 | TSCII | **S, qor_codec** — Tamil 8-bit bilingual single-byte (ASCII + glyphs); modern (Task 1). |

X-class Mibs missing from the enum (SCSU 1011, BOCU-1 1020, HZ 2085, KOI7 2105,
CP51932 2108, CP50220 2260) are **not** added — CP-1 excludes them and the enum covers
the S/U/D work vocabulary. The X/N values already present in the 4…106 range stay
untouched.

## Triage table

| MIB | Preferred MIME Name | Name | Aliases | Class | Module | Table source | Exclusion reason |
|---|---|---|---|---|---|---|---|
| 3 | US-ASCII | US-ASCII | iso-ir-6; ANSI_X3.4-1968; ANSI_X3.4-1986; ISO_646.irv:1991; ISO646-US; US-ASCII; us; IBM367; cp367; csASCII | S | qor_codec | per-entry source (Task 1) | — |
| 4 | ISO-8859-1 | ISO_8859-1:1987 | iso-ir-100; ISO_8859-1; ISO-8859-1; latin1; l1; IBM819; CP819; csISOLatin1 | S | qor_codec | per-entry source (Task 1) | — |
| 5 | ISO-8859-2 | ISO_8859-2:1987 | iso-ir-101; ISO_8859-2; ISO-8859-2; latin2; l2; csISOLatin2 | S | qor_codec | WHATWG spike (Task 1) | — |
| 6 | ISO-8859-3 | ISO_8859-3:1988 | iso-ir-109; ISO_8859-3; ISO-8859-3; latin3; l3; csISOLatin3 | S | qor_codec | per-entry source (Task 1) | — |
| 7 | ISO-8859-4 | ISO_8859-4:1988 | iso-ir-110; ISO_8859-4; ISO-8859-4; latin4; l4; csISOLatin4 | S | qor_codec | WHATWG spike (Task 1) | — |
| 8 | ISO-8859-5 | ISO_8859-5:1988 | iso-ir-144; ISO_8859-5; ISO-8859-5; cyrillic; csISOLatinCyrillic | S | qor_codec | WHATWG spike (Task 1) | — |
| 9 | ISO-8859-6 | ISO_8859-6:1987 | iso-ir-127; ISO_8859-6; ISO-8859-6; ECMA-114; ASMO-708; arabic; csISOLatinArabic | S | qor_codec | WHATWG spike (Task 1) | — |
| 10 | ISO-8859-7 | ISO_8859-7:1987 | iso-ir-126; ISO_8859-7; ISO-8859-7; ELOT_928; ECMA-118; greek; greek8; csISOLatinGreek | S | qor_codec | WHATWG spike (Task 1) | — |
| 11 | ISO-8859-8 | ISO_8859-8:1988 | iso-ir-138; ISO_8859-8; ISO-8859-8; hebrew; csISOLatinHebrew | S | qor_codec | WHATWG spike (Task 1) | — |
| 12 | ISO-8859-9 | ISO_8859-9:1989 | iso-ir-148; ISO_8859-9; ISO-8859-9; latin5; l5; csISOLatin5 | S | qor_codec | per-entry source (Task 1) | — |
| 13 | ISO-8859-10 | ISO-8859-10 | iso-ir-157; l6; ISO_8859-10:1992; csISOLatin6; latin6 | S | qor_codec | WHATWG spike (Task 1) | — |
| 14 | — | ISO_6937-2-add | iso-ir-142; csISOTextComm | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 15 | — | JIS_X0201 | X0201; csHalfWidthKatakana | S | qor_codec | per-entry source (Task 1) | — |
| 16 | — | JIS_Encoding | csJISEncoding | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
| 17 | Shift_JIS | Shift_JIS | MS_Kanji; csShiftJIS | D | qor_codec | WHATWG spike; JIS/KS/GB tables (Task 3) | — |
| 18 | EUC-JP | Extended_UNIX_Code_Packed_Format_for_Japanese | csEUCPkdFmtJapanese; EUC-JP | D | qor_codec | JIS/KS/GB standard tables (Task 3) | — |
| 19 | — | Extended_UNIX_Code_Fixed_Width_for_Japanese | csEUCFixWidJapanese | D | qor_codec | JIS/KS/GB standard tables (Task 3) | — |
| 20 | — | BS_4730 | iso-ir-4; ISO646-GB; gb; uk; csISO4UnitedKingdom | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 21 | — | SEN_850200_C | iso-ir-11; ISO646-SE2; se2; csISO11SwedishForNames | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 22 | — | IT | iso-ir-15; ISO646-IT; csISO15Italian | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 23 | — | ES | iso-ir-17; ISO646-ES; csISO17Spanish | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 24 | — | DIN_66003 | iso-ir-21; de; ISO646-DE; csISO21German | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 25 | — | NS_4551-1 | iso-ir-60; ISO646-NO; no; csISO60DanishNorwegian; csISO60Norwegian1 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 26 | — | NF_Z_62-010 | iso-ir-69; ISO646-FR; fr; csISO69French | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 27 | — | ISO-10646-UTF-1 | csISO10646UTF1 | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
| 28 | — | ISO_646.basic:1983 | ref; csISO646basic1983 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 29 | — | INVARIANT | csINVARIANT | N | - | n/a | degenerate / not a codec (mnemonic, identity, invariant, graphics/videotex) |
| 30 | — | ISO_646.irv:1983 | iso-ir-2; irv; csISO2IntlRefVersion | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 31 | — | NATS-SEFI | iso-ir-8-1; csNATSSEFI | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 32 | — | NATS-SEFI-ADD | iso-ir-8-2; csNATSSEFIADD | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 33 | — | NATS-DANO | iso-ir-9-1; csNATSDANO | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 34 | — | NATS-DANO-ADD | iso-ir-9-2; csNATSDANOADD | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 35 | — | SEN_850200_B | iso-ir-10; FI; ISO646-FI; ISO646-SE; se; csISO10Swedish | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 36 | — | KS_C_5601-1987 | iso-ir-149; KS_C_5601-1989; KSC_5601; korean; csKSC56011987 | D | qor_codec | JIS/KS/GB standard tables (Task 3) | — |
| 37 | ISO-2022-KR | ISO-2022-KR | csISO2022KR | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
| 38 | EUC-KR | EUC-KR | csEUCKR | D | qor_codec | Unicode KSX1001.TXT (exemplar, committed) | — |
| 39 | ISO-2022-JP | ISO-2022-JP | csISO2022JP | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
| 40 | ISO-2022-JP-2 | ISO-2022-JP-2 | csISO2022JP2 | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
| 41 | — | JIS_C6220-1969-jp | JIS_C6220-1969; iso-ir-13; katakana; x0201-7; csISO13JISC6220jp | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 42 | — | JIS_C6220-1969-ro | iso-ir-14; jp; ISO646-JP; csISO14JISC6220ro | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 43 | — | PT | iso-ir-16; ISO646-PT; csISO16Portuguese | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 44 | — | greek7-old | iso-ir-18; csISO18Greek7Old | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 45 | — | latin-greek | iso-ir-19; csISO19LatinGreek | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 46 | — | NF_Z_62-010_(1973) | iso-ir-25; ISO646-FR1; csISO25French | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 47 | — | Latin-greek-1 | iso-ir-27; csISO27LatinGreek1 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 48 | — | ISO_5427 | iso-ir-37; csISO5427Cyrillic | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 49 | — | JIS_C6226-1978 | iso-ir-42; csISO42JISC62261978 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 50 | — | BS_viewdata | iso-ir-47; csISO47BSViewdata | N | - | n/a | degenerate / not a codec (mnemonic, identity, invariant, graphics/videotex) |
| 51 | — | INIS | iso-ir-49; csISO49INIS | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 52 | — | INIS-8 | iso-ir-50; csISO50INIS8 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 53 | — | INIS-cyrillic | iso-ir-51; csISO51INISCyrillic | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 54 | — | ISO_5427:1981 | iso-ir-54; ISO5427Cyrillic1981; csISO54271981 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 55 | — | ISO_5428:1980 | iso-ir-55; csISO5428Greek | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 56 | — | GB_1988-80 | iso-ir-57; cn; ISO646-CN; csISO57GB1988 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 57 | — | GB_2312-80 | iso-ir-58; chinese; csISO58GB231280 | D | qor_codec | JIS/KS/GB standard tables (Task 3) | — |
| 58 | — | NS_4551-2 | ISO646-NO2; iso-ir-61; no2; csISO61Norwegian2 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 59 | — | videotex-suppl | iso-ir-70; csISO70VideotexSupp1 | N | - | n/a | degenerate / not a codec (mnemonic, identity, invariant, graphics/videotex) |
| 60 | — | PT2 | iso-ir-84; ISO646-PT2; csISO84Portuguese2 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 61 | — | ES2 | iso-ir-85; ISO646-ES2; csISO85Spanish2 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 62 | — | MSZ_7795.3 | iso-ir-86; ISO646-HU; hu; csISO86Hungarian | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 63 | — | JIS_C6226-1983 | iso-ir-87; x0208; JIS_X0208-1983; csISO87JISX0208 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 64 | — | greek7 | iso-ir-88; csISO88Greek7 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 65 | — | ASMO_449 | ISO_9036; arabic7; iso-ir-89; csISO89ASMO449 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 66 | — | iso-ir-90 | csISO90 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 67 | — | JIS_C6229-1984-a | iso-ir-91; jp-ocr-a; csISO91JISC62291984a | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 68 | — | JIS_C6229-1984-b | iso-ir-92; ISO646-JP-OCR-B; jp-ocr-b; csISO92JISC62991984b | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 69 | — | JIS_C6229-1984-b-add | iso-ir-93; jp-ocr-b-add; csISO93JIS62291984badd | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 70 | — | JIS_C6229-1984-hand | iso-ir-94; jp-ocr-hand; csISO94JIS62291984hand | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 71 | — | JIS_C6229-1984-hand-add | iso-ir-95; jp-ocr-hand-add; csISO95JIS62291984handadd | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 72 | — | JIS_C6229-1984-kana | iso-ir-96; csISO96JISC62291984kana | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 73 | — | ISO_2033-1983 | iso-ir-98; e13b; csISO2033 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 74 | — | ANSI_X3.110-1983 | iso-ir-99; CSA_T500-1983; NAPLPS; csISO99NAPLPS | N | - | n/a | degenerate / not a codec (mnemonic, identity, invariant, graphics/videotex) |
| 75 | — | T.61-7bit | iso-ir-102; csISO102T617bit | S | qor_codec | per-entry source (Task 1) | — |
| 76 | — | T.61-8bit | T.61; iso-ir-103; csISO103T618bit | S | qor_codec | per-entry source (Task 1) | — |
| 77 | — | ECMA-cyrillic | iso-ir-111; KOI8-E; csISO111ECMACyrillic | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 78 | — | CSA_Z243.4-1985-1 | iso-ir-121; ISO646-CA; csa7-1; csa71; ca; csISO121Canadian1 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 79 | — | CSA_Z243.4-1985-2 | iso-ir-122; ISO646-CA2; csa7-2; csa72; csISO122Canadian2 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 80 | — | CSA_Z243.4-1985-gr | iso-ir-123; csISO123CSAZ24341985gr | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 81 | ISO-8859-6-E | ISO_8859-6-E | csISO88596E; ISO-8859-6-E | N | - | n/a | RFC 1556 bidi presentation modes over ISO-8859-6/-8; not a separate byte map |
| 82 | ISO-8859-6-I | ISO_8859-6-I | csISO88596I; ISO-8859-6-I | N | - | n/a | RFC 1556 bidi presentation modes over ISO-8859-6/-8; not a separate byte map |
| 83 | — | T.101-G2 | iso-ir-128; csISO128T101G2 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 84 | ISO-8859-8-E | ISO_8859-8-E | csISO88598E; ISO-8859-8-E | N | - | n/a | RFC 1556 bidi presentation modes over ISO-8859-6/-8; not a separate byte map |
| 85 | ISO-8859-8-I | ISO_8859-8-I | csISO88598I; ISO-8859-8-I | N | - | n/a | RFC 1556 bidi presentation modes over ISO-8859-6/-8; not a separate byte map |
| 86 | — | CSN_369103 | iso-ir-139; csISO139CSN369103 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 87 | — | JUS_I.B1.002 | iso-ir-141; ISO646-YU; js; yu; csISO141JUSIB1002 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 88 | — | IEC_P27-1 | iso-ir-143; csISO143IECP271 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 89 | — | JUS_I.B1.003-serb | iso-ir-146; serbian; csISO146Serbian | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 90 | — | JUS_I.B1.003-mac | macedonian; iso-ir-147; csISO147Macedonian | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 91 | — | greek-ccitt | iso-ir-150; csISO150; csISO150GreekCCITT | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 92 | — | NC_NC00-10:81 | cuba; iso-ir-151; ISO646-CU; csISO151Cuba | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 93 | — | ISO_6937-2-25 | iso-ir-152; csISO6937Add | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 94 | — | GOST_19768-74 | ST_SEV_358-88; iso-ir-153; csISO153GOST1976874 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 95 | — | ISO_8859-supp | iso-ir-154; latin1-2-5; csISO8859Supp | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 96 | — | ISO_10367-box | iso-ir-155; csISO10367Box | N | - | n/a | degenerate / not a codec (mnemonic, identity, invariant, graphics/videotex) |
| 97 | — | latin-lap | lap; iso-ir-158; csISO158Lap | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 98 | — | JIS_X0212-1990 | x0212; iso-ir-159; csISO159JISX02121990 | D | qor_codec | JIS/KS/GB standard tables (Task 3) | — |
| 99 | — | DS_2089 | DS2089; ISO646-DK; dk; csISO646Danish | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 100 | — | us-dk | csUSDK | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 101 | — | dk-us | csDKUS | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 102 | — | KSC5636 | ISO646-KR; csKSC5636 | S | qor_extracodecs | RFC 1345 / ISO-IR registry (Task 4) | — |
| 103 | — | UNICODE-1-1-UTF-7 | csUnicode11UTF7 | U | qor_codec | algorithmic (no table) | — |
| 104 | — | ISO-2022-CN | csISO2022CN | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
| 105 | — | ISO-2022-CN-EXT | csISO2022CNEXT | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
| 106 | — | UTF-8 | csUTF8 | U | qor_codec | algorithmic (no table) | — |
| 109 | — | ISO-8859-13 | csISO885913 | S | qor_codec | WHATWG spike (Task 1) | — |
| 110 | — | ISO-8859-14 | iso-ir-199; ISO_8859-14:1998; ISO_8859-14; latin8; iso-celtic; l8; csISO885914 | S | qor_codec | WHATWG spike (Task 1) | — |
| 111 | — | ISO-8859-15 | ISO_8859-15; Latin-9; csISO885915 | S | qor_codec | Unicode 8859-15.TXT (exemplar, committed) | — |
| 112 | — | ISO-8859-16 | iso-ir-226; ISO_8859-16:2001; ISO_8859-16; latin10; l10; csISO885916 | S | qor_codec | WHATWG spike (Task 1) | — |
| 113 | — | GBK | CP936; MS936; windows-936; csGBK | D | qor_codec | JIS/KS/GB standard tables (Task 3) | — |
| 114 | — | GB18030 | csGB18030 | D | qor_codec | WHATWG spike; JIS/KS/GB tables (Task 3) | — |
| 115 | — | OSD_EBCDIC_DF04_15 | csOSDEBCDICDF0415 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 116 | — | OSD_EBCDIC_DF03_IRV | csOSDEBCDICDF03IRV | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 117 | — | OSD_EBCDIC_DF04_1 | csOSDEBCDICDF041 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 118 | — | ISO-11548-1 | ISO_11548-1; ISO_TR_11548-1; csISO115481 | N | - | n/a | degenerate / not a codec (mnemonic, identity, invariant, graphics/videotex) |
| 119 | — | KZ-1048 | STRK1048-2002; RK1048; csKZ1048 | S | qor_codec | per-entry source (Task 1) | — |
| 1000 | — | ISO-10646-UCS-2 | csUnicode | U | qor_codec | algorithmic (no table) | — |
| 1001 | — | ISO-10646-UCS-4 | csUCS4 | U | qor_codec | algorithmic (no table) | — |
| 1002 | — | ISO-10646-UCS-Basic | csUnicodeASCII | U | qor_codec | algorithmic (no table) | — |
| 1003 | — | ISO-10646-Unicode-Latin1 | csUnicodeLatin1; ISO-10646 | U | qor_codec | algorithmic (no table) | — |
| 1004 | — | ISO-10646-J-1 | csUnicodeJapanese | U | qor_codec | algorithmic (no table) | — |
| 1005 | — | ISO-Unicode-IBM-1261 | csUnicodeIBM1261 | U | qor_extracodecs | algorithmic (no table) | — |
| 1006 | — | ISO-Unicode-IBM-1268 | csUnicodeIBM1268 | U | qor_extracodecs | algorithmic (no table) | — |
| 1007 | — | ISO-Unicode-IBM-1276 | csUnicodeIBM1276 | U | qor_extracodecs | algorithmic (no table) | — |
| 1008 | — | ISO-Unicode-IBM-1264 | csUnicodeIBM1264 | U | qor_extracodecs | algorithmic (no table) | — |
| 1009 | — | ISO-Unicode-IBM-1265 | csUnicodeIBM1265 | U | qor_extracodecs | algorithmic (no table) | — |
| 1010 | — | UNICODE-1-1 | csUnicode11 | U | qor_codec | algorithmic (no table) | — |
| 1011 | — | SCSU | csSCSU | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
| 1012 | — | UTF-7 | csUTF7 | U | qor_codec | algorithmic (no table) | — |
| 1013 | — | UTF-16BE | csUTF16BE | U | qor_codec | algorithmic (no table) | — |
| 1014 | — | UTF-16LE | csUTF16LE | U | qor_codec | algorithmic (no table) | — |
| 1015 | — | UTF-16 | csUTF16 | U | qor_codec | algorithmic (no table) | — |
| 1016 | — | CESU-8 | csCESU8; csCESU-8 | U | qor_codec | algorithmic (no table) | — |
| 1017 | — | UTF-32 | csUTF32 | U | qor_codec | algorithmic (no table) | — |
| 1018 | — | UTF-32BE | csUTF32BE | U | qor_codec | algorithmic (no table) | — |
| 1019 | — | UTF-32LE | csUTF32LE | U | qor_codec | algorithmic (no table) | — |
| 1020 | — | BOCU-1 | csBOCU1; csBOCU-1 | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
| 1021 | — | UTF-7-IMAP | csUTF7IMAP | U | qor_codec | algorithmic (no table) | — |
| 2000 | — | ISO-8859-1-Windows-3.0-Latin-1 | csWindows30Latin1 | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2001 | — | ISO-8859-1-Windows-3.1-Latin-1 | csWindows31Latin1 | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2002 | — | ISO-8859-2-Windows-Latin-2 | csWindows31Latin2 | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2003 | — | ISO-8859-9-Windows-Latin-5 | csWindows31Latin5 | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2004 | — | hp-roman8 | roman8; r8; csHPRoman8 | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2005 | — | Adobe-Standard-Encoding | csAdobeStandardEncoding | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2006 | — | Ventura-US | csVenturaUS | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2007 | — | Ventura-International | csVenturaInternational | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2008 | — | DEC-MCS | dec; csDECMCS | S | qor_codec | per-entry source (Task 1) | — |
| 2009 | — | IBM850 | cp850; 850; csPC850Multilingual | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2010 | — | IBM852 | cp852; 852; csPCp852 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2011 | — | IBM437 | cp437; 437; csPC8CodePage437 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2012 | — | PC8-Danish-Norwegian | csPC8DanishNorwegian | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2013 | — | IBM862 | cp862; 862; csPC862LatinHebrew | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2014 | — | PC8-Turkish | csPC8Turkish | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2015 | — | IBM-Symbols | csIBMSymbols | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2016 | — | IBM-Thai | csIBMThai | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2017 | — | HP-Legal | csHPLegal | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2018 | — | HP-Pi-font | csHPPiFont | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2019 | — | HP-Math8 | csHPMath8 | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2020 | — | Adobe-Symbol-Encoding | csHPPSMath | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2021 | — | HP-DeskTop | csHPDesktop | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2022 | — | Ventura-Math | csVenturaMath | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2023 | — | Microsoft-Publishing | csMicrosoftPublishing | S | qor_extracodecs | HP/Adobe/Ventura published tables (Task 4) | — |
| 2024 | — | Windows-31J | csWindows31J | D | qor_codec | JIS/KS/GB standard tables (Task 3) | — |
| 2025 | GB2312 | GB2312 | csGB2312 | D | qor_codec | JIS/KS/GB standard tables (Task 3) | — |
| 2026 | Big5 | Big5 | csBig5 | D | qor_codec | JIS/KS/GB standard tables (Task 3) | — |
| 2027 | — | macintosh | mac; csMacintosh | S | qor_codec | WHATWG spike (Task 1) | — |
| 2028 | — | IBM037 | cp037; ebcdic-cp-us; ebcdic-cp-ca; ebcdic-cp-wt; ebcdic-cp-nl; csIBM037 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2029 | — | IBM038 | EBCDIC-INT; cp038; csIBM038 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2030 | — | IBM273 | CP273; csIBM273 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2031 | — | IBM274 | EBCDIC-BE; CP274; csIBM274 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2032 | — | IBM275 | EBCDIC-BR; cp275; csIBM275 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2033 | — | IBM277 | EBCDIC-CP-DK; EBCDIC-CP-NO; csIBM277 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2034 | — | IBM278 | CP278; ebcdic-cp-fi; ebcdic-cp-se; csIBM278 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2035 | — | IBM280 | CP280; ebcdic-cp-it; csIBM280 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2036 | — | IBM281 | EBCDIC-JP-E; cp281; csIBM281 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2037 | — | IBM284 | CP284; ebcdic-cp-es; csIBM284 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2038 | — | IBM285 | CP285; ebcdic-cp-gb; csIBM285 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2039 | — | IBM290 | cp290; EBCDIC-JP-kana; csIBM290 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2040 | — | IBM297 | cp297; ebcdic-cp-fr; csIBM297 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2041 | — | IBM420 | cp420; ebcdic-cp-ar1; csIBM420 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2042 | — | IBM423 | cp423; ebcdic-cp-gr; csIBM423 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2043 | — | IBM424 | cp424; ebcdic-cp-he; csIBM424 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2044 | — | IBM500 | CP500; ebcdic-cp-be; ebcdic-cp-ch; csIBM500 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2045 | — | IBM851 | cp851; 851; csIBM851 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2046 | — | IBM855 | cp855; 855; csIBM855 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2047 | — | IBM857 | cp857; 857; csIBM857 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2048 | — | IBM860 | cp860; 860; csIBM860 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2049 | — | IBM861 | cp861; 861; cp-is; csIBM861 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2050 | — | IBM863 | cp863; 863; csIBM863 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2051 | — | IBM864 | cp864; csIBM864 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2052 | — | IBM865 | cp865; 865; csIBM865 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2053 | — | IBM868 | CP868; cp-ar; csIBM868 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2054 | — | IBM869 | cp869; 869; cp-gr; csIBM869 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2055 | — | IBM870 | CP870; ebcdic-cp-roece; ebcdic-cp-yu; csIBM870 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2056 | — | IBM871 | CP871; ebcdic-cp-is; csIBM871 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2057 | — | IBM880 | cp880; EBCDIC-Cyrillic; csIBM880 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2058 | — | IBM891 | cp891; csIBM891 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2059 | — | IBM903 | cp903; csIBM903 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2060 | — | IBM904 | cp904; 904; csIBBM904 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2061 | — | IBM905 | CP905; ebcdic-cp-tr; csIBM905 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2062 | — | IBM918 | CP918; ebcdic-cp-ar2; csIBM918 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2063 | — | IBM1026 | CP1026; csIBM1026 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2064 | — | EBCDIC-AT-DE | csIBMEBCDICATDE | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2065 | — | EBCDIC-AT-DE-A | csEBCDICATDEA | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2066 | — | EBCDIC-CA-FR | csEBCDICCAFR | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2067 | — | EBCDIC-DK-NO | csEBCDICDKNO | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2068 | — | EBCDIC-DK-NO-A | csEBCDICDKNOA | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2069 | — | EBCDIC-FI-SE | csEBCDICFISE | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2070 | — | EBCDIC-FI-SE-A | csEBCDICFISEA | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2071 | — | EBCDIC-FR | csEBCDICFR | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2072 | — | EBCDIC-IT | csEBCDICIT | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2073 | — | EBCDIC-PT | csEBCDICPT | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2074 | — | EBCDIC-ES | csEBCDICES | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2075 | — | EBCDIC-ES-A | csEBCDICESA | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2076 | — | EBCDIC-ES-S | csEBCDICESS | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2077 | — | EBCDIC-UK | csEBCDICUK | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2078 | — | EBCDIC-US | csEBCDICUS | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2079 | — | UNKNOWN-8BIT | csUnknown8BiT | N | - | n/a | degenerate / not a codec (mnemonic, identity, invariant, graphics/videotex) |
| 2080 | — | MNEMONIC | csMnemonic | N | - | n/a | degenerate / not a codec (mnemonic, identity, invariant, graphics/videotex) |
| 2081 | — | MNEM | csMnem | N | - | n/a | degenerate / not a codec (mnemonic, identity, invariant, graphics/videotex) |
| 2082 | — | VISCII | csVISCII | S | qor_codec | per-entry source (Task 1) | — |
| 2083 | — | VIQR | csVIQR | D | qor_codec | JIS/KS/GB standard tables (Task 3) | — |
| 2084 | KOI8-R | KOI8-R | csKOI8R | S | qor_codec | WHATWG spike (Task 1) | — |
| 2085 | — | HZ-GB-2312 | — | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
| 2086 | — | IBM866 | cp866; 866; csIBM866 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2087 | — | IBM775 | cp775; csPC775Baltic | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2088 | — | KOI8-U | csKOI8U | S | qor_codec | WHATWG spike (Task 1) | — |
| 2089 | — | IBM00858 | CCSID00858; CP00858; PC-Multilingual-850+euro; csIBM00858 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2090 | — | IBM00924 | CCSID00924; CP00924; ebcdic-Latin9--euro; csIBM00924 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2091 | — | IBM01140 | CCSID01140; CP01140; ebcdic-us-37+euro; csIBM01140 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2092 | — | IBM01141 | CCSID01141; CP01141; ebcdic-de-273+euro; csIBM01141 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2093 | — | IBM01142 | CCSID01142; CP01142; ebcdic-dk-277+euro; ebcdic-no-277+euro; csIBM01142 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2094 | — | IBM01143 | CCSID01143; CP01143; ebcdic-fi-278+euro; ebcdic-se-278+euro; csIBM01143 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2095 | — | IBM01144 | CCSID01144; CP01144; ebcdic-it-280+euro; csIBM01144 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2096 | — | IBM01145 | CCSID01145; CP01145; ebcdic-es-284+euro; csIBM01145 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2097 | — | IBM01146 | CCSID01146; CP01146; ebcdic-gb-285+euro; csIBM01146 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2098 | — | IBM01147 | CCSID01147; CP01147; ebcdic-fr-297+euro; csIBM01147 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2099 | — | IBM01148 | CCSID01148; CP01148; ebcdic-international-500+euro; csIBM01148 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2100 | — | IBM01149 | CCSID01149; CP01149; ebcdic-is-871+euro; csIBM01149 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2101 | — | Big5-HKSCS | csBig5HKSCS | D | qor_codec | JIS/KS/GB standard tables (Task 3) | — |
| 2102 | — | IBM1047 | IBM-1047; csIBM1047 | S | qor_extracodecs | IBM published tables / Unicode EBCDIC (Task 4) | — |
| 2103 | — | PTCP154 | csPTCP154; PT154; CP154; Cyrillic-Asian | S | qor_codec | per-entry source (Task 1) | — |
| 2104 | — | Amiga-1251 | Ami1251; Amiga1251; Ami-1251; csAmiga1251; (Aliases are provided for historical reasons and should not be used) [Malyshev] | S | qor_codec | per-entry source (Task 1) | — |
| 2105 | — | KOI7-switched | csKOI7switched | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
| 2106 | — | BRF | csBRF | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
| 2107 | — | TSCII | csTSCII | S | qor_codec | per-entry source (Task 1) | — |
| 2108 | — | CP51932 | csCP51932 | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
| 2109 | — | windows-874 | cswindows874 | S | qor_codec | WHATWG spike (Task 1) | — |
| 2250 | — | windows-1250 | cswindows1250 | S | qor_codec | WHATWG spike (Task 1) | — |
| 2251 | — | windows-1251 | cswindows1251 | S | qor_codec | WHATWG spike (Task 1) | — |
| 2252 | — | windows-1252 | cswindows1252 | S | qor_codec | WHATWG spike (Task 1) | — |
| 2253 | — | windows-1253 | cswindows1253 | S | qor_codec | WHATWG spike (Task 1) | — |
| 2254 | — | windows-1254 | cswindows1254 | S | qor_codec | WHATWG spike (Task 1) | — |
| 2255 | — | windows-1255 | cswindows1255 | S | qor_codec | WHATWG spike (Task 1) | — |
| 2256 | — | windows-1256 | cswindows1256 | S | qor_codec | WHATWG spike (Task 1) | — |
| 2257 | — | windows-1257 | cswindows1257 | S | qor_codec | WHATWG spike (Task 1) | — |
| 2258 | — | windows-1258 | cswindows1258 | S | qor_codec | WHATWG spike (Task 1) | — |
| 2259 | — | TIS-620 | csTIS620; ISO-8859-11 | S | qor_codec | per-entry source (Task 1) | — |
| 2260 | — | CP50220 | csCP50220 | X | - | n/a | CP-1: stateful across the stream; excluded, not deferred |
