# tdd.h contract

An aggregation header for the test-driven-development facilities of the runtime.
Including it pulls in the three surfaces of the `tdd` subtree in one step: the assertion
machinery (`assert/assert.h`, the `qor_pp_assert_that` / `qor_pp_expect_that` subject
style), the unit-test framework (`test/test.h`, test cases, suites, auto-registration and
reporting), and the mock library (`mock/mocks.h`).

## Guarantees and assumptions

- It is a convenience umbrella, not a module boundary: it declares nothing and owns no
  state, so it can be included freely from any translation unit that wants the full TDD
  surface. Consumers who need only assertions or only the test framework should include
  the narrower header instead.
- The includes are folder-relative (`assert/assert.h`, `test/test.h`, `mock/mocks.h`),
  resolved from this header's own directory, so no include-path arrangement is required
  beyond the source root for the headers the three subtrees include themselves.
- Pulling in the assertion header also establishes the configuration and reporting
  machinery the essentials headers build on; the essentials umbrella relies on this
  ordering.