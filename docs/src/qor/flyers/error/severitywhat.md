# SeverityWhat contract

The error payload: a message tagged with its severity.

## What it is

`SeverityWhat` extends `What` with a `Severity`: the answer to "what
happened" now carries "how bad it is". Every `ErrorBase` carries one, so
a handler reading `what()` gets both the text and the level.

## Construction

- The value constructor takes the message and the severity; both are
  stamped once and never edited afterwards.
- The reference constructor re-creates the payload from another
  `SeverityWhat` reference — this is the path the issue copy uses when
  duplicating an error, so a copy carries the same text and severity.

## Contract

- `GetSeverity()` always returns the stamped severity; there is no unset
  state.
- The payload is a value: copies are independent of their source.

## Assumptions of callers

- The payload type must be constructible from a reference to itself,
  because the issue copy path re-creates it that way; the reference
  constructor satisfies this.