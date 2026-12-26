# icu-data licence verification gate (Task 4 plan §10)

Status: **PASSED** for families F3 (51 Mibs), F5-2089, F6-hp-roman8 — verified
25 Dec 2026 in session ses_d5222f70effectFiSa6A2FuFmQ before any icu-data table
was committed. Gate rule (plan §10): a family defers if verification fails.

## Verified facts

- Repository: `https://github.com/unicode-org/icu-data`, published by
  `unicode-org`.
- `LICENSE`: UNICODE LICENSE V3, "Copyright © 2016-2024 Unicode, Inc.",
  `SPDX-License-Identifier: Unicode-3.0`. Grants the rights to use, copy,
  modify, merge, publish, distribute and sell the Data Files without
  restriction, conditioned on the copyright and permission notice appearing
  with all copies or in associated documentation.
- `README`: "The contents of this repository are governed by the Unicode
  Terms of Use and are released under LICENSE."
- Per-file headers (samples: `glibc-IBM038-2.1.2.ucm`, `hpux-cp1140-11.11.ucm`,
  `ibm-924_P100-1998.ucm`, `glibc-IBM038-2.1.2.xml`): IBM copyright notices
  ("All Rights Reserved") carrying **no** additional licence terms or
  redistribution restrictions.
- Gate rationale (plan §3.2): the repository is explicitly released under
  Unicode-3.0 by the Unicode Consortium; a byte→code-point mapping is factual
  data, not copyrightable expression; the repository licence governs. The
  per-file glibc/IBM/HP/AIX derivations are recorded as a courtesy provenance
  note on every generated table, not as a licence barrier.

## Derivation and mapping policy

