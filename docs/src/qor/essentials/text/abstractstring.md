# AbstractString contract

`AbstractString<ImplT, BufferT, ...>` is the CRTP base through which every
string class in qor_text implements its operations once, in terms of
iterators. Derived classes supply the storage (`BufferT`) and the iterator
families; concatenation, slicing, trimming, transcoding and filling are all
implemented here over those two.

## What derived classes must supply

The pure-virtual surface — `Length`, `IsEmpty`, `Reset`, `view`, `At`,
`Clone`, `CloneBuffer`, `ToStdString`, `GetEncoding`, `size` and the eight
begin/end iterators — is the contract every string class implements. `Length`
is a code-point count, not a storage-unit count: slicing operations count
characters, so `Left`, `Right`, `Mid` and `Erase` take and return character
counts even when the buffer holds multi-unit code points.

Optional hooks: `UpdateLength`, the `GetCodecCache`/`SetCodecCache` pair for
codec memoisation, and `GetModifiableBufferObject`, which `Fill` uses. A
string with no modifiable buffer silently ignores `Fill`.

`ToStdString` returns `std::basic_string<std_string_char_for<remove_cv_t<CharT>>::type>`, so its
type is platform-dependent: `char` for `char8_t`, and `wchar_t` for `char16_t` where `wchar_t` is
2 units (Windows) or `char32_t` where it is 4. The implicit conversion operator declares that same
mapped type and returns `ToStdString()`, so a string converts implicitly to exactly the type
`ToStdString` produces. Every derived class must declare `ToStdString` with the mapped return
type — a hardcoded `std::basic_string<CharT>` override no longer matches the base once the mapping
resolves to `wchar_t`.

## Codecs and counting

`GetCodec` resolves the code page for `GetEncoding` through the code page
registry and throws `std::logic_error` when none is registered; the result is
cached through the derived class's cache hooks. Every text operation
round-trips through the codec: decode one code point, encode it into the
output. The two budgets are separate and must not be conflated: the iterator
family steps one code point per increment, while `Decode` decrements its
`available` argument by the storage units it consumed. A counting loop
therefore measures `available` as the remaining units from the current
iterator (`cend() - it`) before advancing it, passes that to `Decode`, and
decrements the character count itself once per code point. `WriteUpToCount`
and `TranscodeCount` follow that shape, which is what keeps a multi-unit code
point at a cut point from corrupting the text.

## Operations

- `operator+` concatenates by copying both sides through the codec round-trip
  into a fresh buffer.
- `Left`/`Right`/`Mid`/`Erase` count characters; a count beyond `Length`
  clamps to the whole string or to empty.
- `Trim`/`TrimLeft`/`TrimRight` skip blanks by decoding the code point at the
  iterator and testing it against a bounded blank set — tab, space, U+00A0,
  U+2000-U+200A, U+2028, U+2029 and U+3000 — rather than asking a locale. No
  `std::locale` is built and no `std::ctype` facet is required, so the test is
  defined for `char8_t`/`char16_t`/`char32_t` as well as `char`. The scan is
  bounded: the predicate is handed the end-stop iterator and measures
  `available` from it, so an all-blank string halts at the boundary instead of
  running off the buffer. Emptiness is decided by iterator equality against
  the end-stop, never by comparing raw pointer positions across iterator
  kinds, which is what lets one implementation serve both the smart-iterator
  and the raw-iterator families. `Trim` and `TrimRight` locate the last
  non-blank code point in a single forward scan and write a counted range, so
  a multi-unit code point at a trim edge is not cut.
- `Fill` replaces the whole content, and refreshes the cached length afterwards
  so `Length()`/`size()` agree with the buffer. The two overloads count
  differently and that distinction is deliberate: `Fill(CharT c, count)` writes
  `count` **storage units** (the only sane meaning for a raw unit; ASCII fills
  behave as expected), while `Fill(CodePoint cp, count)` writes `count` encoded
  **characters**. Unifying them would be a published-behaviour change with no
  in-tree caller to justify it.
