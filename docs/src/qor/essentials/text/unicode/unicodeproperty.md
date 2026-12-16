# unicodeproperty.h contract

`unicodeproperty.h` declares `unicode_property_t`, the identifier set for
the generic `IUnicodeFunctions::property` query. It is hand-written and
stable; the generated tables in `ucdtables_gen.hh` provide one packed
accessor per entry plus a dispatch keyed on these identifiers.

## Shape

- 71 entries in two groups, in declaration order:
  - 14 enumerated properties first (`BIDI_CLASS` .. `NUMERIC_TYPE`):
    bc, blk, lb, gcb, sb, wb, hst, jt, jg, InSC, InPC, vo, age,
    Numeric_Type. `property` returns a value ordinal for these.
  - 57 binary properties after (`ALPHABETIC` .. `XID_START`), drawn
    from PropList.txt and DerivedCoreProperties.txt. `property`
    returns 0 or 1 for these.
- Ordinals are table-internal; consumers resolve an enumerated ordinal
  with `property_value_name`, which returns the canonical UCD short name
  (e.g. `"L"`, `"AL"`, `"CJK Unified Ideographs"`) or `nullptr` for
  binary properties and out-of-range values.
- Canonical spellings follow PropertyValueAliases.txt: Age unassigned is
  `"NA"` (not `"Unassigned"`), HangulSyllableType not-applicable is
  `"NA"`, Numeric_Type's none value is `"None"`.

## Provenance and drift control

- The enum mirrors what the generator builds: `tools/ucd-tables/
  gen_ucd_tables.py` validates it against the property set on every
  regeneration — an enum entry with no generated table is an error, and
  a generated property missing from the enum is a warning. `--print-enum`
  re-emits the list.
- Deliberately excluded (need non-uint32 representations): InCB and
  Script_Extensions (multi-valued), Numeric_Value (rational), and the
  normalisation properties (string-valued closures, default-Yes QC).