UAX #9 (tr9-52) bidirectional resolution: the module that owns embedding levels,
explicit direction control, weak/neutral/isolate resolution, implicit levels,
reordering and codepoint mirroring. It sits above qor_unicode (reading its
BIDI_CLASS property and Bidi_Mirroring_Glyph) and beside qor_textsegment, not
below it: it links qor_unicode only, and nothing links back into it except the
test executable (qor_text_plan_4 D-2, Q-6).