# textshaping contract

The top-level shaping entry point in namespace `qor::qb`, vendored from
HarfBuzz: `shape` and `shape_full` take a font, a buffer of codepoints,
a feature list and an optional shaper list, and convert the buffer's
contents to glyphs in place.

## Contract

- An empty buffer succeeds without doing anything.
- The buffer is bracketed by `enter`/`leave` around the whole operation;
  shapers consume and produce through it (see buffer).
- A shape plan is created — or reused from the face's cache — from the
  face, the buffer's segment properties, the features, the font's
  variation coordinates and the shaper list, then executed. The plan is
  always destroyed afterwards.
- `shape_full` returns false when every shaper failed, or — under
  `HB_BUFFER_FLAG_VERIFY` — when the result disagrees with an
  independent verification re-shape against a reference buffer.
  `shape` discards that result, so the convenience wrapper hides the
  failure signal.
- Callers must keep the font, buffer, features and shaper list alive for
  the duration of the call; the buffer's contents are replaced in place
  by the shaped glyphs.

Provenance: HarfBuzz-derived entry point, namespace changed to `qor::qb`.
No export marker is applied to either entry point, so even when built
they would not be visible outside the library. The shape-plan and
buffer-creation API layer this entry point relies on is not part of this
vendored subset.