- In-place mutation (`Append`, `operator+=`, `Insert`, `EraseInPlace`, `Replace`,
  `Resize`, `Reserve`, `Capacity`, `swap`, and assignment from `const CharT*`)
  counts characters and writes through `GetModifiableBufferObject()` into
  MutableBuffer's primitives, refreshing the cached length via `UpdateLength()`
  after the write; a string with no modifiable buffer (CodeString) ignores them
  silently, as `Fill` does. `EraseInPlace` is distinct from the returning `Erase`.
  `Replace` is erase-then-insert. `Resize` shrinks via `EraseInPlace` and grows by
  appending `CharT(0)` NUL units, not by encoding a specific character.
  `Capacity()` is non-const because it reads through the modifiable-buffer hook.
  `swap` exchanges the buffers through a base-class reference: the derived classes
  re-declare the buffer hooks protected, so the base cannot reach them through a
  derived-type glvalue. Assignment from std strings is the Interop group's, not
  this surface's.
- `operator==` compares views, i.e. storage units: equality across different
  encodings compares bytes, not characters. `operator!=` is its complement and
  keeps the same byte basis.
- The relational operators `<`, `<=`, `>`, `>=` and the cross-encoding
  comparison decode code points through each string's own codec and compare the
  code-point sequences lexicographically, so `UTF8String` and `UCS2String`
  holding the same characters compare equal regardless of encoding. The
  cross-encoding path is a template over the other string type, constrained to
  types that expose `GetCodec`/`cbegin`/`cend`, and `CodePointCompare` is the
  public entry point. This is a different basis from `operator==`, which stays
  byte-based; reconciling the two is a separate consistency decision.
- Comparison against `const CharT*` and against the mapped std string type
  (`std_string_char_for`) goes through `view()` and `ToStdString()`
  respectively, so it follows `operator==`'s byte basis rather than the
  code-point basis of the relational operators.
- `std::hash` is specialised over the code-point sequence for `SimpleString`,
  `CodeString`, `LocalString`, `UTF8String` and `UTF16String`, so a qor string
  can key an unordered container. Because container equivalence uses
  `operator==` (byte-based), the hash and the equality are not on the same
  basis; that mismatch is recorded, not resolved here.
- Search and inspection (`Find`/`Index`, `rfind`, `Contains`, `StartsWith`,
  `EndsWith`, `Count`, `Split`, `Join`, `Lines`, `Tokenize`) is code-point
  indexed: every method walks `cbegin()`/`cend()` and decodes through the
  codec, so a multi-unit code point occupies one index rather than one unit.
  `npos` is a `static constexpr size_t` maximum and is what a miss returns;
  `Index` is an alias for `Find`. `Count` is non-overlapping — after a match it
  skips the needle's length — and returns 0 for an empty needle rather than
  spinning. `Split` keeps the fields between separators, including empties;
  `Tokenize` is `Split` with the empty fields dropped. `Lines` splits on
  U+000A, U+000D, U+2028 and U+2029, counting a CR followed by an LF as one
  terminator, and follows getline convention: an empty string yields no lines
  and a string ending in a terminator yields no phantom trailing line. `Join`
  is a static member template over any range of the string type, building
  through a default-constructed result and `Append`. Split and line building
  reset the accumulating buffer by move-assigning a fresh one, not by `Reset()`
  — `MutableBuffer::Reset` collapses the allocation to zero capacity when the
   buffer is shared, which would defeat the accumulation.
- `Words()` returns the UAX #29 word tokens of the string through the exported
   `qor::WordBreakPositions`/`qor::IsWordToken` drivers (`segmentation.h`;
   qor_text_plan_8a A6). The raw UAX #29 segments include the whitespace and
   punctuation runs; `Words()` keeps only the letter/digit-bearing tokens
   (`Words("hello world")` -> `{"hello","world"}`), so the delimiter-only
   `Split`/`Tokenize` stay unchanged beside it. The engine's joined and split
   behaviour is recorded, not fixed: the apostrophe joins (`Words("don't")` ->
   `{"don't"}`) and the hyphen breaks on both sides (`Words("e-mail")` ->
   `{"e","mail"}`). **CJK caveat**: without the B1 dictionaries the WB machine
   has no CJK word segmentation, so ideographs come back per-codepoint
   (`Words("日本語")` -> `{"日","本","語"}`) and Hangul syllables glue into one
   run (`Words("한글")` -> `{"한글"}`) - `Words()` is wrong for CJK until B1
   lands. Contract in `segmentation.md`.
