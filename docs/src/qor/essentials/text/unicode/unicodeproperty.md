# unicodeproperty.h contract

`unicodeproperty.h` declares `unicode_property_t`, the identifier set for
the generic `IUnicodeFunctions::property` query. It is hand-written and
stable; the generated tables in `ucdtables_gen.hh` provide one packed
accessor per entry plus a dispatch keyed on these identifiers.

## Shape

- 79 entries in two groups, in declaration order:
  - 20 enumerated properties first (`BIDI_CLASS` .. `EAST_ASIAN_WIDTH`):
    bc, blk, lb, gcb, sb, wb, hst, jt, jg, InSC, InPC, vo, age,
    Numeric_Type, InCB, NFC_QC, NFD_QC, NFKC_QC, NFKD_QC, ea. `property`
    returns a value ordinal for these.
  - 59 binary properties after (`ALPHABETIC` .. `XID_START`), drawn
    from PropList.txt, DerivedCoreProperties.txt and
    DerivedNormalizationProps.txt (Full_Composition_Exclusion,
    Changes_When_NFKC_Casefolded). `property` returns 0 or 1 for these.
- Ordinals are table-internal; consumers resolve an enumerated ordinal
  with `property_value_name`, which returns the canonical UCD short name
  (e.g. `"L"`, `"AL"`, `"CJK Unified Ideographs"`) or `nullptr` for
  binary properties and out-of-range values.
- Canonical spellings follow PropertyValueAliases.txt: Age unassigned is
  `"NA"` (not `"Unassigned"`), HangulSyllableType not-applicable is
  `"NA"`, Numeric_Type's none value is `"None"`, and the Quick Check values
  are the short codes `M`/`N`/`Y` (NFC_QC/NFKC_QC use all three; NFD_QC/
  NFKD_QC only `N`/`Y`).

## Provenance and drift control

- The enum mirrors what the generator builds: `tools/ucd-tables/
  gen_ucd_tables.py` validates it against the property set on every
  regeneration — an enum entry with no generated table is an error, and
  a generated property missing from the enum is a warning. `--print-enum`
  re-emits the list.
- Deliberately excluded (need non-uint32 representations):
  Script_Extensions (multi-valued), Numeric_Value (rational), and the
  NFKC case-fold closures (NFKC_CF / NFKC_SCF — sequence arrays behind the
  `nfkc_case_fold` / `nfkc_simple_case_fold` out-param methods). The
  Normalization QC properties are now included as enumerated entries.