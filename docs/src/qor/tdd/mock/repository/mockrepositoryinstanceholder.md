# repository/mockrepositoryinstanceholder.h contract

The globally reachable pair of current `MockRepository*` and `Reporter*`, held as static
members of the `MockRepoInstanceHolder<X>` template. Everything in the mock library that must
report without threading state — expectation stubs, deep dispatch paths, the reporters
themselves — goes through it.

## Guarantees

- `MockRepository`'s constructor installs the active repository and reporter; its destructor
  clears both and fires `TestFinished` on the reporter it captured first.
- The statics are null until the first repository is constructed, so code that reports before
  any repository exists dereferences null — the library assumes a repository is alive for the
  whole period mocks exist.
- The template parameter allows distinct holder slots, but the library uses only the zero
  slot: there is one active repository at a time (see repository/mockrepository.md).

## Assumptions

- The holder forward-declares `MockRepository` and `Reporter` and declares the repository
  stream operator, so it can be included before either is defined.