- `BreakLines()` returns the UAX #14 line-break segments of the string through
   the exported `qor::LineBreakPositions` driver (qor_text_plan_8a A7): the
   segments between break opportunities (soft + hard, kinsoku-aware at the
   NORMAL style), so it breaks at UAX #14 opportunities - not just newlines -
   and the newline-only `Lines()` stays unchanged beside it. Hard breaks land
   after the terminator (`BreakLines("one\n two")` -> `{"one\n","two"}`; CR+LF
   is one break); soft breaks are the indirect opportunities (after the last
    space, after hyphens, between East Asian codepoints). Width-aware fitting is
    deferred: it needs a per-codepoint width source (A11) and `qor_text` has no
    font metrics. Contract in `segmentation.md`.
- `Graphemes()` returns the UAX #29 grapheme clusters of the string through the
    exported `qor::GraphemeBreakPositions` driver (qor_text_plan_8b A5): the visual
    units between grapheme boundaries, so a cluster may span several code points
    (combining marks, ZWJ-joined sequences, regional-indicator pairs, Hangul Jamo
    runs, skin-tone modifiers) and each returned string encodes all of them
    (`Graphemes("e\u0301")` -> one cluster). Unlike `Words()` there is no token
    filtering - a grapheme is a visual unit, not a "word", so whitespace,
    punctuation and control runs are returned as-is. Clustering is
    script-independent, so it does **not** carry A6's CJK dictionary caveat: CJK
    ideographs are each their own cluster (`Graphemes("日本語")` -> three
    clusters) and CR+LF is one cluster (GB2, `Graphemes("a\r\nb")` ->
    `{"a","\r\n","b"}`). The codepoint-aware `UTF8Iterator`/`UTF16Iterator` and the
    newline-only `Lines()` stay unchanged; grapheme iteration is delivered here,
    not through the iterators (their `distance` is pointer-distance by design,
    D165). Contract in `segmentation.md`.
 - `Script()`/`Direction()` report the whole-string script and base direction through
    the exported `qor::GuessTextProperties` driver (`textproperties.h`;
    qor_text_plan_9 A8): the first strong script (`TS_script`, the guesser's native
    vocabulary) and first strong direction (`qor::text_direction_t`, a local three-value
    enum so `segment/definitions.h` stays out of this header). It is a **guess, not a
    resolver** - mono-script/mono-direction input only; a mixed-script string reports its
    first strong script only, and scriptless input (empty, digits-only, punctuation-only)
    reports `DONT_KNOW`. CJK/Hangul report their script but `DONT_KNOW` direction (the
    engine's bidi table maps them to a neutral class); ASCII digits report `DONT_KNOW`
    script but `LTR` direction. `Direction()` is the break engine's base-direction guess,
    **not** UAX #9 resolution (`qor_bidi` owns that). There is no String-level
    `IsComplex()` - `TS_ScriptIsComplex` is shaping-internal and `qor_text` must not link
    `qor_textshaping`. Contract in `textproperties.md`.
 - `EastAsianWidths()` returns the per-codepoint raw East_Asian_Width of the string
    through the exported `qor::EastAsianWidths` driver (qor_text_plan_9 A11): the real
    six-value property (N/Na/W/F/H/A), not the collapsed 1/2-cell model
    `eastasian_width()` uses, so the caller distinguishes Ambiguous from Neutral/Narrow
     and derives cell width or UAX #11 context resolution itself. Empty string yields an
     empty vector. This is the raw width source A7's deferred width-aware line fitting
     consumes (A11 lifted the A7-D1 gate). Contract in `textproperties.md`.
 - `DisplayWidth()` returns the whole string's display width in cells (qor_text_plan_9
     A11-D3; closes the A7 width-aware fitting gap, greedy fitting itself stays a future
     item): it sums the per-codepoint cell widths from the raw East_Asian_Width property,
     counting Wide and Fullwidth as 2 cells and everything else (Neutral, Narrow,
     Halfwidth, Ambiguous) as 1 - the standard monospace cell model, matching the
     collapsed `eastasian_width()` model. Ambiguous collapses to 1 here; UAX #11 context
     resolution (A -> W in an East Asian context) is consumer policy, not baked in. Empty
     string yields 0. This is the measurement the future width-aware line fitting
     (`BreakLines(maxWidthCells)`) consumes. Contract in `textproperties.md`.
 - `ToUpper`/`ToLower` perform **full Unicode case mapping** (core-spec 3.13
  "Default Case Algorithms"): the string is decoded to code points, handed to
  `qor::unicode::FullCaseMapping`, and the mapped sequence is re-encoded into
  a new string, so a code point mapping to several (ß -> SS, ﬀ -> FF) or to
  none (a mark a locale rule removes) is handled and multi-unit code points
  survive the round trip unchanged. A `std::string_view` locale overload
  (`ToUpper(locale)`/`ToLower(locale)`) applies BCP 47 tailoring (tr/az/lt,
  matched on the primary subtag); the no-argument form uses the root locale,
  where the language-insensitive rows (final sigma) still apply. This supersedes the
   ASCII-only mapping recorded in D173; `qor_text` links `qor_unicode`, so the
   case data is reachable from this layer.
