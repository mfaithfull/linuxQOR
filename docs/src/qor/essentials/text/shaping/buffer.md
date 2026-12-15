# buffer contract

The shaping workhorse, in namespace `qor::qb`, vendored from HarfBuzz.
`buffer_t` carries the text to be shaped and the glyphs it produces:
input codepoints with cluster ids, output glyph infos and positions,
segment properties (direction, script, language), and the machinery
shapers use to consume and produce glyphs.

## Contract

- Content lifecycle: the buffer holds Unicode codepoints
  (`HB_BUFFER_CONTENT_TYPE_UNICODE`) which shaping converts to glyphs
  (`HB_BUFFER_CONTENT_TYPE_GLYPHS`). Content-type transitions are
  one-way and guarded by `ensure_unicode`/`ensure_glyphs`; an operation
  on a buffer in the wrong state is rejected rather than corrupting it.
- Cursor model: `idx` walks the input records (`info`/`pos`). When an
  output buffer is active (`have_output`, `out_len`, `out_info`),
  shapers append produced glyphs through `output_glyph`, `next_glyph`,
  `next_glyphs` and friends. Reversal (`reverse`, `reverse_clusters`,
  `reverse_groups`) and cluster merging keep input clusters associated
  with the glyphs produced from them.
- Bracketing: shaping must call `enter()` before consuming and `leave()`
  after producing. enter/leave manage the serial number, scratch state
  and the var-bit accounting: each glyph record has private bytes that
  shapers may borrow, and `allocate_var`/`try_allocate_var`/
  `deallocate_var`/`assert_var` track which are in use so two shapers
  never claim the same bytes.
- Flags: BOT/EOT mark paragraph boundaries; VERIFY requests an
  independent verification re-shape (see textshaping);
  PRESERVE/REMOVE_DEFAULT_IGNORABLES control default-ignorable
  handling; PRODUCE_UNSAFE_TO_CONCAT and
  PRODUCE_SAFE_TO_INSERT_TATWEEL control the glyph flags emitted for
  line breaking and tatweel insertion.
- Segment properties travel with the buffer and drive direction-aware
  shaping; the context arrays hold pre- and post-text codepoints for
  shapers that need neighbouring characters.
- Failure discipline: `successful` records allocation failure and
  `in_error()` reports it; `max_ops` bounds mask operations so a runaway
  shaper cannot exhaust memory. Operations report failure rather than
  trapping.
- Messaging: optional message and changed callbacks (compiled out under
  `HB_NO_BUFFER_MESSAGE`) let observers watch buffer edits.
- `verify` re-runs shaping against a reference buffer and compares; it
  is declared here and defined elsewhere.

Provenance: HarfBuzz-derived, namespace changed to `qor::qb`; the
segment properties use `qor::unicode::script`. The rest is a verbatim
port that depends on HarfBuzz helpers and types not vendored here
(`hb_unicode_funcs_t`, `hb_set_digest_t`, glyph-flag macros,
likely/unlikely, the attribute macros).