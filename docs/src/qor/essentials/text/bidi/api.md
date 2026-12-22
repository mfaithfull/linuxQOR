# api contract

api.h is qor_bidi's exported seam (qor_text_plan_4 §4.6): the single class BidiResolver that
every consumer reaches across the DLL boundary. It carries qor_pp_module_interface(QOR_BIDI) —
dllexport when this module is compiled, dllimport in consumers. The marker must be the plain
form, not the _gcc variant, which expands to nothing on MSVC and fails to link across the
boundary. The header declares only; the bodies live in resolver.cpp.

BidiResolver is stateless: resolution is a pure per-paragraph transform, so both entry points
are static and the class holds no instance data. Copy is deleted; move is allowed, mirroring the
ShapeBreaking class shape in qor_textsegment.

Contents:

- ParagraphLevel(Utf32, Count, ExplicitLevel) — the P2/P3 auto-detection of a paragraph's base
  direction, or an explicit HL1-style level when ExplicitLevel >= 0. Returns 0 (LTR) or 1 (RTL).
  Isolate content is skipped during auto-detection.
- Resolve(Utf32, Count, Levels, VisualOrder, ExplicitLevel) — full resolution of one paragraph:
  per-codepoint embedding levels (the X, W, N and I passes) written to Levels, and optionally
  the display order (L1-L4 reordering plus L4 mirroring) written to VisualOrder. VisualOrder
  == nullptr requests levels only. ExplicitLevel >= 0 overrides P2/P3; -1 auto-detects.

Contract: the input is treated as a single paragraph — callers split on separator (B) characters
themselves. Levels is resized to Count and holds one level per input codepoint, including the
formatting characters the X-pass retains. VisualOrder holds the display order of the codepoints
that survive X9 removal (the directional formatting characters are excluded), so its length is
the number of surviving codepoints, not Count. The engine reads qor_unicode only; it never sees
TS_direction and does not link qor_textsegment.