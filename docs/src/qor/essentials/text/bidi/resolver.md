# resolver contract

resolver.h/resolver.cpp is qor_bidi's internal UAX #9 (tr9-52) engine: stateless free functions
plus the BidiResolver bodies. It is not exported. Resolution is a pure per-paragraph transform;
no instance state is carried.

Passes, in the order Resolve applies them:

- P1-P3 paragraph level — the first strong character (L, AL, R) sets the base direction; AL/R
  give RTL, L or none give LTR. Isolate content is skipped. An explicit level (HL1) overrides.
- X1-X10 explicit levels — the embedding/override/isolate level stack, the directional-override
  status, matching PDF/PDI, and the max_depth 125 clamp. Formatting characters are retained in
  Levels per tr9-52 §5.2: RLE/LRE/RLO/LRO take the enclosing level, PDF the post-termination
  level, BN the top level.
- W1-W7 weak types — NSM inheritance, EN/AN coercion, the standard digit rules, ES/CS between
  same numbers, ET runs adjacent to EN, and EN-to-L before L.
- N0-N2 neutrals — mirror-based bracket pairing, neutral runs between same-direction strong
  types taking that direction, and remaining neutrals taking the embedding direction.
- I1-I2 implicit levels — at even levels R lifts to the next odd level and AN/EN lift two; at odd
  levels L, EN and AN lift to even. The pass can reach max_depth+1 = 126.
- L1-L4 display order — L1 resets separator and trailing-whitespace levels to the paragraph
  level; L2 reverses maximal level runs from the highest level down; L4 mirrors codepoints whose
  resolved level is odd. L3 (combining-mark reordering) is deliberately skipped: it is a
  rendering-engine concern, not a resolution concern.

Data access (§4.2): the engine reads qor_unicode's UCDFunctions — the BIDI_CLASS property and
Bidi_Mirroring_Glyph (mirroring). It links qor_unicode only and cannot reach qor_text's buffer
toolkit, so the drivers take std::vector out-params rather than buffer types.

Digit-resolution divergence (§4.7): qor_bidi implements W5/W6/W7 and N1/N2 per tr9-52, including
the digit cases the legacy break engine diverges from. The break engine in qor_textsegment is
not touched; its divergence comment is an accurate record of the legacy breaking behaviour.
qor_bidi is the standard-faithful resolution; consumers needing standard bidi resolution use
qor_bidi, consumers needing breaking's direction flags use qor_textsegment. A future bridge maps
TS_direction to a paragraph level; qor_bidi never sees TS_direction and does not link segment.

Bracket-pairing deviation (§4.8): N0/BD14-BD16 pair brackets through mirroring() rather than
Bidi_Paired_Bracket / Bidi_Paired_Bracket_Type, because qor_unicode does not expose those
properties and BidiBrackets.txt is not among its UCD data. This is a recorded deviation:
mirror-based pairing is not strictly BD16 — there is no Bidi_Paired_Bracket value matching and no
U+3008/3009 or U+2329/232A canonical equivalence. Strict conformance would extend qor_unicode and
is deliberately out of scope here.

Scope approximations: Resolve treats its input as one paragraph (callers split on B) and runs the
whole paragraph as a single isolating run sequence, with sos/eos derived from the boundary levels
against the paragraph level. The Levels output is the pre-L1 resolution; L1's resets apply only
to the working copy used to build the display order, so they do not leak into the caller's Levels.