- Prefer `charset/data/xml` (UTR #22) where present: `<characterMapping>` with
  `<a u="XXXX" b="XX"/>` one-to-one assignments. Use ONLY the one-to-one
  section; fallback/substitution entries are excluded.
- Fall back to `charset/data/ucm` where no xml exists: `CHARMAP` lines
  `<Uxxxx> \xNN |F`. Use ONLY `|0` (exact 1-1 roundtrip) lines; `|1` fallback,
  `|2` substitution and `|3` reverse-fallback lines are excluded.
- Hard check per source: `<mb_cur_max> 1` and `uconv_class "SBCS"` (the repo
  readme's stateful/MBCS caveat does not bite for these tables); byte values
  single 0x00-0xFF.
- One source file per character set. Where ucm carries multiple versions
  (`glibc-IBM870` 2.1.2 and 2.3.3) the xml 2.1.2 is used (xml preferred); the
  alternative is recorded, not used.
- Every generated table's provenance header records: source file path,
  retrieval date (25 Dec 2026), the Unicode-3.0 licence, the glibc/IBM/HP/AIX
  derivation courtesy note, and the fallback-exclusion policy.
- Deferral rule: a Mib whose source file is missing, non-SBCS, or fails its
  sanity check defers (present-but-unregistered) and is recorded here.

## Source mapping

| MIB | Enum | IANA name | Source file (charset/data/) |
|---|---|---|---|
| 2029 | IBM038 | IBM038 | xml/glibc-IBM038-2.1.2.xml |
| 2030 | IBM273 | IBM273 | xml/glibc-IBM273-2.1.2.xml |
| 2031 | IBM274 | IBM274 | xml/glibc-IBM274-2.1.2.xml |
| 2032 | IBM275 | IBM275 | xml/glibc-IBM275-2.1.2.xml |
| 2033 | IBM277 | IBM277 | xml/glibc-IBM277-2.1.2.xml |
| 2034 | IBM278 | IBM278 | xml/glibc-IBM278-2.1.2.xml |
| 2035 | IBM280 | IBM280 | xml/glibc-IBM280-2.1.2.xml |
| 2036 | IBM281 | IBM281 | xml/glibc-IBM281-2.1.2.xml |
| 2037 | IBM284 | IBM284 | xml/glibc-IBM284-2.1.2.xml |
| 2038 | IBM285 | IBM285 | xml/glibc-IBM285-2.1.2.xml |
| 2039 | IBM290 | IBM290 | xml/glibc-IBM290-2.1.2.xml |
| 2040 | IBM297 | IBM297 | xml/glibc-IBM297-2.1.2.xml |
| 2041 | IBM420 | IBM420 | xml/glibc-IBM420-2.1.2.xml |
| 2042 | IBM423 | IBM423 | xml/glibc-IBM423-2.1.2.xml |
| 2045 | IBM851 | IBM851 | xml/glibc-IBM851-2.1.2.xml |
| 2053 | IBM868 | IBM868 | xml/glibc-IBM868-2.1.2.xml |
| 2055 | IBM870 | IBM870 | xml/glibc-IBM870-2.1.2.xml (ucm 2.3.3 recorded alternative) |
| 2056 | IBM871 | IBM871 | xml/glibc-IBM871-2.1.2.xml |
| 2057 | IBM880 | IBM880 | xml/glibc-IBM880-2.1.2.xml |
| 2058 | IBM891 | IBM891 | xml/glibc-IBM891-2.1.2.xml |
| 2059 | IBM903 | IBM903 | xml/glibc-IBM903-2.1.2.xml |
| 2060 | IBM904 | IBM904 | xml/glibc-IBM904-2.1.2.xml |
| 2061 | IBM905 | IBM905 | xml/glibc-IBM905-2.1.2.xml |
| 2062 | IBM918 | IBM918 | xml/glibc-IBM918-2.1.2.xml |
| 2064 | EBCDICATDE | EBCDIC-AT-DE | xml/glibc-EBCDIC_AT_DE-2.1.2.xml |
| 2065 | EBCDICATDEA | EBCDIC-AT-DE-A | xml/glibc-EBCDIC_AT_DE_A-2.1.2.xml |
| 2066 | EBCDICCAFR | EBCDIC-CA-FR | xml/glibc-EBCDIC_CA_FR-2.1.2.xml |
| 2067 | EBCDICDKNO | EBCDIC-DK-NO | xml/glibc-EBCDIC_DK_NO-2.1.2.xml |
| 2068 | EBCDICDKNOA | EBCDIC-DK-NO-A | xml/glibc-EBCDIC_DK_NO_A-2.1.2.xml |
| 2069 | EBCDICFISE | EBCDIC-FI-SE | xml/glibc-EBCDIC_FI_SE-2.1.2.xml |
| 2070 | EBCDICFISEA | EBCDIC-FI-SE-A | xml/glibc-EBCDIC_FI_SE_A-2.1.2.xml |
| 2071 | EBCDICFR | EBCDIC-FR | xml/glibc-EBCDIC_FR-2.1.2.xml |
| 2072 | EBCDICIT | EBCDIC-IT | xml/glibc-EBCDIC_IT-2.1.2.xml |
| 2073 | EBCDICPT | EBCDIC-PT | xml/glibc-EBCDIC_PT-2.1.2.xml |
| 2074 | EBCDICES | EBCDIC-ES | xml/glibc-EBCDIC_ES-2.1.2.xml |
| 2075 | EBCDICESA | EBCDIC-ES-A | xml/glibc-EBCDIC_ES_A-2.1.2.xml |
| 2076 | EBCDICESS | EBCDIC-ES-S | xml/glibc-EBCDIC_ES_S-2.1.2.xml |
| 2077 | EBCDICUK | EBCDIC-UK | xml/glibc-EBCDIC_UK-2.1.2.xml |
| 2078 | EBCDICUS | EBCDIC-US | xml/glibc-EBCDIC_US-2.1.2.xml |
| 2090 | IBM00924 | IBM00924 | ucm/ibm-924_P100-1998.ucm (sanity: must map U+20AC, alias ebcdic-Latin9--euro) |
| 2091 | IBM01140 | IBM01140 | ucm/hpux-cp1140-11.11.ucm |
| 2092 | IBM01141 | IBM01141 | ucm/hpux-cp1141-11.11.ucm |
| 2093 | IBM01142 | IBM01142 | ucm/hpux-cp1142-11.11.ucm |
| 2094 | IBM01143 | IBM01143 | ucm/hpux-cp1143-11.11.ucm |
| 2095 | IBM01144 | IBM01144 | ucm/hpux-cp1144-11.11.ucm |
| 2096 | IBM01145 | IBM01145 | ucm/hpux-cp1145-11.11.ucm |
| 2097 | IBM01146 | IBM01146 | ucm/hpux-cp1146-11.11.ucm |
| 2098 | IBM01147 | IBM01147 | ucm/hpux-cp1147-11.11.ucm |
| 2099 | IBM01148 | IBM01148 | ucm/hpux-cp1148-11.11.ucm |
| 2100 | IBM01149 | IBM01149 | ucm/hpux-cp1149-11.11.ucm |
| 2102 | IBM1047 | IBM1047 | xml/glibc-IBM1047-2.1.2.xml |
| 2089 | IBM00858 | IBM00858 (F5) | xml/aix-IBM_858-4.3.6.xml |
| 2004 | HPRoman8 | hp-roman8 (F6) | xml/glibc-HP_ROMAN8-2.1.2.xml |