# TestMacros contract

`testmacros.h` is the author-facing surface of the test framework: the macros a test
translation unit actually writes. They bind registration, naming and location together so
a test author never touches the factory, the registration token or the reporters.

## Case registration

- `qor_pp_test_case(_CASE)` declares a static function, registers it with a static
  `AutoReg` object under the stringised case name and the compiler's location macro
  (`qor_pp_compiler_at`), then opens the function body. Registration happens at static
  initialisation, so a case runs iff its translation unit is linked into the executable.
- `qor_pp_test_suite_case(_SUITE, _CASE)` builds the suite-case idiom: it defines a struct
  named `_CASE` that inherits `qor::test::Test<_SUITE, _CASE>`, defines a static
  trampoline that constructs it, and registers the trampoline under the qualified name
  `Suite::Case`. The body of the case is the constructor of the struct, which is where the
  suite's members are visible. The suite type must be complete at the point of use.

## Assertion macros

- `qor_pp_test_equal(e, a)`, `qor_pp_test_unequal(e, a)` and `qor_pp_test_check(e)` wrap
  the corresponding `qor::test` helpers, supplying the current location and a stringised
  rendering of the expression so failures read as source text.
- `qor_pp_test_fail(s)` throws an unconditional failure carrying the streamed message.
- `qor_pp_test_assert_throw(s, e)` passes only if `s` throws something matching `e`
  (including by base-class or reference binding, per catch semantics). If `s` completes
  normally it throws a failure reporting that nothing was thrown; a different exception
  type propagates outward and the factory records it as an unknown exception.

## Guarantees and assumptions

- The macros assume `qor_pp_compiler_at` is available, which the configuration and
  platform-compiler headers establish, and assume the `qor::test` declarations are
  included — the umbrella `test.h` guarantees both.
- Name stringisation is the identifier as written; no renaming or demangling is applied,
  so suite selection by substring works on the qualified spelling.