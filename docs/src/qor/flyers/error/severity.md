# Severity contract

The severity ladder of the error module, as an ordered enumeration and
its display names.

## What it is

`Severity` is an enum class ordering the error levels from lowest to
highest: `Note`, `Warning`, `Continuable_Error`, `Serious_Error`,
`Fatal_Error`. The ordering is the contract: a level is more severe than
the levels before it and less severe than the levels after it.

`SeverityNames` is a parallel table of display names indexed by the
enumeration values, used when an error is rendered — the name of a level
answers "what kind of error is this".

## Contract

- The enumeration and the name table are one contract: index `i` of
  `SeverityNames` names the `i`th enumerator. Adding, removing or
  reordering an enumerator without updating the table breaks rendering.
- The numeric values are fixed by the ladder order; callers index the
  name table with enumerator values, so the values are part of the
  interface.

## Assumptions of callers

- The name table is only valid for enumerators of `Severity`; indexing
  outside the ladder is undefined.