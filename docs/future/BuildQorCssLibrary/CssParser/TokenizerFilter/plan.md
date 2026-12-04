---
Type: Plan
Title: "Tokenizer filter"
Parent: ../plan.md
Level: 2
Cursor: 0
Items:
  - Title: Write tokenizerfilter skeleton and arena
    Status: Atomic
    Content:
  - Title: Implement ident, hash, at-keyword, delim and bracket tokens
    Status: Atomic
    Content:
  - Title: Implement number, dimension and percentage
    Status: Atomic
    Content:
  - Title: Implement string and bad-string
    Status: Atomic
    Content:
  - Title: Implement url and function
    Status: Atomic
    Content:
  - Title: Implement whitespace, comment discard, CDO and CDC
    Status: Atomic
    Content:
  - Title: Compile the tokenizer into qor_css
    Status: Atomic
    Content:
---

## Goal

A `CssTokenizerFilter` that turns the code-point stream into POD `cssTokenValue` items per CSS Syntax §4, with decoded text in a filter-owned arena, compiling inside `qor_css`.

## Resume

Cursor 0: `Write tokenizerfilter skeleton and arena` is the first unexecuted item.

## Context

Parent goal: the `qor_css` parser — a CSS Syntax §4 tokenizer filter emitting POD `cssTokenValue` items, and a §5 rule grammar over that token stream building the model with drop-rule error recovery, compiling inside `qor_css`.

Parent locked decisions (linked, not restated): D112 (namespaces `qor::data::parser::css`), D113 (CSS Syntax L3 normative), D114 (preludes/values as decoded raw text), D115 (`std::u32string` text), D116 (json mirror, refined by D122), D122 (two-stage: `CssTokenizerFilter : InlineProcessor<cssTokenValue, uint32_t>` between `UnicodeTextFilter` and the rule grammar; shared `ParserSink` untouched), D123 (`cssTokenValue` POD `{kind, flags, textOffset, textLength}` into a filter-owned `std::u32string` arena; no flag bits defined in the first pass per D131), D124 (hand-written state machine in the `UnicodeTextFilter` handler-table shape; reconsume = `RejectItem()`), D125 (drop-rule recovery — lives in the rule grammar, not here), D131 (`!important` detection lives in the grammar value-run — the tokenizer stays context-free), D132 (url/function/hash arena spans include their delimiters).

