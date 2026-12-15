# combiningclass.h contract

Defines `combining_class_t`, the vocabulary of Unicode canonical
combining classes as used for reordering, and the modified combining
class table derived from HarfBuzz.

## Provenance

The reordering values and their rationale — Hebrew SBL diacritic
ordering, moving Arabic shadda before other marks, Telugu length
marks, Thai sara u/u, Lao vowel signs, Tibetan multi-vowel ordering —
come from HarfBuzz's shaping work. The file carries only the QOR
header, so the original HarfBuzz attribution is not recorded here
(see findings).

## Contract

- Enumerators name selected CCC values; unnamed CCC values are still
  valid numeric results. The enum is used numerically, not as a closed
  set, and callers must not assume every `combining_class_t` value has
  a name.
- The table maps a canonical combining class to the class used for
  reordering. It is indexed directly by CCC value, so the index must
  stay within the table's domain; `func.h`'s `modified_combining_class`
  performs that indexing after applying a few hardcoded exceptions
  (Sakot, Padma, TSA-phru).
- The enum and the table must be regenerated together if the Unicode
  CCC assignments change.
- The table is a namespace-scope const array in a header, so each
  translation unit that includes it gets its own copy; it is consumed
  through `func.h`.