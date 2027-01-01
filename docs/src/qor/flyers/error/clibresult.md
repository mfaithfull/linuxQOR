# CLibResult contract

A C-style integer result wrapped so that adopting it reports its own
failure.

## What it is

`CLibResult` holds an integer result — by default the current `errno` —
and treats zero as success and any non-zero value as failure. It answers
`IsOK()`, `IsError()` and `AsString()`, and converts back to `int`.

## The check-on-adopt contract

Every point where a result is adopted — construction from `errno` or an
explicit code, copying, assignment, and conversion back to `int` —
checks the value, and a non-zero result raises a `Continuable` error
naming the C library message for that code. Adopting a failing result is
therefore never silent: the report happens at the adoption point, on the
adopting thread.

Query methods do not check; only adoption raises.

## Message resolution

- A result code the module knows gets the module's own stable message.
- A code it does not know falls back to the C library's description of
  the code.
- A code with no description at all still gets a generic message, so
  every code answers with something.

The known-code table is platform-conditional: entries appear only for
codes the platform defines, and codes the platform shares under one
meaning are not duplicated.

## Assumptions of callers

- The default constructor adopts `errno` as it stands at construction; a
  caller who wants the value a failed call just set must construct from
  that call's code explicitly.
- `IndicatesFailure` answers for a bare code without adopting it, so it
  never raises — the check-on-adopt guarantee applies only to
  `CLibResult` values.