Sibling titles: Write tokens.h and tokenvalue.h (Atomic — `cssToken` enum, `cssTokenValue` POD exist first), Write ParserTokenSink (Atomic), Rule grammar over tokens (Refined — consumes the token stream downstream), Aggregate and build qor_css with the parser (Atomic — adds this filter's `.cpp` to the library).

Evidence (read 4 Dec 2026): `UnicodeTextFilter` (`src/components/data/pipeline/filters/unicodetextfilter/textfilter.h`) is the filter template: `pipeline::InlineProcessor<uint32_t, byte>`, `Process(size_t& itemCount)` override, `Reset(size_t inItemCount, size_t outItemCount = 1)`, handler-table machine `bool (UnicodeTextFilter::*m_nextHandler)()` with member index/size cursors. §4 tokenizer facts (parent Context): token kinds `ident`, `at-keyword`, `hash`, `string`/`bad-string`, `url`/`bad-url`, `function`, `number`, `percentage`, `dimension`, `whitespace`, `CDO`, `CDC`, `:`, `;`, `,`, `[-token`, `]-token`, `(-token`, `)-token`, `{-token`, `}-token`, `delim`; comments not preserved; escapes per §5.4; reconsume handled by `RejectItem()` on the code-point context (one item back).

## Write tokenizerfilter skeleton and arena

Create `src/components/data/formats/css/parser/tokenizerfilter.h` and `.cpp`: `class CssTokenizerFilter : public pipeline::InlineProcessor<cssTokenValue, uint32_t>` in `qor::data::parser::css`; members: input cursor over the code-point buffer, `std::u32string m_arena` (D123) with `ArenaAppend`/`ArenaMark` helpers returning offsets, `std::u32string& Arena()` accessor for the sink/context, handler-table cursor `bool (CssTokenizerFilter::*m_nextHandler)()` in the `UnicodeTextFilter` shape (D124); `Process(size_t&)` loops handlers until the input is exhausted or an output token is emitted; `Reset(size_t, size_t)` clears arena and cursor; helpers `PeekCodePoint`, `ConsumeCodePoint`, `Reconsume` (`RejectItem` equivalent on the input side), `EmitToken(cssToken kind, uint32_t flags = 0)` writing one `cssTokenValue` to the output buffer (the flags field carries no bits in the first pass, D131). Skeleton handlers: `StartToken` dispatches on the code point to placeholder handlers that `EmitToken(delim)` for now. Stop condition: both files exist and `Select-String -Pattern "class CssTokenizerFilter"` prints the class line.

## Implement ident, hash, at-keyword, delim and bracket tokens

Fill the §4 handlers in `tokenizerfilter.cpp`: ident (name-start code point / `-` / escape start, then name code points; the `-`-only and `--` cases per the spec's ident-start lookahead; reconsume on failure), escape sequences decoded into the arena (hex digits + optional whitespace, §5.4), hash (`#` then name code points; non-name start reconsumes as delim; the arena span includes the `#`, D132), at-keyword (`@` + ident), the single-code-point delimiters `:` `;` `,` and bracket tokens `[ ] ( ) { }` mapped to their `cssToken` kinds, and any other non-name code point as `delim`. Text spans recorded as arena offsets (D123). Stop condition: `Select-String -Pattern "m_nextHandler" src/components/data/formats/css/parser/tokenizerfilter.cpp` prints the ident/hash/at-keyword handler assignments.

## Implement number, dimension and percentage

Fill the §4 numeric handlers: sign lookahead, integer part, optional fraction (`.` + digits), optional exponent (`e`/`E` + sign + digits); then suffix classification — name-start sequence yields `dimension`, `%` yields `percentage`, otherwise `number`; the `.`-digit and sign-digit start cases reconsume per the spec so `+.5` and `.5` tokenize correctly. Numeric text goes to the arena verbatim (decoded escapes cannot appear in numbers). Stop condition: `Select-String -Pattern "cssToken::percentage" src/components/data/formats/css/parser/tokenizerfilter.cpp` prints the classification line.

## Implement string and bad-string

Fill the §4 string handler: `"` or `'` opener, then until matching close — plain code points to the arena, escapes decoded via the ident escape handler, newline before close yields `bad_string` and the token text up to the newline, EOF yields `bad_string`. The closing quote is not part of the arena text. Stop condition: `Select-String -Pattern "cssToken::bad_string" src/components/data/formats/css/parser/tokenizerfilter.cpp` prints the bad-string line.

## Implement url and function

Fill the §4 url/function handlers: case-insensitive `url(` (ASCII case-insensitive match) followed by the url-token path — leading whitespace skipped, `"`/`'`/`(` or non-printable routes to the function-token path, then until `)` or EOF with escapes decoded, whitespace before `)` trimmed, `)` consumed, bad characters yield `bad_url`; everything else ending in `(` emits `function` with the name in the arena. Arena spans include the delimiters (D132): the url span is the whole `url(...)` text (inner whitespace trimmed per §4), the function span is the name plus `(`. Stop condition: `Select-String -Pattern "cssToken::url" src/components/data/formats/css/parser/tokenizerfilter.cpp` prints the url emit line.

## Implement whitespace, comment discard, CDO and CDC

Fill the remaining §4 handlers: runs of space/`\t`/`\n` as one `whitespace` token whose arena span carries the whitespace characters (D126 — model text preserves inter-token whitespace); `/* ... */` consumed and discarded (D116 — no token emitted, nested-comment-free per spec); `<!--` as `CDO` and `-->` as `CDC` with their reconsume cases (`<!--x` is CDO + ident, etc.). Stop condition: `Select-String -Pattern "cssToken::whitespace" src/components/data/formats/css/parser/tokenizerfilter.cpp` prints the whitespace emit line.

## Compile the tokenizer into qor_css

Add `parser/tokenizerfilter.cpp` to the `add_library` source list in `src/components/data/formats/css/CMakeLists.txt` and `#include "src/components/data/formats/css/parser/tokenizerfilter.h"` to `cssparser.h` if it exists, else verify the header compiles via the skeleton include chain. Build in `cmakebuild` (D78): `cmake --build cmakebuild --target qor_css`. Stop condition: the build prints `qor_css` (or `qor_css.dll`) with no errors.
