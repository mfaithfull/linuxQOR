# test.h contract

An aggregation header for the unit-test framework of the `qor::test` namespace. Including
it pulls in the four pieces a test author needs in one step: the run-time factory that
owns and executes registered test cases (`factory.h`), the suite mixin and low-level
assertion helpers (`testsuite.h`), the static-initialisation registration token
(`autoreg.h`), and the author-facing macros (`testmacros.h`).

## Guarantees and assumptions

- It declares nothing and owns no state; it exists so a test translation unit can include
  one header and get the whole framework, including the macros that register cases.
- The framework is header-only: there is no library target to link for it. A test
  executable that uses the registration macros carries the factory singleton through its
  own link, and the factory is a Meyers singleton, so registration order between
  translation units does not matter.
- The intended use is the macro idiom of `testmacros.h` (`qor_pp_test_case`,
  `qor_pp_test_suite_case`) with the framework driven by `Factory::Instance().main(argc,
  argv)`; the individual headers are also usable directly for custom runners or custom
  reporters.