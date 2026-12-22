# definitions contract

definitions.h is qor_bidi's internal vocabulary (qor_text_plan_4 §4.3). It is not exported; only
the resolver and the test executable see it.

- bidi_class_t — the bidirectional classes the resolver distinguishes (tr9-52 Table 4), ordered
  to match the UCD BIDI_CLASS ordinals (ucd_bc_names ordering). The formatting characters (LRE,
  LRO, RLE, RLO, PDF, LRI, RLI, FSI, PDI, BN) are carried so the X-pass can tell them apart from
  ordinary text. Unassigned codepoints map to L.
- MAX_DEPTH = 125 — the maximum explicit embedding depth (BD2), constant since UBA 6.3.0.
- BRACKET_STACK_SIZE = 63 — the BD16 bracket-pairing stack, independent of the break engine's
  64-slot TS_bracket stack.
- bidi_level_t — uint8_t. Sufficient because max_depth is 125 and I1/I2 can reach 126.
- bidi_override_status_t — the directional-override status (BD6, Table 2): NEUTRAL,
  LEFT_TO_RIGHT, RIGHT_TO_LEFT.
- bidi_order_t — the text ordering type (tr9-52 Table 3): L or R. Even embedding levels are L,
  odd are R (BD3); sos/eos at isolating-run-sequence boundaries use the same values.

Contract: the mapping between bidi_class_t and the UCD BIDI_CLASS property is pinned by the test
bidiClassOrdinalMappingPinsUcdNames, which walks ordinals 0..22 against property_value_name.
Reordering either the enum or the UCD table breaks that pin.