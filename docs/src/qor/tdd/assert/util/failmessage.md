# FailMessage contract

`FailMessage` is the failure-report builder every violated proposition uses. It is
constructed only on a violation, filled through a fluent API, and **its destructor
raises `qor::test::failure`** — throwing the message is how a proposition reports.

## Builder surface

- `create()` — factory returning a default-constructed message (fail-on-error defaults
  to true).
- `file(...)` / `line(...)` — the assertion site, passed into the raised failure.
- `fact(key, value)` — appends "key: value" lines. Overloads render `bool` as
  true/false and narrow wide characters (`wchar_t`, `char32_t`, `char16_t`, `char8_t`)
  to `char`, losing information beyond the first code unit.
- `fact(key)` — appends a bare line; `expected(msg)` is `fact` under a friendlier name.
- `fact(msg, begin, end)` — appends the range as "[ v1 v2 ... ]"; elements are streamed,
  so they must be streamable (see `prettyprint.md` for the container operators that make
  this work).
- `failOnError(bool)` — records the subject's severity flag.

## Commitments and current deviations

- Construction of a `FailMessage` **is** the failure: any code path that creates one and
  lets it go out of scope throws `qor::test::failure` carrying the file and the
  accumulated buffer. There is no "build without throwing" mode.
- The fail-on-error flag is stored but never consulted: the destructor's throw is
  unconditional. The `qor_pp_assert_that` / `qor_pp_expect_that` distinction is therefore
  not enforced by this class — both severities currently throw. (The claim in
  `assert.md` that expect-style violations "are recorded and execution continues" does
  not match this code.)
- The message is a value type returned by value from `create()`; the fluent methods
  return `*this`, so the whole chain is one object whose destructor fires once.