- `ToTitle`/`ToTitle(locale)` perform string-level titlecase (core-spec 3.13.2
  R3 toTitlecase) through the exported `qor::TitleCaseMapping` driver
  (`titlecase.h`/`titlecase.cpp`): the string is decoded to code points, word
  boundaries come from the UAX #29 WB machine (`qor::textsegment`), and each
  word's first cased character is titlecased while the rest are lowercased, with
  both mapping passes run over the whole string so casing contexts (final sigma,
  locale dot rows) see real predecessors and successors. The locale overload
  tailors the Title rows exactly as `ToUpper(locale)`/`ToLower(locale)` do. This
  closes the A2 gap (D177 deferred titlecase for correct Final_Sigma handling);
  the driver lives in `qor_text` per D-5 and is exported so consumers keep
  linking `qor_text.lib`. Contract in `titlecase.md`.
- `CaseFolded` folds the string per CaseFolding.txt (UAX #42 4.2) through
  `qor::unicode::CaseFoldMapping`: the no-argument form uses FULL, the default
  for caseless matching, handling the multi-codepoint folds (ß -> ss, ﬁ -> fi);
  the mode overload selects SIMPLE / TURKIC_SIMPLE / TURKIC_FULL. Folding is
  locale- and context-free, so there is no locale parameter. `CaselessEquals`
  decodes both sides through their own codecs, folds both with FULL and compares
  the sequences, so it works across encodings; it is constrained the way the
  relational operators are. Caseless equality only - there is no caseless
  ordering, because folding is not order-preserving (folds are many-to-one and
  not monotonic); ordering is collation's job.
- `CollationKey` returns the UCA sort key - Tertiary strength over the DUCET
  18.0.0 root, Non-ignorable - of the decoded code points as a
  `std::vector<uint16_t>`; an empty string yields an empty key.
  `CollationCompare` decodes both sides through their own codecs and compares via
  `qor::unicode::CollationCompare`, returning <0 / 0 / >0, and is cross-encoding.
  Keys differing only below tertiary compare equal (no semi-stability).
- `Normalize` applies string-level Unicode normalization (NFC/NFD/NFKC/NFKD):
  decode to code points, hand the sequence to the exported `NormalizeCodePoints`
  driver (`normalize.h`/`normalize.cpp`), and re-encode into a new string.
  Non-mutating, like `ToUpper`. The driver is sequence-level and composes across
  codepoint boundaries - concatenating per-codepoint normalization results would
  not be string-level NFC - mirroring the per-codepoint steps of
  `UCDFunctions::normalize` without replacing it. It lives in `qor_text` per D-5
  and is exported so consumers keep linking `qor_text.lib` rather than
  `qor_unicode` directly; contract in `normalize.md`.
- All three are opt-in and additive: the operators are unchanged - `operator==`
  stays byte-based and the relational operators stay code-point based - so
  nothing downstream changes behaviour, and case folding, collation and
  normalization are reached only through the new methods.
 - Whole-string script/direction detection (`Script()`/`Direction()`, qor_text_plan_9
   A8) and bulk per-codepoint raw East_Asian_Width (`EastAsianWidths()`, A11) have landed
   through the `qor::GuessTextProperties`/`qor::EastAsianWidths` drivers
   (`textproperties.h`). The **per-codepoint** property queries on the string surface
   (`IsUpper`/`IsLower`/`IsLetter`/`IsSpace`, `ScriptOf`, `CombiningClass`,
   `EastAsianWidth`) are still **not** provided - a separate D173-family surface over
   `UCDFunctions`, not this round. The data/link gap that motivated D173 is closed
   (generated tables, `qor_unicode` linked by `qor_text` and `QORTest`,
   `combining_class`/`eastasian_width` implemented), so adding them is a pure
   API decision, not a data gap. See D173.
- `ToInteger`/`ToDouble` parse the decoded code points into a numeric value: an
  optional `+`/`-` sign, then ASCII digits, with `ToDouble` additionally
  accepting a `.` fraction and an `e`/`E` exponent. Malformed input throws
  `std::invalid_argument` rather than returning a silent zero, which matches the
  library's existing `std::logic_error`/`std::out_of_range` use. A private
  `DecodedCodePoints` helper walks the codec once and hands both parsers a
  `std::vector<uint32_t>`, so a digit need not be a single storage unit. No
  whitespace is accepted and no locale is consulted. Formatting is the mirror
  image and is **not** here: it lives in `numeric.h` as free `qor::` helpers
  (`FormatInteger`/`FormatDouble`) templated on the caller's string type.
- `Transcode` decodes with the source codec and encodes with the target
  codec over `Length()` characters; an empty string yields an empty target.
  A `ConversionPolicy` parameter rides both `Transcode` and the private
  `TranscodeCount` helper: `Substitute` (the default) keeps the existing
  U+FFFD behaviour unchanged, `Strict` surfaces invalid input by throwing
  `std::invalid_argument`. Strict detection is source-side: each decoded code
  point is re-encoded through the **source** codec and the re-encoded units
  must match the consumed source units byte for byte. This catches truncated,
  overlong and substituted sequences without a codec change, because the
  codecs already substitute U+FFFD for invalid input and a range check on the
  decoded value would never fire; it is codec-agnostic, so every code page
  gets the same guarantee.
- `c_str()`/`data()` return a NUL-terminated pointer without changing
  `Length()`. Mutable types route through `GetModifiableBufferObject()->c_str()`,
  which guarantees the trailing NUL at `Length` (uncounted, detaching under
  CoW first); CodeString has no modifiable buffer and falls back to
  `view().data()`, which is terminated only for literal-constructed content —
  a pointer-constructed `ConstBuffer` carries no guarantee. An empty mutable
  string yields `nullptr`, matching the buffer's existing contract. The
  modifiable-buffer hook is non-const, so the const member reaches it through
  a `const_cast`, consistent with the library's logical-const treatment of
  buffers (`mutable` length caches, const `UpdateLength`).

## Assumptions

The buffer must expose `iterator`, `View` and `value_type`; the iterator
family must step by code point; the codec must decode exactly one code point
per `Decode` call and decrement `available` by the storage units it consumed.
`std_string_char_for` maps a string's unit type to
the `std::basic_string` character type used by `ToStdString` (`char8_t` maps
to `char`). The codec cache holds a pointer into the registry's code page, so
the registry must outlive the string's use of it.