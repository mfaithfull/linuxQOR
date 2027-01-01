# mockimpl.h contract

The out-of-line definition of `mock<T>::mockedDestructor`: the body installed as the
destructor slot of a mock when a destructor expectation is registered (see
repository/mockrepositoryimpl.md).

## What running it guarantees

- The repository's void expectation for the destructor is dispatched first, so a registered
  destructor expectation is consumed and any configured behaviour is applied.
- The dying mock's own expectations are then verified (`VerifyPartial`), so a mock that dies
  with unsatisfied expectations reports the miss while the mock still exists.
- Only after verification is the mock marked zombie, so any dispatch after that point is
  reported as a call to a destroyed mock.

## Ordering

- Because verification precedes the zombie flag, mocked functions called during destruction
  — before the destructor slot runs — still behave normally.

The header exists so `mock.h` stays declaration-only; the umbrella includes it after the
repository, which it calls into.