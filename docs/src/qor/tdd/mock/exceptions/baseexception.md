# exceptions/baseexception.h contract

The base for every anomaly the mock library reports as an exception, and the raise policy
shared by reporters.

## What it guarantees

- `BaseException` carries a formatted report string; `what()` returns it. It derives from
  `std::exception` unless the build redefines `qor_pp_mock_baseexception` to derive from
  something else.
- `qor_pp_mock_raiseexception(e)` is the reporters' raise macro, with an in-flight exception
  policy: if an exception is already propagating, throwing again would terminate, so the
  macro stores the pending throw (as a `latentException` closure capturing `repo`) instead,
  to be raised later — the default reporter raises it at `TestFinished` if nothing else is
  propagating. Otherwise it throws immediately.

## Assumptions

- The macro is written against a reporter's scope: it expects a `latentException` member and
  a `repo` name in scope at the use site. A custom reporter that wants the same policy must
  provide both, or implement its own raise behaviour.