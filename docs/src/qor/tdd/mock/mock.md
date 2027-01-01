# mock.h contract

`mock<T>` is the object the mock library hands out in place of a mocked type `T`. It is
created only through `MockRepository::Mock<T>()`, which allocates the mock and returns it
reinterpreted as `T*`; callers never construct it directly.

## How the mock stands in for T

- The mock's storage is reinterpreted as the mocked type. On construction the mock installs
  a synthetic virtual table in place of the object's real one, filled with a stub that
  reports unknown-function calls, so every virtual dispatch through a `T*` reaches the mock
  library instead of `T`'s code.
- The synthetic table also carries metadata the library needs to recover: a pointer back to
  the mock itself (used by the expectation stubs to find its real object), the object's
  original virtual-table pointer (restored on teardown), and a type-info block that makes
  `dynamic_cast` and `typeid` through a `T*` see the mocked type rather than the mock class
  (see rttiinfo.md).
- Further virtual-table words needed by multiple inheritance are filled with stubs that
  likewise report unknown functions. The type-info block assumes single inheritance.

## Lifecycle and reporting

- The mock registers itself with its repository; the repository owns and destroys it, and
  destruction goes through `base_mock::destroy()`, which restores the original virtual table
  before deleting so the object's own destructor runs cleanly.
- Calls to functions that were never given an expectation reach the unknown-function stub and
  are reported through the active repository's reporter.
- Once the mock's destructor expectation has run, the mock is marked zombie (see mockimpl.h);
  any later dispatch is reported as a call to a destroyed mock.
- Member wrappers registered through `MockRepository::Member` are owned by the mock and
  destroyed with it, so mocked data members have a real lifetime inside the mock object.

## Assumptions

- The virtual-table layout, the member-pointer decoding (detail/func_index.md) and the
  type-info block are compiler- and ABI-specific; unsupported compilers are rejected at
  compile time.
- Reporting goes through the globally active repository holder, not the mock's own repository
  pointer: the most recently constructed `MockRepository` receives the reports (see
  repository/mockrepositoryinstanceholder.md).