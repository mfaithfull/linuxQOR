# engine/shaper_support contract

The shaper-support primitives, extracted verbatim from qor_textshaping.h (plan
Step C, Gap 1) and decomposed into a declarations-only header plus its TU (plan
Step D). They supply the low-level classification vocabulary the substitution
machinery relies on: a sequence-state enum, Hangul syllable classification, an
Indic syllabic-class consonant test, and the feature-match flag/mask tables used
to recognise GSUB/GPOS substitution contexts. Every symbol is file-internal, not
part of the exported interface (plan Step F).

- `kbts__mcm_sequence_state`: typedef + enum NONE / OUT / IN — a small sequence
  state used while matching substitution sequences.
- `kbts__hangul_syllable_type`: typedef + enum NONE / L / V / T / LV / LVT /
  COUNT — the Hangul jamo and precomposed-syllable composition types.
- `kbts__hangul_syllable_info`: struct of `Type` and `Composable`.
- `kbts__HangulSyllableInfo`: classify a codepoint into a Hangul syllable type
  and whether it can compose: L for 0x1100–0x115F and 0xA960–0xA97C, V for
  0x1160–0x11A7 and 0xD7B0–0xD7C6, T for 0x11A8–0x11FF and 0xD7CB–0xD7FB, and
  LVT/LV for 0xAC00–0xD7A3 (LV when the offset from 0xAC00 is a multiple of 28).
- `kbts__SyllabicClassIsConsonant`: IN_SET64 test of an Indic syllabic class
  against CONSONANT, RA, CONSONANT_WITH_STACKER and CONSONANT_MEDIAL.
- Anonymous feature-match flag enum: KA_JA, SSA_NYA, RA_HA_VA, YA, CONSONANT,
  NUKTA, HALANT, ZWJ, ZWNJ, INITIAL, POST_BASE, and RPHF (via
  KBTS__FEATURE_FLAG0).
- `KBTS__FEATURE_MATCH_MASK(W0, W1, W2, W3)` and the per-script masks
  KBTS__FEATURE_MATCH_MASK_AKHN, _BLWF_PRE, _BLWF_PRE_OK, _BLWF_POST, _CJCT,
  _HALF, _HALF_OK, _NUKT, _PSTF, _VATU — four 16-bit word slots packed into a
  kbts_u64 to describe a substitution context.

The header (shaper_support.h) is declarations-only: it declares the two helpers
(`kbts__HangulSyllableInfo`, `kbts__SyllabicClassIsConsonant`) and keeps the
`kbts__mcm_sequence_state` / `kbts__hangul_syllable_type` typedefs/enums, the
`kbts__hangul_syllable_info` struct, the anonymous feature-match flag enum and the
KBTS__FEATURE_MATCH_MASK* macros; their external-linkage definitions live in
shaper_support.cpp, with the `static`/`qor_pp_forceinline` markers dropped per the
Step D de-staticising convention. The block carries no data tables and no
allocation sites.

The TU depends on KBTS__ZERO, KBTS__IN_SET64 / KBTS__SET64 and KBTS__FEATURE_FLAG0
from core/macros.h, KBTS__FEATURE_ID_rphf from engine/pipeline.h (the header's
anonymous enum's RPHF member expands KBTS__FEATURE_FLAG0(rphf) to it — a direct
dependency of the header, pulled in per the aggregate order), and
kbts_indic_syllabic_class / the KBTS_INDIC_SYLLABIC_CLASS_* enums from
segment/classification.h. It is included at its extraction point in
qor_textshaping.h and must keep compiling. These helpers are consumed by the
substitution and driver code later in the header.