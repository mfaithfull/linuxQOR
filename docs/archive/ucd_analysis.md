# UCD Analysis for qor_text Unicode Property Support

Analysis of the Unicode Character Database (UCD) as input for generating C++
property tables, started 16 Dec 2026 in response to the property-query
deferral in `docs/agent/decisions/D173.md`.

Files analysed: UCD **18.0.0** (latest, released Sep 2026), downloaded to
`src/qor/essentials/text/unicode/ucd/` (45 files: 30 top-level, 3 auxiliary,
12 extracted). Format authority: UAX #44 (Unicode 18.0.0, rev 38).

## 1. Information categories and the files that carry them

### A. Core per-code-point data - `UnicodeData.txt`

The only file with per-code-point rows for every assigned character
(~350,000 rows; ranges use the `<... , First>` / `<... , Last>` convention,
not `X..Y`). 15 semicolon-separated fields (UAX #44 section 4):

| Field | Property | Notes |
|---|---|---|
| 0 | Code point | hex, no U+ prefix |
| 1 | Name | `<angle brackets>` = label, not a name |
| 2 | General_Category | 31 values: Cc Cf Cs Co Cn Ll Lt Lu Lm Mn Mc Me Nd Nl No Po Ps Pe Pc Pd Zs Zl Zp Sk Sm Sc So |
| 3 | Canonical_Combining_Class | 0..254, numeric |
| 4 | Bidi_Class | L R AL EN ES CS ET AN B S WS BN LRI RLI FSI PDI LRE RLE LRO RLO PDF NSM ON |
| 5 | Decomposition_Type / Decomposition_Mapping | canonical or compatibility (`<font>`, `<super>`, `<fraction>`, `<circle>`, `<compat>`, ...) |
| 6-8 | Numeric_Value | decimal digit / digit / numeric (integers and rationals like `1/2`) |
| 9 | Bidi_Mirrored | Y/N |
| 10 | Unicode_1_Name | obsolete |
| 11 | ISO_Comment | obsolete, always empty |
| 12 | Simple_Uppercase_Mapping | single code point or empty |
| 13 | Simple_Lowercase_Mapping | single code point or empty |
| 14 | Simple_Titlecase_Mapping | empty means same as field 12 |

### B. Enumerated / catalog properties - range files (`X..Y; Value`)

| File | Property | Values (18.0) | Default (@missing) |
|---|---|---|---|
| `Scripts.txt` | Script | 177 values incl. Common/Inherited | Unknown (Zzzz) |
| `ScriptExtensions.txt` | Script_Extensions | multi-valued, space-separated script list | per-script |
| `EastAsianWidth.txt` | East_Asian_Width | N Na W F A H | N (with Wide sub-ranges via @missing) |
| `Blocks.txt` | Block | ~300 blocks | No_Block |
| `LineBreak.txt` | Line_Break | 46 values (UAX #14) | XX |
| `HangulSyllableType.txt` | Hangul_Syllable_Type | L V T LV LVT | Not_Applicable |
| `ArabicShaping.txt` | Joining_Type (jt), Joining_Group (jg) | jt: U R L T C D | DerivedJoiningType.txt is definitive |
| `IndicSyllabicCategory.txt` | InSC | Bindu...Other | Other |
| `IndicPositionalCategory.txt` | InPC | ... | Not_Applicable |
| `VerticalOrientation.txt` | Vertical_Orientation | U R | R |
| `DerivedAge.txt` | Age | version per range | Unassigned |
| `Jamo.txt` | Jamo_Short_Name | name-generation only | n/a |

### C. Binary properties - only "Y" ranges listed

| File | Properties |
|---|---|
| `PropList.txt` | 39 binary properties: ASCII_Hex_Digit, Bidi_Control, Dash, Deprecated, Diacritic, Extender, Hex_Digit, Hyphen, ID_Compat_Math_Continue/Start, Ideographic, IDS_Binary/Trinary/Unary_Operator, Join_Control, Logical_Order_Exception, Modifier_Combining_Mark, Noncharacter_Code_Point, Other_Alphabetic, Other_Default_Ignorable_Code_Point, Other_Grapheme_Extend, Other_ID_Continue, Other_ID_Start, Other_Lowercase, Other_Math, Other_Uppercase, Pattern_Syntax, Pattern_White_Space, Prepended_Concatenation_Mark, Quotation_Mark, Radical, Regional_Indicator, Sentence_Terminal, Soft_Dotted, Terminal_Punctuation, Unified_Ideograph, Variation_Selector, White_Space |
| `DerivedCoreProperties.txt` | 21 derived binary: Alphabetic, Case_Ignorable, Cased, Changes_When_{Casefolded,Casemapped,Lowercased,Titlecased,Uppercased}, Default_Ignorable_Code_Point, Grapheme_Base, Grapheme_Extend, Grapheme_Link, ID_Continue, ID_Start, InCB, Lowercase, Math, Uppercase, XID_Continue, XID_Start |
| `DerivedNormalizationProps.txt` | NFC_QC, NFD_QC, NFKC_QC, NFKD_QC (all default Yes), XO_NFC/NFD/NFKC/NFKD, NFKC_CF, NFKC_SCF, FC_NFKC (deprecated) |
| `CompositionExclusions.txt` | Comp_Ex (blocks canonical composition) |

### D. Mapping / string-valued properties

| File | Property | Notes |
|---|---|---|
| `CaseFolding.txt` | Case_Folding | status C (common), F (full), T (turkish), S (special); multi-code-point results |
| `SpecialCasing.txt` | conditional full case | lower/title/upper sequences, some language-conditioned |
| `BidiMirroring.txt` | Bidi_Mirroring_Glyph | cp -> mirrored cp |
| `StandardizedVariants.txt` | Standardized_Variants | cp + variation-selector sequences |
| `NormalizationCorrections.txt` | - | corrections to NormalizationTest |
| `NameAliases.txt` | Name_Alias | alternate names |
| `EquivalentUnifiedIdeograph.txt`, `CJKRadicals.txt` | - | CJK conversion data |
| `DoNotEmit.txt`, `EmojiSources.txt` | - | informative |

### E. Auxiliary segmentation properties (`ucd/auxiliary/`, UAX #14/#29)

`GraphemeBreakProperty.txt` (Grapheme_Cluster_Break), `SentenceBreakProperty.txt`
(Sentence_Break), `WordBreakProperty.txt` (Word_Break). All default Other.

### F. Extracted properties (`ucd/extracted/`) - the easiest generator input

12 files giving the **complete per-code-point value** of one property each,
range-based, including defaults: DerivedGeneralCategory, DerivedBidiClass,
DerivedCombiningClass, **DerivedEastAsianWidth**, DerivedLineBreak,
DerivedJoiningType, DerivedJoiningGroup, DerivedNumericType,
DerivedNumericValues, DerivedDecompositionType, DerivedBinaryProperties,
DerivedName. No source merging or default computation needed - but coverage
is limited to these 12 properties (no case, no segmentation, no Script).

### G. Alias resolution

`PropertyAliases.txt` (property name aliases, e.g. `nv ; Numeric_Value`),
`PropertyValueAliases.txt` (value aliases, e.g. `gc ; Lu ; Uppercase_Letter`,
`sc ; Arab ; Arabic`, `ea ; N ; Neutral`). Loose matching: case, whitespace,
hyphens and `_` ignored. Needed to map file tokens onto canonical enum names.

### H. Test data (verification, not lookup)

`NormalizationTest.txt`, `BidiTest.txt`, `BidiCharacterTest.txt`,
`auxiliary/*BreakTest.txt`. Not downloaded yet.

### I. Adjacent, not UCD proper

`Unihan.zip` (UAX #38, CJK), `ucd/emoji/` (UTS #51), `ucdxml/` (UAX #42 XML -
the input HarfBuzz's generator consumes), `USourceData.txt` / `*Sources.txt`
(UAX #45/#60 source ideographs).

## 2. Format conventions (UAX #44 section 4.2)

- Semicolon-separated fields; field 0 is a code point or `X..Y` range.
- `#` starts a comment; the common comment format is
  `code ; value # GC [n] names` - informational, must not be parsed.
- Binary properties list only the Y ranges; absence means N.
- `@missing:` comment lines are machine-readable defaults (e.g.
  EastAsianWidth: `# @missing: 0000..10FFFF; N` plus Wide sub-ranges).
- Multi-valued properties use space-separated lists (ScriptExtensions).
- UnicodeData.txt is the exception: no ranges (First/Last convention), no
  @missing lines - its defaults are documented in UAX #44 Table 4.

## 3. Mapping onto qor_text needs

Current interface `IUnicodeFunctions` (`func.h`) and the queries D173
deferred:

| Query | Property | Source file(s) | In-tree state |
|---|---|---|---|
| IsUpper/IsLower/IsLetter/IsSpace, general_category | General_Category | UnicodeData.txt f2, extracted/DerivedGeneralCategory.txt | `ucd_gc` exists, Unicode-15-era packtab table |
| ScriptOf | Script | Scripts.txt, extracted has none | `ucd_sc` + `ucd_sc_map` exist, 15-era; enum missing Jurchen/Proto_Cuneiform/Seal; carries stale Zmth |
| CombiningClass | Canonical_Combining_Class | UnicodeData.txt f3, extracted/DerivedCombiningClass.txt | `ucd_ccc` exists; method commented out in ucdfunctions.cpp |
| EastAsianWidth | East_Asian_Width | EastAsianWidth.txt, extracted/DerivedEastAsianWidth.txt | **no data at all** (D173); extracted file available |
| mirroring | Bidi_Mirroring_Glyph | BidiMirroring.txt | `ucd_bmg` exists |
| compose/decompose | Decomposition_Mapping | UnicodeData.txt f5 | `ucd_dm*` arrays exist |
| (future) case mapping | Simple_*_Mapping + SpecialCasing + CaseFolding | UnicodeData.txt f12-14, SpecialCasing.txt, CaseFolding.txt | none - ToUpper/ToLower are ASCII-only (D173) |
| (future) normalization | QC/XO + decomposition | DerivedNormalizationProps.txt | none |
| (future) segmentation | LineBreak, Grapheme/Word/SentenceBreak | LineBreak.txt, auxiliary/* | none |

Version currency: the in-tree tables and `scripts.h` enum are Unicode 15.0-era
(script list ends at Tolong_Siki). Unicode 18.0 adds 3 scripts (Jurchen,
Proto_Cuneiform, Seal - Jurchen and Seal are 18.0 assignments per
DerivedAge.txt), ~51 new 18.0 ranges plus the 16.0/17.0 additions, and
property updates. Zmth is not a Script value in 18.0 (absent from
Scripts.txt and the sc aliases) but remains in the tree's enum.

## 4. Existing tooling survey

| Tool | Output | Input | Verdict for qor_text |
|---|---|---|---|
| HarfBuzz `src/gen-ucd-table.py` + `packTab` (pip `packtab` 1.9.0) | C or Rust; gc, ccc, bmg, sc, dm as multi-level packed tables | `ucd.nounihan.grouped.xml` (UCD XML) | **This is what generated the in-tree tables** (packtab comments, encode3 naming). No EAW, no case. Tied to `hb-script-list.h` and HB naming. |
| BurntSushi/ucd-generate | Rust source (ranges, tries, FST) | UCD.zip | Wrong language; good range-table reference |
| ICU `preparseucd.py` + `genprops` | binary .icu + C headers | ppucd.txt (preparsed UCD) | Full pipeline, ICU-specific structures |
| microsoft/STL `unicode_properties_data_gen.py` | C++ headers (`__msvc_format_ucd_tables.hpp`) | UCD files | C++ but STL format-library specific |
| apsw `tools/ucdprops2code.py` | C | local UCD dir or downloads latest | Range/binary-search tables; small scale |
| Rux `Tools/UnicodeGen` | C++ source, committed | UCD 17.0.0 dir | Range tables + binary search; records SHA-256 of inputs in the header for reproducible regeneration |

Nothing online produces exactly what qor_text needs: C++ in QOR style,
covering the property set the text library wants (including EastAsianWidth),
regenerable per UCD version, with verification. The packtab engine itself is
available and reusable.

## 5. Gaps the tooling must fill

1. **Property coverage**: EastAsianWidth has no data anywhere in-tree; case
   mappings (simple, full, folding) have none; segmentation and numeric
   properties have none.
2. **Version currency**: regenerate against 18.0.0; update `scripts.h`
   (add Jurchen/Proto_Cuneiform/Seal, disposition Zmth) and the script map.
3. **Input choice**: `extracted/*.txt` (simple, complete, but only 12
   properties) vs raw range files (full coverage, needs default/merge logic)
   vs `ucdxml` (HarfBuzz's input, one file, XML parsing needed).
4. **Lookup scheme**: packtab multi-level (current: O(1), ~205 KB header) vs
   sorted ranges + binary search (smaller, O(log n)) vs flat BMP table +
   range index. Size/speed trade-off to decide.
5. **Delivery**: header-inline `static inline` (D173 option 2 - no linking,
   cost is header size in every TU) vs `qor_unicode` library with exports
   (option 1 - needs CMakeLists change and export macros; D173's link
   blocker).
6. **Regeneration workflow and verification**: re-runnable per UCD version,
   self-checking (range coverage, @missing defaults honoured, spot checks
   against UCD test files), with inputs recorded for reproducibility.

Per `memory-bank/tools.md`, the generator belongs in the tracked `tools/`
tree with a `tool.md` index entry (format: `docs/agent/TOOL-FORMAT.md`),
not in `tmp/`.

## 6. Tooling design (decisions taken 16 Dec 2026)

User decisions: **raw** .txt input (not ucdxml, not extracted-only); **packtab**
for O(1) lookup; extract **everything possible** from the UCD (HarfBuzz's
script is not sufficient); delivery by **#include of the generated file into one
qor_unicode source, then link qor_unicode** - inlining ~200 KB into downstream
TUs is unacceptable; the generated output must be array-centric
(C/C++ arrays / bodies / contents) and must **not mix generated and
non-generated code in one file**, so regeneration is a pure overwrite.

### 6.1 Generated vs hand-written split

Hand-written, stable, never regenerated: `scripts.h` (script enum),
`generalcategory.h`, `combiningclass.h`, `codepoint.h`, `func.h`,
`ucdfunctions.h`, the qor_unicode sources, `CMakeLists.txt`.

Generated, overwritten per UCD version: **one** data header holding every
array, the packtab lookup accessors, and the value-order maps (script map,
GC order, decomposition arrays, string-valued sequence arrays).

The generated header is `#include`d by exactly one qor_unicode translation
unit. Downstream TUs include only the small hand-written headers
(`func.h` -> `scripts.h`, `generalcategory.h`, ...), so the ~200 KB never
reaches them; they link `qor_unicode` for the property API. This is the
D173 "uncomment and link" route (option 1), now accepted: qor_unicode joins
the qor_text and QORTest link lines with export macros.

### 6.2 The script enum stays hand-written; the generator validates it

The script enum changes rarely (new scripts arrive every few UCD versions).
Following HarfBuzz's proven pattern, the generator **reads `scripts.h`** to
build the script map and the packtab `sc` table, and validates that every
Script value in the UCD appears in the enum. When the UCD adds scripts
(18.0: Jurchen, Proto_Cuneiform, Seal) the generator reports them as missing;
a human adds them to `scripts.h` (the one rare manual step), then regenerates.
Everything else regenerates automatically. This keeps enum and map in sync and
keeps the hand-written surface minimal. The stale `Zmth` entry is reported as
an enum value with no UCD Script range, for disposition.

### 6.3 Lookup functions are generated, not hand-written

packtab's multi-level structure (levels, shifts, offsets) is chosen by the
solver from the data and shifts with the UCD version, so hand-written lookup
functions would break on regeneration. The generated file therefore carries the
arrays plus the thin packtab accessors - all generated, so overwrite is safe
and no generated/hand-written code shares a file. No header patch is needed to
declare or export the arrays: they are file-static inside the single including
TU; only the qor_unicode API is exported (declared in the hand-written
`ucdfunctions.h`).

### 6.4 Property inventory and encodings

Enumerated properties -> packtab (per-code-point integer list, value mapped to
an ordinal):

| Property | Source | Values |
|---|---|---|
| General_Category | UnicodeData f2 / extracted | 31 |
| Script | Scripts.txt (+ scripts.h enum) | 177 |
| Canonical_Combining_Class | UnicodeData f3 / extracted | 0..254 |
| Bidi_Class | UnicodeData f4 / extracted | ~24 |
| East_Asian_Width | EastAsianWidth.txt / extracted | 6 |
| Block | Blocks.txt | ~300 |
| Line_Break | LineBreak.txt / extracted | 46 |
| Grapheme_Cluster_Break | auxiliary/GraphemeBreakProperty.txt | ~30 |
| Sentence_Break | auxiliary/SentenceBreakProperty.txt | ~10 |
| Word_Break | auxiliary/WordBreakProperty.txt | ~30 |
| Hangul_Syllable_Type | HangulSyllableType.txt | 5 |
| Joining_Type / Joining_Group | ArabicShaping.txt / extracted | 6 / ~60 |
| Indic_Syllabic_Category | IndicSyllabicCategory.txt | ~20 |
| Indic_Positional_Category | IndicPositionalCategory.txt | ~12 |
| Indic_Conjunct_Break | DerivedCoreProperties.txt (InCB, single-valued) | 4 |
| Vertical_Orientation | VerticalOrientation.txt | 2 |
| Age | DerivedAge.txt | version index |
| Numeric_Type | UnicodeData f6-8 / extracted | 4 |
| Normalization Quick Check (NFC_QC, NFD_QC, NFKC_QC, NFKD_QC) | DerivedNormalizationProps.txt | 3 (M/N/Y); NFD_QC/NFKD_QC only N/Y |

Binary properties -> packtab (0/1 lists, sub-byte packed): the PropList and
DerivedCoreProperties sets, plus Full_Composition_Exclusion and
Changes_When_NFKC_Casefolded from DerivedNormalizationProps.txt. The
Normalization QC properties are enumerated (M/N/Y-valued), not binary; UCD 18
has no XO_* properties, and the deprecated FC_NFKC / Expands_On_* were skipped.

String-valued / multi-valued -> custom arrays (packtab does not fit):

| Property | Encoding |
|---|---|
| Decomposition_Mapping (+Type) | existing dm scheme: dm1_p0, dm1_p2, dm2_u32, dm2_u64 + index |
| Simple_Uppercase/Lowercase/Titlecase_Mapping | done: per-direction packed code point (CASE_UNMAPPED sentinel = identity); exposed as `simple_case` |
| Bidi_Mirroring_Glyph | per-cp packed delta (existing bmg) |
| Case_Folding | done: four status tables (common C / full F / simple S / Turkic T), each sorted (cp -> fold-sequence index) over a deduplicated flat array (starts/counts); exposed as `case_fold` with a `case_fold_mode_t` selector |
| NFKC_CF / NFKC_SCF | done: sorted (cp -> fold-sequence index) over a flat sequence array (starts/counts); identity default = the codepoint itself, empty fold = removed; exposed as out-param buffer methods `nfkc_case_fold` / `nfkc_simple_case_fold` |
| SpecialCasing | done: per-cp packtab candidate-block ordinal → flat candidate array (one candidate per direction per row: direction + mapped sequence + condition tags; BCP 47 locale tags tr/az/lt + casing contexts Final_Sigma/After_I/More_Above/After_Soft_Dotted/Not_Before_Dot; empty sequence = removed, empty conditions = unconditional); exposed as `special_casing` returning `std::span<const special_casing_mapping_t>` (C++-only, no unicode_funcs_t entry) |
| Standardized_Variants | done: whitelist of two-codepoint sequences (base + variation selector), NOT a variant->canonical map; sorted (base << 32) \| selector uint64 keys + pre-built appearance rows (description string_view + shaping-environment span over a flat ordinal array, empty span = no environment restriction); exposed as `standardized_variant(base, selector)` returning `std::optional<standardized_variant_t>` (C++-only, no unicode_funcs_t entry). Ideographic (UTS #37) and emoji (UTS #51) sequences are deliberately excluded |
| Script_Extensions | done: per-cp packtab set ordinal -> contiguous script lists (flat array + start/count); single-script codepoints synthesise their Script value; exposed as `std::span<const script>` |
| Numeric_Value | done: sparse sorted-key rational table (ascending cp keys + parallel numerator/denominator arrays, each reduced by gcd with denominator > 0, integers -> denominator 1, magnitude to 10^12); exposed as `std::optional<numeric_value_t>` |
| Name | optional, large; separate file, not a hot-path lookup |

### 6.5 Regeneration workflow

Run the generator against `ucd/` -> overwrite the generated header -> rebuild
qor_unicode. No hand-written file changes except the rare script-enum addition
the generator reports. Record the UCD version and input hashes in the generated
file banner (Rux precedent) so a regeneration is checkable: same hashes in,
same tables out, or the diff explains itself.

### 6.6 Phasing

- **Phase 1** (closes D173, matches current IUnicodeFunctions): gc, sc, ccc,
  bmg, dm, eaw. Done.
- **Phase 2**: done via the generic `IUnicodeFunctions::property` query —
  19 enumerated properties (bc, blk, lb, gcb, sb, wb, hst, jt/jg, InSC/InPC,
  InCB, vo, age, numeric type, + the four Normalization QC) plus 59 binary
  properties (PropList, DerivedCoreProperties, + Full_Composition_Exclusion and
  Changes_When_NFKC_Casefolded), with canonical short-name resolution through
  `property_value_name`. InCB is single-valued (Linker/Extend/Consonant +
  None default) and is read from DerivedCoreProperties.txt's three-column
  `range ; prop ; value` rows. Script_Extensions is done separately as
  `script_extensions` returning `std::span<const script>` (single-script
  codepoints synthesise their Script value). Numeric_Value is done
  separately as `numeric_value` returning `std::optional<numeric_value_t>`
  (a sparse sorted-key rational table — sorted cp keys + parallel
  numerator/denominator arrays, reduced by gcd — not a property-query
  entry). Normalisation is done: the four Quick Check properties (NFC_QC,
  NFD_QC, NFKC_QC, NFKD_QC) are enumerated (M/N/Y), Full_Composition_Exclusion
  and Changes_When_NFKC_Casefolded are binary, and NFKC_CF / NFKC_SCF are
  sequence arrays exposed as `nfkc_case_fold` / `nfkc_simple_case_fold`
  out-param methods. UCD 18 has no XO_* properties. Tested in
  test/text/test_unicode_functions.cpp.
- **Phase 3**: case mappings — done. Simple case (UnicodeData.txt
  f12-14) is done as `simple_case`; the raw CaseFolding.txt common/full/
  simple/Turkic status tables are done as `case_fold` with a mode selector;
  SpecialCasing is done as the codepoint-level primitive `special_casing`
  (candidate mappings + condition tags: BCP 47 locale tags tr/az/lt and
  casing contexts Final_Sigma/After_I/More_Above/After_Soft_Dotted/
  Not_Before_Dot; the Cased/Case_Ignorable property queries already back the
  context scans). The string-level full-case scan is done as
  `qor::unicode::FullCaseMapping` (fullcase.h/.cpp in qor_unicode): per code
  point it picks the most specific applicable SpecialCasing candidate in the
  requested direction (a conditioned row overrides the unconditional one),
  evaluates language conditions against the BCP 47 primary subtag and casing
  contexts over the original sequence (possessive Case_Ignorable/Cased scans
  for Final_Sigma; CCC 0/230 boundary scans for the dot-above contexts), and
  falls back to the simple mapping. `AbstractString::ToUpper`/`ToLower` use
  it with the root locale and take a BCP 47 locale overload; titlecase is not
  exposed (it needs UAX #29 word segmentation). StandardizedVariants is done
  as `standardized_variant(base, selector)`: the pair lookup returns the
  appearance description and shaping environments for a standardised
  variation sequence, or `std::nullopt` when the pair is not listed. Names
  are optional and not in scope. Phase 3 is complete.